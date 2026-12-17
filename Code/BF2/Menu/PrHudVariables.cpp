// [CHOSEN, not recovered] Project Reality's HUD variables and hudItems.add*HudItem commands.
// PR's HUD content binds nodes to these names; an unknown name is a fatal HUD-builder error.
#include "PrHudVariables.h"
#if !DEDICATED
#include "../Core/ConsoleObjectBase.h"
#include "../Core/ConsoleObjectMacro.h"
#include "../Core/ConsoleObjects.h"
#include "../Game/HudInformationLayer.h"
#include "../IO/Input/PlayerInput.h"
#include <chrono>
#include <deque>
#include <initializer_list>
#include <list>
#include <map>
#include <string>

namespace dice { namespace hfe {
extern IBase* g_hudInformationLayer;
namespace hud {
namespace {

HudInformationLayer& layer()
{
    return *static_cast<HudInformationLayer*>(g_hudInformationLayer);
}

// Deques keep each element's address when they grow; the layer stores those addresses.
std::deque<bool> s_bools;
std::deque<int> s_ints;
std::deque<float> s_floats;
std::deque<const char*> s_strings;
std::deque<const wchar_t*> s_wideStrings;

bool isRegistered(const std::string& name)
{
    HudInformationLayer& hud = layer();
    return hud.getBoolByName(name) || hud.getIntByName(name) || hud.getFloatByName(name)
        || hud.getStringByName(name) || hud.getWideStringByName(name);
}

void addBool(const std::string& name, bool value = false)
{
    if (isRegistered(name)) return;
    s_bools.push_back(value);
    layer().registerBool(name, &s_bools.back());
}

void addInt(const std::string& name, int value = 0)
{
    if (isRegistered(name)) return;
    s_ints.push_back(value);
    layer().registerInt(name, &s_ints.back());
}

void addFloat(const std::string& name, float value = 0.0f)
{
    if (isRegistered(name)) return;
    s_floats.push_back(value);
    layer().registerFloat(name, &s_floats.back());
}

// HudInformationLayer::updateString releases the old value with operator delete unless it is the
// layer's own empty sentinel, so an initial empty value is a heap allocation it may release.
void addString(const std::string& name)
{
    if (isRegistered(name)) return;
    char* empty = static_cast<char*>(::operator new(sizeof(char)));
    *empty = 0;
    s_strings.push_back(empty);
    layer().registerString(name, &s_strings.back());
}

void addWideString(const std::string& name)
{
    if (isRegistered(name)) return;
    wchar_t* empty = static_cast<wchar_t*>(::operator new(sizeof(wchar_t)));
    *empty = 0;
    s_wideStrings.push_back(empty);
    layer().registerWideString(name, &s_wideStrings.back());
}

std::list<ConsoleObject*> bindings;

// One std::string argument (passed raw, not converted), no result.
class AddHudItemBinding final : public ConsoleObjectBaseImpl {
public:
    AddHudItemBinding(const char* name, void (*add)(const std::string&))
        : m_add(add)
    {
        m_objectName = consoleDefaultName();
        m_functionName = name;
        m_type = 0;
        m_isDynamic = false;
        m_access = consoleDefaultAccess();
        m_category = consoleDefaultCategory();
        m_minNoArgs = 1;
        m_maxNoArgs = 1;
        m_returnType = "void";
        m_hasReturnValue = false;
        m_argTypes[0] = "std::string";
        m_argNeedsConversion[0] = 0;
        bindings.push_back(this);
    }

    bool isObjectActive() const override { return g_hudInformationLayer != nullptr; }

    void executeObjectMethod() override
    {
        if (m_argCount != 1) return;
        m_hasReturnValue = false;
        m_add(*m_args[0]);
    }

