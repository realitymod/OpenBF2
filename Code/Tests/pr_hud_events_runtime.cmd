@echo off
setlocal
rem [CHOSEN, not recovered] PR HUD event decoders on a real HudInformationLayer; /FORCE covers uncalled console code.
call "%~dp0..\Build\vsdevcmd.cmd" x86
set "TASK_ROOT=%~dp0..\.."
if not defined BF2_BUILD_OUT set "BF2_BUILD_OUT=%~dp0..\Build\obj_pr_hud_events"
if not exist "%BF2_BUILD_OUT%" mkdir "%BF2_BUILD_OUT%"
set "TASK_FLAGS=/nologo /O2 /EHsc /std:c++14 /permissive /MD /Z7 /Gy /DDEDICATED=0 /DBF2_PLUGIN_ABI_NATIVE=1 /D_ITERATOR_DEBUG_LEVEL=0 /DPy_NO_ENABLE_SHARED /I%TASK_ROOT%\Code\BF2\External\python-embedded\py-src-2.7.18\Include /I%TASK_ROOT%\Code\BF2\External\python-embedded\py-src-2.7.18\PC %BF2_RUNTIME_OPT%"
for %%F in (Menu\PrHudVariables Game\HudInformationLayer Menu\HudBlinker Core\EventManager Core\ConsoleObjectBase Core\ConsoleObjects Core\StringUtil Core\Debug) do (
  cl %TASK_FLAGS% /FI"%TASK_ROOT%\Code\BF2\Core\BuildConfig.h" /c "%TASK_ROOT%\Code\BF2\%%F.cpp" /Fo"%BF2_BUILD_OUT%\%%~nF.obj"
  if errorlevel 1 exit /b 1
)
cl %TASK_FLAGS% /FI"%TASK_ROOT%\Code\BF2\Core\BuildConfig.h" /c "%~dp0pr_hud_events_runtime.cpp" /Fo"%BF2_BUILD_OUT%\fixture.obj"
if errorlevel 1 exit /b 1
link /nologo /FORCE:UNRESOLVED /OPT:REF /INCREMENTAL:NO /DEBUG /SUBSYSTEM:CONSOLE /OUT:"%BF2_BUILD_OUT%\pr_hud_events_runtime.exe" /PDB:"%BF2_BUILD_OUT%\pr_hud_events_runtime.pdb" "%BF2_BUILD_OUT%\PrHudVariables.obj" "%BF2_BUILD_OUT%\HudInformationLayer.obj" "%BF2_BUILD_OUT%\HudBlinker.obj" "%BF2_BUILD_OUT%\EventManager.obj" "%BF2_BUILD_OUT%\ConsoleObjectBase.obj" "%BF2_BUILD_OUT%\ConsoleObjects.obj" "%BF2_BUILD_OUT%\StringUtil.obj" "%BF2_BUILD_OUT%\Debug.obj" "%BF2_BUILD_OUT%\fixture.obj" user32.lib >"%BF2_BUILD_OUT%\link.log" 2>&1
if not exist "%BF2_BUILD_OUT%\pr_hud_events_runtime.exe" (type "%BF2_BUILD_OUT%\link.log" & exit /b 1)
"%BF2_BUILD_OUT%\pr_hud_events_runtime.exe"
exit /b %errorlevel%
