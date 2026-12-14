// [CHOSEN, not recovered] Project Reality's HUD event decoders (PrHudVariables.cpp) against a real
// HudInformationLayer. /FORCE covers the console commands the decoders never call.
#include <cstdio>
#include <string>
#include "../BF2/Core/EventManager.h"
#include "../BF2/Game/HudInformationLayer.h"
#include "../BF2/Menu/PrHudVariables.h"

namespace dice { namespace hfe {
EventManager* eventManager = nullptr;
IBase* g_hudInformationLayer = nullptr;
} }
using namespace dice::hfe;

static unsigned checks, failures;
static void check(bool value, const char* label)
{
    ++checks;
    if (!value) { ++failures; std::printf("FAIL: %s\n", label); }
}

int main()
{
    hud::showSpawnBlock(5);
    check(true, "no layer is a no-op");

    EventManager events;
    eventManager = &events;
    HudInformationLayer layer;
    g_hudInformationLayer = &layer;
    int spawnBlock = -1;
    bool spawnReady = false;
    layer.registerInt("SpawnBlock", &spawnBlock);
    layer.registerBool("SpawnReady", &spawnReady);
    int* const block = layer.getIntByName("SpawnBlock");
    bool* const ready = layer.getBoolByName("SpawnReady");
    check(block && ready, "variables registered");
    if (!block || !ready)
        return 1;

    hud::showSpawnBlock(5);
    check(*block == 5 && *ready, "a reason shows and keeps SpawnReady");
    hud::showSpawnBlock(0x10);
    check(*block == 0 && !*ready, "no spawn point selected clears SpawnReady, not SpawnBlock");
    hud::showSpawnBlock(0);
    check(*block == 0 && *ready, "reason 0 clears the block");

    g_hudInformationLayer = nullptr;
    std::printf("%u checks, %u failures\n", checks, failures);
    return failures ? 1 : 0;
}
