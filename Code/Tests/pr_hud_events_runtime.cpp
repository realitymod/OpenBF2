// [CHOSEN, not recovered] Project Reality's HUD setters (PrHudVariables.cpp) against a real
// HudInformationLayer. /FORCE covers the console commands the decoders never call.
#include <cstdio>
#include <new>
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

    bool closeToSupply = false;
    // updateWideString frees the old value with operator delete, as PrHudVariables allocates it.
    wchar_t* const emptyText = static_cast<wchar_t*>(::operator new(sizeof(wchar_t)));
    *emptyText = 0;
    const wchar_t* supplyText = emptyText;
    layer.registerBool("CloseToSupply", &closeToSupply);
    layer.registerWideString("SupplyAmountString", &supplyText);
    bool* const close = layer.getBoolByName("CloseToSupply");
    const wchar_t** const text = layer.getWideStringByName("SupplyAmountString");
    check(close && text, "supply variables registered");
    if (!close || !text)
        return 1;
    hud::showSupplyAmount(205);
    check(*close && std::wstring(*text) == L"205", "an amount shows");
    hud::showSupplyAmount(0);
    check(!*close && std::wstring(*text) == L"205", "no crate clears CloseToSupply, keeps the text");

    bool blackScreen = false;
    bool blackScreenFast = false;
    layer.registerBool("PrBlackScreen", &blackScreen);
    layer.registerBool("PrBlackScreenFast", &blackScreenFast);
    bool* const on = layer.getBoolByName("PrBlackScreen");
    bool* const fast = layer.getBoolByName("PrBlackScreenFast");
    check(on && fast, "black screen variables registered");
    if (!on || !fast)
        return 1;
    hud::showBlackScreen(2);
    check(*on && *fast, "mode 2 is on and fast");
    hud::showBlackScreen(7);
    check(*on && *fast, "an unknown mode changes nothing");
    hud::showBlackScreen(1);
    check(*on && !*fast, "mode 1 is on, not fast");
    hud::showBlackScreen(0);
    check(!*on && !*fast, "mode 0 is off");

    const wchar_t* lossTexts[2];
    int lossLevels[2] = { -1, -1 };
    const char* const lossTextNames[2] = { "clientToServerLoss", "serverToClientLoss" };
    const char* const lossLevelNames[2] = { "clientToServerIcon", "serverToClientIcon" };
    for (int i = 0; i < 2; ++i)
    {
        wchar_t* const empty = static_cast<wchar_t*>(::operator new(sizeof(wchar_t)));
        *empty = 0;
        lossTexts[i] = empty;
        layer.registerWideString(lossTextNames[i], &lossTexts[i]);
        layer.registerInt(lossLevelNames[i], &lossLevels[i]);
    }
    hud::showPacketLoss(0.0f, 0.0f);
    check(std::wstring(lossTexts[0]) == L"0% up" && std::wstring(lossTexts[1]) == L"0% down"
          && lossLevels[0] == 0 && lossLevels[1] == 0, "no loss");
    hud::showPacketLoss(0.03f, 0.09f);
    check(std::wstring(lossTexts[0]) == L"3% up" && lossLevels[0] == 1
          && std::wstring(lossTexts[1]) == L"9% down" && lossLevels[1] == 3, "loss levels");
    hud::showPacketLoss(0.06f, 0.02f);
    check(lossLevels[0] == 2 && lossLevels[1] == 0, "level edges: above 5% and exactly 2%");
    hud::clearPacketLoss();
    check(std::wstring(lossTexts[0]).empty() && std::wstring(lossTexts[1]).empty()
          && lossLevels[0] == 0 && lossLevels[1] == 0, "cleared");

    g_hudInformationLayer = nullptr;
    std::printf("%u checks, %u failures\n", checks, failures);
    return failures ? 1 : 0;
}
