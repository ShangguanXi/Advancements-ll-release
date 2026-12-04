#pragma once
#include "advancements/Api.h"

namespace example {
// Call load() from your mod's load; disable() before unloading/releasing state.
bool load();
bool disable();
// Call from your server-side machine completion handler, not the client UI thread.
advancements::Result machineFinished(Player& player, int quality, std::uint32_t* changed);
advancements::Result queryMachineAdvancement(Player& player, advancements::Progress& out);
}