    void setArgFromString(int, const std::string&) override {}
    std::string getReturnValueAsString() const override { return std::string(); }

private:
    void (*m_add)(const std::string&);
};

void addBoolItem(const std::string& name) { addBool(name); }
void addCharItem(const std::string& name) { addString(name); }
void addWcharItem(const std::string& name) { addWideString(name); }
void addIntItem(const std::string& name) { addInt(name); }
void addFloatItem(const std::string& name) { addFloat(name); }

SetConsoleClassDefaults s_defaults("HudItems", 2, 0);
AddHudItemBinding s_addBool("addBoolHudItem", addBoolItem);
AddHudItemBinding s_addChar("addCharHudItem", addCharItem);
AddHudItemBinding s_addWchar("addWcharHudItem", addWcharItem);
AddHudItemBinding s_addInt("addIntHudItem", addIntItem);
AddHudItemBinding s_addFloat("addFloatHudItem", addFloatItem);

std::string number(int value) { return std::to_string(value); }

} // namespace

void registerPrHudVariables()
{
    static bool registered = false;
    if (registered) return;
    registered = true;
    mainConsoleObjects->registerConsoleObjects(bindings);

    // Content helpers.
    addBool("Always", true);
    addBool("Never");

    // Renderer: thermal sight (TASKS_CLIENT T6.2).
    addBool("TisActive");

    // Weapons: missile mode, prone-only reload (T3.4), zoom (T4.4), coax and weapon HUD (T4.6).
    addInt("MissileMode");
    addBool("ReloadBlocked");
    addBool("StandBlocked");
    addInt("WeaponZoom");
    addBool("fcs_coax_enabled");
    for (const char* weapon : {"Primary", "Secondary"}) {
        const std::string prefix(weapon);
        for (const char* channel : {"R", "G", "B", "A"})
            addFloat(prefix + "Weapon" + channel, 1.0f);
        addBool(prefix + "DelayToUseShow");
        addFloat(prefix + "DelayToUseTime");
    }

    // Input: crouch toggle (T4.5), hardware mouse (T4.10).
    addBool("CrouchToggleSetting", true);
    addBool("CrouchToggleStatus");
    addBool("HardwareMouseEnabled");

    // Fire-control system and rangefinder (T4.8).
    addWideString("FcsDistanceString");
    addBool("HasLaserRangefinder");
    addBool("HasManualRangefinder");
    addInt("ManualRangefinderType");
    addBool("FcsRangefinderActive");
    addBool("FcsRangefinderReady");
    addBool("HasRangeFinderRollCompensation");
    addBool("HasRangeFinderHeightCompensation");
    addBool("HasRangeFinderParallaxCompensation");
    addBool("HasRangeFinderVelocityCompensation");
    addBool("FcsMarkerShow");
    addInt("fcs_type");
    addBool("FcsGunReady");
    addInt("FcsSightXPos");
    addInt("FcsSightYPos");
    addInt("fcs_sight_x_pos_max", 400);
    addInt("fcs_sight_y_pos_max", 300);
    addInt("fcs_yawBundle");
    addFloat("fcs_yawTarget");
    addInt("fcs_pitchBundle");
    addFloat("fcs_pitchTarget");
    addFloat("fcs_impact_x");
    addFloat("fcs_impact_y");
    addFloat("fcs_impact_z");
    addInt("fcs_impact_area");
    addFloat("fcs_hud_roll");
    addInt("fcs_hud_transform");

    // Bleed and pain (T5.5), ability bar (T5.3), lagometer (T5.4).
    for (const char* name : {"BleedShow", "BleedTunnelBlink", "BleedGreyoutShow", "BleedPainShow"})
        addBool(name);
    for (const char* name : {"BleedTunnelAlpha", "BleedTunnelAlphaMin", "BleedTunnelAlphaMax",
                             "BleedTunnelBlinkSeconds", "BleedTunnelNoBlinkSeconds",
                             "BleedPainSecondsHpMin", "BleedPainSecondsHpMax", "BleedPainSecondsMin",
                             "BleedPainSecondsMax", "BleedPainAlpha", "BleedPainAlphaHpMin",
                             "BleedPainAlphaHpMax", "BleedPainAlphaMin", "BleedPainAlphaMax",
                             "BleedGreyoutAlpha", "BleedGreyoutAlphaMin", "BleedGreyoutAlphaMax"})
        addFloat(name);
    addBool("AbilityBarFull");
    addWideString("clientToServerLoss");
    addWideString("serverToClientLoss");
    addInt("serverToClientIcon");
    addInt("clientToServerIcon");

    // Server game events: Mumble (T10.13), supply (T8.19), spawn block (T8.15), black screen
    // (T5.9), asset squad state (T5.7).
    addInt("MumbleTotp");
    addWideString("SupplyAmountString");
    addBool("CloseToSupply");
    addInt("SpawnBlock");
    addBool("SpawnReady");
    addBool("PrBlackScreen");
    addBool("PrBlackScreenFast");
    addBool("isAssetSL");
    addBool("isAssetLocked");

    // Tutorial (T4.14).
    addBool("tutorial_enabled");
    addWideString("tutorial_subtitles");
    addBool("tutorial_subtitles_enabled");
    addBool("tutorial_objectives_enabled");
    addWideString("tutorial_objectives_title");
    addWideString("tutorial_objectives");
    addBool("tutorial_image_enabled");
    addString("tutorial_image");
    addInt("tutorial_image_size");
    addInt("tutorial_image_x");
    addInt("tutorial_image_y");
    addBool("tutorial_menu_secondary_enabled");
    for (int i = 0; i < 10; ++i) {
        addWideString("tutorial_menu_button_main_" + number(i));
        addWideString("tutorial_menu_button_secondary_" + number(i));
    }

    // Kit customisation menu (T5.10).
    for (int team = 1; team <= 2; ++team) {
        for (int kit = 0; kit <= 6; ++kit) {
            const std::string slot = "Team" + number(team) + "Kit" + number(kit);
            addBool(slot + "HasAlt");
            addBool(slot + "StdSelected");
            addString(slot + "StdPath");
            addString(slot + "AltPath");
            for (int icon = 0; icon <= 5; ++icon) {
                for (const char* variant : {"Std", "Alt"}) {
                    const std::string ability = slot + variant + "AbilityIcon" + number(icon);
                    addBool(ability + "Show");
                    addString(ability + "Path");
                }
            }
        }
    }
}

namespace {
std::map<std::string, std::chrono::steady_clock::time_point> s_timedHudVariables;
}

void showHudVariableFor(const std::string& name, float seconds)
{
    bool* const value = layer().getBoolByName(name);
    if (!value) return;
    *value = true;
    s_timedHudVariables[name] = std::chrono::steady_clock::now()
        + std::chrono::milliseconds(static_cast<long long>(seconds * 1000.0f));
}

void showSupplyAmount(int amount)
{
    if (!g_hudInformationLayer)
        return;
    if (bool* const close = layer().getBoolByName("CloseToSupply"))
        *close = amount != 0;
    const wchar_t** const text = layer().getWideStringByName("SupplyAmountString");
    if (amount != 0 && text)
        layer().updateWideString(text, std::to_wstring(amount).c_str());
}

void showSpawnBlock(int reason)
{
    if (!g_hudInformationLayer)
        return;
    const int noSpawnPointSelected = 0x10;
    const bool spawnPointSelected = reason != noSpawnPointSelected;
    if (int* const block = layer().getIntByName("SpawnBlock"))
        *block = spawnPointSelected ? reason : 0;
    if (bool* const ready = layer().getBoolByName("SpawnReady"))
        *ready = spawnPointSelected;
}

void showBlackScreen(int mode)
{
    if (!g_hudInformationLayer || mode < 0 || mode > 2)
        return;
    if (bool* const on = layer().getBoolByName("PrBlackScreen"))
        *on = mode != 0;
    if (bool* const fast = layer().getBoolByName("PrBlackScreenFast"))
        *fast = mode == 2;
}

void showAssetSquadState(int flags)
{
    if (!g_hudInformationLayer)
        return;
    if (bool* const assetSL = layer().getBoolByName("isAssetSL"))
        *assetSL = (flags & 1) != 0;
    if (bool* const locked = layer().getBoolByName("isAssetLocked"))
        *locked = (flags & 2) != 0;
}

namespace {
int packetLossLevel(float loss)
{
    if (loss > 0.08f) return 3;
    if (loss > 0.05f) return 2;
    if (loss > 0.02f) return 1;
    return 0;
}

void setPacketLoss(const char* textName, const char* levelName, const std::wstring& text, int level)
{
    if (const wchar_t** const value = layer().getWideStringByName(textName))
        layer().updateWideString(value, text.c_str());
    if (int* const value = layer().getIntByName(levelName))
        *value = level;
}
}

void showPacketLoss(float up, float down)
{
    if (!g_hudInformationLayer)
        return;
    setPacketLoss("clientToServerLoss", "clientToServerIcon",
                  std::to_wstring(static_cast<int>(up * 100.0f)) + L"% up", packetLossLevel(up));
    setPacketLoss("serverToClientLoss", "serverToClientIcon",
                  std::to_wstring(static_cast<int>(down * 100.0f)) + L"% down", packetLossLevel(down));
}

void clearPacketLoss()
{
    if (!g_hudInformationLayer)
        return;
    setPacketLoss("clientToServerLoss", "clientToServerIcon", std::wstring(), 0);
    setPacketLoss("serverToClientLoss", "serverToClientIcon", std::wstring(), 0);
}

namespace {
struct BleedState
{
    bool haveLastHp;
    float lastHp;
    unsigned int blinkToggleTick;
    unsigned int painHideTick;
};
BleedState s_bleed = { false, 0.0f, 0, 0 };
const float ticksPerSecond = 30.0f;

float bleedFloat(const char* name)
{
    const float* const value = layer().getFloatByName(name);
    return value ? *value : 0.0f;
}
void setBleedFloat(const char* name, float value)
{
    if (float* const target = layer().getFloatByName(name))
        *target = value;
}
bool bleedBool(const char* name)
{
    const bool* const value = layer().getBoolByName(name);
    return value && *value;
}
void setBleedBool(const char* name, bool value)
{
    if (bool* const target = layer().getBoolByName(name))
        *target = value;
}
float lerp(float from, float to, float t)
{
    return from + (to - from) * t;
}
float rangeFraction(float value, float from, float to)
{
    if (to <= from)
        return value >= to ? 1.0f : 0.0f;
    const float t = (value - from) / (to - from);
    return t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
}
unsigned int ticksFor(float seconds)
{
    return seconds > 0.0f ? static_cast<unsigned int>(seconds * ticksPerSecond) : 0u;
}

void hideBleeding()
{
    setBleedBool("BleedShow", false);
    setBleedBool("BleedTunnelBlink", false);
    setBleedBool("BleedGreyoutShow", false);
    s_bleed.blinkToggleTick = 0;
}

void showBleeding(float hp, float criticalDamage, unsigned int tick)
{
    setBleedBool("BleedShow", true);
    setBleedBool("BleedGreyoutShow", true);
    if (tick >= s_bleed.blinkToggleTick)
    {
        const bool blink = !bleedBool("BleedTunnelBlink");
        setBleedBool("BleedTunnelBlink", blink);
        s_bleed.blinkToggleTick = tick + ticksFor(bleedFloat(blink ? "BleedTunnelBlinkSeconds"
                                                                   : "BleedTunnelNoBlinkSeconds"));
    }
    const float bleeding = 1.0f - hp / criticalDamage;
    setBleedFloat("BleedTunnelAlpha",
                  lerp(bleedFloat("BleedTunnelAlphaMin"), bleedFloat("BleedTunnelAlphaMax"), bleeding));
    setBleedFloat("BleedGreyoutAlpha",
                  lerp(bleedFloat("BleedGreyoutAlphaMin"), bleedFloat("BleedGreyoutAlphaMax"), bleeding));
}

void updatePain(float hpLost, unsigned int tick)
{
    bool showing = bleedBool("BleedPainShow") && tick < s_bleed.painHideTick;
    const float alphaHpMin = bleedFloat("BleedPainAlphaHpMin");
    const float secondsHpMin = bleedFloat("BleedPainSecondsHpMin");
    if (hpLost > alphaHpMin || hpLost > secondsHpMin)
    {
        const float alpha = lerp(bleedFloat("BleedPainAlphaMin"), bleedFloat("BleedPainAlphaMax"),
                                 rangeFraction(hpLost, alphaHpMin, bleedFloat("BleedPainAlphaHpMax")));
        const float shownAlpha = showing ? bleedFloat("BleedPainAlpha") : 0.0f;
        if (alpha > shownAlpha)
        {
            setBleedFloat("BleedPainAlpha", alpha);
            const float seconds = lerp(bleedFloat("BleedPainSecondsMin"), bleedFloat("BleedPainSecondsMax"),
                                       rangeFraction(hpLost, secondsHpMin, bleedFloat("BleedPainSecondsHpMax")));
            s_bleed.painHideTick = tick + ticksFor(seconds);
        }
        showing = true;
    }
    setBleedBool("BleedPainShow", showing);
}
}

void resetBleedHud()
{
    s_bleed.haveLastHp = false;
    s_bleed.painHideTick = 0;
    if (!g_hudInformationLayer)
        return;
    hideBleeding();
    setBleedBool("BleedPainShow", false);
}

void updateBleedHud(float hp, float criticalDamage, unsigned int tick)
{
    if (!g_hudInformationLayer)
        return;
    if (hp <= 0.0f)
    {
        resetBleedHud();
        return;
    }
    if (criticalDamage > 0.0f && hp <= criticalDamage)
        showBleeding(hp, criticalDamage, tick);
    else
        hideBleeding();
    updatePain(s_bleed.haveLastHp ? s_bleed.lastHp - hp : 0.0f, tick);
    s_bleed.lastHp = hp;
    s_bleed.haveLastHp = true;
}

namespace {
struct CoaxState
{
    bool hasCoax;
    bool coaxEnabled;
    bool fireBlocked;
};
CoaxState s_coax = {};

bool pressed(const io::PlayerInput& input, io::PlayerInputMap key)
{
    return input.inputs[key] != 0.0f;
}
}

void filterWeaponInput(io::PlayerInput& input, bool hasCoax)
{
    if (hasCoax != s_coax.hasCoax)
    {
        s_coax.hasCoax = hasCoax;
        s_coax.coaxEnabled = false;
    }
    for (int key = io::PIWeaponSelect1; key <= io::PIWeaponSelect6; ++key)
    {
        if (pressed(input, static_cast<io::PlayerInputMap>(key)))
        {
            s_coax.coaxEnabled = false;
            s_coax.fireBlocked = true;
            break;
        }
    }
    if (pressed(input, io::PIToggleFireRate))
        s_coax.fireBlocked = true;
    if (!pressed(input, io::PIFire))
        s_coax.fireBlocked = false;
    else if (s_coax.fireBlocked)
        input.inputs[io::PIFire] = 0.0f;

    if (s_coax.hasCoax)
    {
        if (pressed(input, io::PIToggleWeapon))
        {
            s_coax.coaxEnabled = !s_coax.coaxEnabled;
            input.inputs[io::PIToggleWeapon] = 0.0f;
            s_coax.fireBlocked = true;
        }
        input.inputs[io::PIAltFire] = s_coax.coaxEnabled ? input.inputs[io::PIFire] : 0.0f;
        if (s_coax.coaxEnabled)
            input.inputs[io::PIFire] = 0.0f;
    }

    if (!g_hudInformationLayer)
        return;
    if (bool* const coaxEnabled = layer().getBoolByName("fcs_coax_enabled"))
        *coaxEnabled = s_coax.coaxEnabled;
}

void showWeaponState(bool secondary, bool damaged, float delayToUseLeft)
{
    if (!g_hudInformationLayer)
        return;
    const bool coaxOn = s_coax.hasCoax && s_coax.coaxEnabled;
    const bool selected = !s_coax.hasCoax || (secondary ? coaxOn : !coaxOn);
    const bool delayed = delayToUseLeft > 0.0f;
    static const float colours[3][2][4] = {
        { { 0.4f, 0.4f, 0.4f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f } },   // ready: unselected, selected
        { { 0.8f, 0.4f, 0.2f, 1.0f }, { 1.0f, 0.5f, 0.0f, 1.0f } },   // delayed
        { { 0.8f, 0.2f, 0.3f, 1.0f }, { 1.0f, 0.0f, 0.0f, 1.0f } },   // damaged
    };
    const float* const colour = colours[damaged ? 2 : delayed ? 1 : 0][selected ? 1 : 0];

    const std::string prefix = secondary ? "Secondary" : "Primary";
    const char* const channels[4] = { "R", "G", "B", "A" };
    for (int i = 0; i < 4; ++i)
        if (float* const value = layer().getFloatByName(prefix + "Weapon" + channels[i]))
            *value = colour[i];
    if (bool* const show = layer().getBoolByName(prefix + "DelayToUseShow"))
        *show = delayed;
    if (float* const time = layer().getFloatByName(prefix + "DelayToUseTime"))
        *time = delayed ? delayToUseLeft : 0.0f;
}

void updateTimedHudVariables()
{
    const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
    for (auto it = s_timedHudVariables.begin(); it != s_timedHudVariables.end();) {
        if (it->second > now) { ++it; continue; }
        if (bool* const value = layer().getBoolByName(it->first))
            *value = false;
        it = s_timedHudVariables.erase(it);
    }
}

} } }
#endif
