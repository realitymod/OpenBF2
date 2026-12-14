// [CHOSEN, not recovered] Project Reality's HUD variables and the hudItems commands that let HUD
// content declare its own. Not retail: PR's client added them through its rhooks DLL.
#ifndef MENU_PRHUDVARIABLES_H
#define MENU_PRHUDVARIABLES_H
#include "../Core/BuildConfig.h"
#if !DEDICATED
#include <string>
namespace dice { namespace hfe { namespace hud {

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

// Applies a PR game-logic event 10 value from the server. The low 16 bits select the event:
// 0x10 is the supply amount of the crate in reach in the high 16 bits, shown through CloseToSupply
// and SupplyAmountString (amount 0, no crate, clears CloseToSupply and keeps the text). Other
// values are ignored.
void handlePrGameEvent(unsigned int value);

// Shows the spawn block reason from GLPrSpawnBlock through SpawnBlock and SpawnReady: reason 0x10,
// no spawn point selected, clears SpawnReady instead; 0 clears the block.
void showSpawnBlock(int reason);

} } }
#endif
#endif
