// [CHOSEN, not recovered] Project Reality's HUD setters (PrHudVariables.cpp) against a real
// HudInformationLayer. /FORCE covers the console commands the decoders never call.
#include <cstdio>
#include <new>
#include <string>
#include "../BF2/Core/EventManager.h"
#include "../BF2/Game/HudInformationLayer.h"
#include "../BF2/Menu/PrHudVariables.h"
#include "../BF2/IO/Input/PlayerInput.h"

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

    bool assetSquadLeader = false;
    bool assetsLocked = false;
    layer.registerBool("isAssetSL", &assetSquadLeader);
    layer.registerBool("isAssetLocked", &assetsLocked);
    bool* const assetSL = layer.getBoolByName("isAssetSL");
    bool* const locked = layer.getBoolByName("isAssetLocked");
    check(assetSL && locked, "asset squad variables registered");
    if (!assetSL || !locked)
        return 1;
    hud::showAssetSquadState(3);
    check(*assetSL && *locked, "flags 3 is a locked asset squad leader");
    hud::showAssetSquadState(1);
    check(*assetSL && !*locked, "flags 1 is an unlocked asset squad leader");
    hud::showAssetSquadState(0);
    check(!*assetSL && !*locked, "flags 0 clears both");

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

    // Bleed and pain, with PR's tuning from HudElementsBleed.con
    struct { const char* name; float value; } bleedFloats[] = {
        {"BleedTunnelBlinkSeconds", 0.5f}, {"BleedTunnelNoBlinkSeconds", 3.5f},
        {"BleedTunnelAlphaMin", 0.35f}, {"BleedTunnelAlphaMax", 1.5f},
        {"BleedGreyoutAlphaMin", 0.25f}, {"BleedGreyoutAlphaMax", 1.0f},
        {"BleedPainAlphaHpMin", 2.0f}, {"BleedPainAlphaHpMax", 20.0f},
        {"BleedPainAlphaMin", 0.25f}, {"BleedPainAlphaMax", 0.95f},
        {"BleedPainSecondsHpMin", 20.0f}, {"BleedPainSecondsHpMax", 50.0f},
        {"BleedPainSecondsMin", 0.1f}, {"BleedPainSecondsMax", 0.15f},
        {"BleedTunnelAlpha", 0.0f}, {"BleedGreyoutAlpha", 0.0f}, {"BleedPainAlpha", 0.0f}};
    static float bleedValues[sizeof(bleedFloats) / sizeof(bleedFloats[0])];
    for (unsigned i = 0; i < sizeof(bleedFloats) / sizeof(bleedFloats[0]); ++i)
    {
        bleedValues[i] = bleedFloats[i].value;
        layer.registerFloat(bleedFloats[i].name, &bleedValues[i]);
    }
    static bool bleedShow, tunnelBlink, greyoutShow, painShow;
    layer.registerBool("BleedShow", &bleedShow);
    layer.registerBool("BleedTunnelBlink", &tunnelBlink);
    layer.registerBool("BleedGreyoutShow", &greyoutShow);
    layer.registerBool("BleedPainShow", &painShow);
    float* const tunnelAlpha = layer.getFloatByName("BleedTunnelAlpha");
    float* const greyoutAlpha = layer.getFloatByName("BleedGreyoutAlpha");
    float* const painAlpha = layer.getFloatByName("BleedPainAlpha");
    const float critical = 75.0f;
    auto near = [](float a, float b) { return a - b < 0.001f && b - a < 0.001f; };

    hud::resetBleedHud();
    hud::updateBleedHud(100.0f, critical, 1000);
    check(!bleedShow && !greyoutShow && !tunnelBlink && !painShow, "healthy: nothing shown");
    hud::updateBleedHud(99.0f, critical, 1001);
    check(!painShow, "a 1 hp drop is below the pain threshold");
    hud::updateBleedHud(89.0f, critical, 1002);
    check(painShow && near(*painAlpha, 0.25f + 0.7f * (8.0f / 18.0f)), "a 10 hp drop flashes pain");
    hud::updateBleedHud(89.0f, critical, 1004);
    check(painShow, "pain lasts while the 0.1 s spike runs (3 ticks)");
    hud::updateBleedHud(89.0f, critical, 1005);
    check(!painShow, "pain ends after its duration");
    hud::updateBleedHud(75.0f, critical, 1006);
    check(bleedShow && greyoutShow && tunnelBlink, "at criticalDamage: bleeding, the tunnel blinks at once");
    check(near(*tunnelAlpha, 0.35f) && near(*greyoutAlpha, 0.25f), "alphas start at their minimum");
    hud::updateBleedHud(75.0f, critical, 1006 + 14);
    check(tunnelBlink, "blink stays on for 0.5 s (15 ticks)");
    hud::updateBleedHud(75.0f, critical, 1006 + 15);
    check(!tunnelBlink, "then off");
    hud::updateBleedHud(75.0f, critical, 1006 + 15 + 105);
    check(tunnelBlink, "and on again after 3.5 s (105 ticks)");
    hud::updateBleedHud(37.5f, critical, 1200);
    check(near(*tunnelAlpha, 0.35f + 1.15f * 0.5f) && near(*greyoutAlpha, 0.25f + 0.75f * 0.5f),
          "alphas ramp towards 0 hp");
    hud::updateBleedHud(80.0f, critical, 1201);
    check(!bleedShow && !greyoutShow && !tunnelBlink, "healed above criticalDamage: bleeding ends");
    hud::updateBleedHud(50.0f, 0.0f, 1202);
    check(!bleedShow, "criticalDamage 0 never bleeds");
    hud::updateBleedHud(0.0f, critical, 1203);
    check(!bleedShow && !painShow, "0 hp resets");
    hud::updateBleedHud(60.0f, critical, 1204);
    check(!painShow, "the first sample after a reset is not a hit");

    bool coaxEnabled = true;
    float primary[4] = {}, secondary[4] = {};
    bool primaryDelayShow = false, secondaryDelayShow = false;
    float primaryDelayTime = -1.0f, secondaryDelayTime = -1.0f;
    layer.registerBool("fcs_coax_enabled", &coaxEnabled);
    const char* const channels[4] = { "R", "G", "B", "A" };
    for (int i = 0; i < 4; ++i)
    {
        layer.registerFloat(std::string("PrimaryWeapon") + channels[i], &primary[i]);
        layer.registerFloat(std::string("SecondaryWeapon") + channels[i], &secondary[i]);
    }
    layer.registerBool("PrimaryDelayToUseShow", &primaryDelayShow);
    layer.registerFloat("PrimaryDelayToUseTime", &primaryDelayTime);
    layer.registerBool("SecondaryDelayToUseShow", &secondaryDelayShow);
    layer.registerFloat("SecondaryDelayToUseTime", &secondaryDelayTime);
    auto isColour = [](const float* c, float r, float g, float b) {
        return c[0] == r && c[1] == g && c[2] == b && c[3] == 1.0f;
    };

    io::PlayerInput input = {};
    auto sample = [&](float fire, io::PlayerInputMap pressedKey, bool hasCoax) {
        input = io::PlayerInput();
        input.inputs[io::PIFire] = fire;
        input.inputs[io::PIAltFire] = 0.5f;
        if (pressedKey != io::PIFire)
            input.inputs[pressedKey] = 1.0f;
        hud::filterWeaponInput(input, hasCoax);
    };
    sample(1.0f, io::PIFire, false);
    check(input.inputs[io::PIFire] == 1.0f && input.inputs[io::PIAltFire] == 0.5f && !coaxEnabled,
          "no coax: fire and alt-fire pass");
    sample(1.0f, io::PIWeaponSelect3, false);
    check(input.inputs[io::PIFire] == 0.0f, "a weapon select blocks a held fire");
    sample(1.0f, io::PIFire, false);
    check(input.inputs[io::PIFire] == 0.0f, "fire stays blocked while held");
    sample(0.0f, io::PIFire, false);
    sample(1.0f, io::PIFire, false);
    check(input.inputs[io::PIFire] == 1.0f, "released fire unblocks");
    sample(1.0f, io::PIToggleFireRate, false);
    check(input.inputs[io::PIFire] == 0.0f, "a fire-rate toggle blocks fire");
    sample(1.0f, io::PIToggleWeapon, false);
    check(input.inputs[io::PIToggleWeapon] == 1.0f && !coaxEnabled,
          "no coax: the toggle key passes through");
    sample(0.0f, io::PIFire, false);

    sample(0.0f, io::PIToggleWeapon, true);
    check(coaxEnabled && input.inputs[io::PIToggleWeapon] == 0.0f, "coax: the toggle key switches coax on");
    sample(1.0f, io::PIFire, true);
    check(input.inputs[io::PIFire] == 0.0f && input.inputs[io::PIAltFire] == 0.0f,
          "a toggle blocks fire until it is released");
    sample(0.0f, io::PIFire, true);
    sample(1.0f, io::PIFire, true);
    check(input.inputs[io::PIFire] == 0.0f && input.inputs[io::PIAltFire] == 1.0f,
          "coax on: fire moves to alt-fire");
    sample(0.0f, io::PIFire, true);
    check(input.inputs[io::PIAltFire] == 0.0f, "coax on: alt-fire follows fire");
    hud::showWeaponState(false, false, 0.0f);
    hud::showWeaponState(true, false, 0.0f);
    check(isColour(primary, 0.4f, 0.4f, 0.4f) && isColour(secondary, 1.0f, 1.0f, 1.0f),
          "coax on: the secondary is selected");
    sample(1.0f, io::PIToggleWeapon, true);
    check(!coaxEnabled && input.inputs[io::PIFire] == 1.0f && input.inputs[io::PIAltFire] == 0.0f,
          "coax off again; the toggling sample still fires the primary, as in rhooks");
    sample(1.0f, io::PIFire, true);
    check(input.inputs[io::PIFire] == 0.0f && input.inputs[io::PIAltFire] == 0.0f,
          "coax off: alt-fire cleared, fire still blocked");
    sample(0.0f, io::PIToggleWeapon, true);
    sample(0.0f, io::PIWeaponSelect1, true);
    check(!coaxEnabled, "a weapon select leaves coax");
    sample(0.0f, io::PIToggleWeapon, true);
    sample(0.0f, io::PIFire, false);
    check(!coaxEnabled, "leaving the coax vehicle leaves coax");

    hud::showWeaponState(false, false, 0.0f);
    hud::showWeaponState(true, false, 0.0f);
    check(isColour(primary, 1.0f, 1.0f, 1.0f) && isColour(secondary, 1.0f, 1.0f, 1.0f),
          "no coax: both weapons selected");
    hud::showWeaponState(false, true, 0.5f);
    check(isColour(primary, 1.0f, 0.0f, 0.0f) && primaryDelayShow && primaryDelayTime == 0.5f,
          "damaged wins over delayed, delay still shown");
    hud::showWeaponState(true, false, 0.25f);
    check(isColour(secondary, 1.0f, 0.5f, 0.0f) && secondaryDelayShow && secondaryDelayTime == 0.25f,
          "delayed is orange");
    hud::showWeaponState(true, false, 0.0f);
    check(!secondaryDelayShow && secondaryDelayTime == 0.0f, "ready clears the delay");
    sample(0.0f, io::PIToggleWeapon, true);
    hud::showWeaponState(false, true, 0.0f);
    hud::showWeaponState(true, false, 0.3f);
    check(isColour(primary, 0.8f, 0.2f, 0.3f) && isColour(secondary, 1.0f, 0.5f, 0.0f),
          "coax on: damaged and delayed colours of the unselected and selected weapon");

    g_hudInformationLayer = nullptr;
    std::printf("%u checks, %u failures\n", checks, failures);
    return failures ? 1 : 0;
}
