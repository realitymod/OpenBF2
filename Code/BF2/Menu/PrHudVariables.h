// [CHOSEN, not recovered] Project Reality's HUD variables and the hudItems commands that let HUD
// content declare its own. Not retail: PR's client added them through its rhooks DLL.
#ifndef MENU_PRHUDVARIABLES_H
#define MENU_PRHUDVARIABLES_H
#include "../Core/BuildConfig.h"
#if !DEDICATED
namespace dice { namespace hfe { namespace hud {

// Once per process, before the HUD setup scripts run: registers every HUD variable PR's HUD content
// binds to that the engine does not register itself, and the console commands
// hudItems.add{Bool,Char,Wchar,Int,Float}HudItem <name>, which register a new variable of that type
// with a zero or empty value and leave an already registered name unchanged. Each variable keeps
// PR's initial value until the feature that drives it is implemented.
void registerPrHudVariables();

} } }
#endif
#endif
