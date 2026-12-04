#pragma once

// Advancements SDK, ABI v1. Windows x64 / MSVC / LeviLamina client 26.60.
// UTF-8 strings and callback arguments are borrowed for the duration of each call.
// Player operations must run on the server thread with a live server-side Player.
#include <cstdint>
#include <type_traits>

class Player;

#ifdef _MSC_VER
#define ADVANCEMENTS_CALL __cdecl
#ifdef ADVANCEMENTS_API_EXPORTS
#define ADVANCEMENTS_API __declspec(dllexport)
#else
#define ADVANCEMENTS_API __declspec(dllimport)
#endif
#else
#define ADVANCEMENTS_CALL
#define ADVANCEMENTS_API
#endif

namespace advancements {

inline constexpr std::uint32_t kAbiVersion = 1;
using TriggerHandle = std::uint64_t;

enum class Result : std::uint32_t {
    Ok = 0,
    InvalidArgument,
    NotReady,
    PlayerUnavailable,
    WrongSide,
    AdvancementNotFound,
    CriterionNotFound,
    AlreadyRegistered,
    TriggerNotFound,
    InvalidJson,
    Busy
};

struct Progress {
    std::uint32_t done;
    std::uint32_t completedRequirements;
    std::uint32_t totalRequirements;
    std::uint32_t completedCriteria;
    std::uint32_t totalCriteria;
};

struct CriterionProgress {
    std::uint32_t obtained;
    std::uint32_t reserved;
    std::int64_t  timeMs; // Unix milliseconds; 0 if unobtained (check obtained first).
};

// Return false to stop visiting. Returning true visits the next definition.
using AdvancementVisitor = bool (ADVANCEMENTS_CALL *)(void* context, char const* id, char const* parentId) noexcept;
// Pure predicate: return whether conditions match this event. Never mutate progress,
// register/unregister triggers, emit events, or throw from a callback.
using TriggerMatcher = bool (ADVANCEMENTS_CALL *)(
    void* context, Player* player, char const* conditionsJson, char const* eventJson
) noexcept;

struct ApiV1 {
    std::uint32_t abiVersion;
    std::uint32_t structSize;
    bool (ADVANCEMENTS_CALL *isReady)() noexcept;
    Result (ADVANCEMENTS_CALL *visitAdvancements)(AdvancementVisitor, void* context, std::uint32_t* visited) noexcept;
    Result (ADVANCEMENTS_CALL *getProgress)(Player*, char const* id, Progress* out) noexcept;
    Result (ADVANCEMENTS_CALL *getCriterionProgress)(Player*, char const* id, char const* criterion, CriterionProgress* out) noexcept;
    // Null criterion means the whole advancement. changed counts modified criteria.
    // award(whole) is a no-op if already done, including OR requirements.
    Result (ADVANCEMENTS_CALL *award)(Player*, char const* id, char const* criterion, std::uint32_t* changed) noexcept;
    Result (ADVANCEMENTS_CALL *revoke)(Player*, char const* id, char const* criterion, std::uint32_t* changed) noexcept;
    // May be registered before Advancements is enabled. Non-minecraft namespace required.
    Result (ADVANCEMENTS_CALL *registerTrigger)(char const* id, TriggerMatcher, void* context, TriggerHandle* out) noexcept;
    // Unregister before unloading your DLL or releasing the callback context.
    Result (ADVANCEMENTS_CALL *unregisterTrigger)(TriggerHandle) noexcept;
    // Null eventJson means {}. Only pending criteria for this player are evaluated.
    Result (ADVANCEMENTS_CALL *trigger)(Player*, char const* id, char const* eventJson, std::uint32_t* changed) noexcept;
};

static_assert(std::is_standard_layout_v<ApiV1>);
static_assert(sizeof(Progress) == 20 && sizeof(CriterionProgress) == 16);
static_assert(sizeof(void*) == 8 && sizeof(ApiV1) == 80, "Advancements ABI v1 requires x64");

} // namespace advancements

// Returns nullptr for unsupported ABI versions. The table lives in Advancements.dll;
// stop using it before that DLL is unloaded. No STL containers cross the DLL boundary.
extern "C" ADVANCEMENTS_API advancements::ApiV1 const* ADVANCEMENTS_CALL
Advancements_GetApi(std::uint32_t abiVersion) noexcept;

namespace advancements {
inline ApiV1 const* getApi() noexcept { return Advancements_GetApi(kAbiVersion); }
}
