// [CHOSEN, not recovered] Project Reality's HUD variables and the hudItems commands that let HUD
// content declare its own. Not retail: PR's client added them through its rhooks DLL.
#ifndef MENU_PRHUDVARIABLES_H
#define MENU_PRHUDVARIABLES_H
#include "../Core/BuildConfig.h"
#if !DEDICATED
#include <string>
namespace dice { namespace hfe {
namespace io { class PlayerInput; }
namespace hud {

// Once per process, before the HUD setup scripts run: registers every HUD variable PR's HUD content
// binds to that the engine does not register itself, and the console commands
// hudItems.add{Bool,Char,Wchar,Int,Float}HudItem <name>, which register a new variable of that type
// with a zero or empty value and leave an already registered name unchanged. Each variable keeps
// PR's initial value until the feature that drives it is implemented.
void registerPrHudVariables();

// Sets the bool HUD variable name and clears it after seconds of wall-clock time; a later call for
// the same name replaces the deadline. Does nothing for a name that is not a bool HUD variable.
void showHudVariableFor(const std::string& name, float seconds);

// Clears the variables whose showHudVariableFor deadline has passed. Called once per input pump.
void updateTimedHudVariables();

// Shows the supply amount of the crate in reach through CloseToSupply and SupplyAmountString;
// amount 0, no crate, clears CloseToSupply and keeps the text.
void showSupplyAmount(int amount);

// Shows the spawn block reason from GLPrSpawnBlock through SpawnBlock and SpawnReady: reason 0x10,
// no spawn point selected, clears SpawnReady instead; 0 clears the block.
void showSpawnBlock(int reason);

// Shows the black screen mode from GLPrBlackScreen through PrBlackScreen and PrBlackScreenFast:
// 0 off, 1 on, 2 on with the fast fade. Other values change nothing.
void showBlackScreen(int mode);

// Shows the ACSYS squad state from GLPrAssetSquadState through isAssetSL (bit 0) and
// isAssetLocked (bit 1).
void showAssetSquadState(int flags);

// Shows packet loss, each a fraction of the packets that way, through clientToServerLoss
// ("N% up") and serverToClientLoss ("N% down"), and colours each through clientToServerIcon /
// serverToClientIcon: 0 up to 2%, 1 above 2%, 2 above 5%, 3 above 8%.
void showPacketLoss(float up, float down);
// Empties both loss texts and sets both levels to 0.
void clearPacketLoss();

// Project Reality's bleed and pain HUD, one call per game tick for the local soldier. hp is its
// armour's hit points, criticalDamage its template's criticalDamage: at or below it the soldier
// bleeds (BleedShow, BleedGreyoutShow, the BleedTunnelBlink cycle, and BleedTunnelAlpha /
// BleedGreyoutAlpha ramping towards 0 hp). A drop in hp since the previous call shows BleedPainShow
// with a BleedPainAlpha and duration scaled by the drop. Tuning comes from the Bleed*Min/Max and
// *Seconds variables the HUD content sets. hp <= 0 resets.
void updateBleedHud(float hp, float criticalDamage, unsigned int tick);
// Hides everything and forgets the last hit points; for no soldier or a new one.
void resetBleedHud();

// Project Reality's coax toggle and fire block, for each new local input sample. hasCoax: the local
// player's vehicle has a secondary weapon whose template sets isCoax; a change leaves coax. A
// weapon-select key leaves coax, and it or the fire-rate key blocks fire until fire is released.
// With coax, the toggle-weapon key is consumed and switches coax, also blocking fire; while coax is
// on, fire moves to alt-fire, otherwise alt-fire is cleared. fcs_coax_enabled shows whether coax is on.
void filterWeaponInput(io::PlayerInput& input, bool hasCoax);
// Shows one of the vehicle's weapons through PrimaryWeapon{R,G,B,A} or SecondaryWeapon{R,G,B,A}:
// white when selected, grey when not; red when damaged, orange while delayToUseLeft, the share of
// its delayToUse still to run, is above 0, which also drives {Primary,Secondary}DelayToUse{Show,Time}.
// Without coax both weapons count as selected; with it, the primary unless coax is on.
void showWeaponState(bool secondary, bool damaged, float delayToUseLeft);

} } }
#endif
#endif
