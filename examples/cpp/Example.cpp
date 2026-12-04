#include "Example.h"

#include <nlohmann/json.hpp>

namespace example {
namespace {
advancements::ApiV1 const* api = nullptr;
advancements::TriggerHandle handle = 0;

bool ADVANCEMENTS_CALL matches(void*, Player*, char const* conditionsText, char const* eventText) noexcept {
    // The matcher owns this trigger's condition schema; reject malformed/unknown fields.
    auto conditions = nlohmann::json::parse(conditionsText, nullptr, false);
    auto event = nlohmann::json::parse(eventText, nullptr, false);
    if (!conditions.is_object() || !event.is_object() || conditions.size() != 1) return false;
    auto minimum = conditions.find("min_quality");
    auto quality = event.find("quality");
    if (minimum == conditions.end() || quality == event.end() || !minimum->is_number_integer() || !quality->is_number_integer()) return false;
    return *quality >= *minimum;
}
}

bool load() {
    if (handle) return true;
    api = advancements::getApi();
    if (!api || api->abiVersion != advancements::kAbiVersion || api->structSize < sizeof(advancements::ApiV1)) return false;
    return api->registerTrigger("cpp_demo:machine_finished", &matches, nullptr, &handle) == advancements::Result::Ok;
}

bool disable() {
    if (!handle) return true;
    if (!api || api->unregisterTrigger(handle) != advancements::Result::Ok) return false;
    handle = 0;
    api = nullptr;
    return true;
}

advancements::Result machineFinished(Player& player, int quality, std::uint32_t* changed) {
    if (changed) *changed = 0;
    if (!api || !handle) return advancements::Result::NotReady;
    auto event = nlohmann::json{{"quality", quality}}.dump();
    return api->trigger(&player, "cpp_demo:machine_finished", event.c_str(), changed);
}

advancements::Result queryMachineAdvancement(Player& player, advancements::Progress& out) {
    out = {};
    return api ? api->getProgress(&player, "cpp_demo:machine", &out) : advancements::Result::NotReady;
}
}
