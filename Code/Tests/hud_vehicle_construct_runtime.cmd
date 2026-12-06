@echo off
setlocal EnableDelayedExpansion
rem [TEMP] Native Vehicle constructor/init and occupied-data tests, uncalled /FORCE leaves.
call "%~dp0..\Build\vsdevcmd.cmd" x86
set "TASK_ROOT=%~dp0..\.."
if not defined BF2_BUILD_OUT set "BF2_BUILD_OUT=%~dp0..\Build\hud_vehicle_construct_20260906\runtime_o2"
if not exist "%BF2_BUILD_OUT%" mkdir "%BF2_BUILD_OUT%"
set "TASK_FLAGS=/nologo /O2 /EHsc /std:c++14 /permissive /MD /Z7 /Gy /DDEDICATED=0 /DBF2_PLUGIN_ABI_NATIVE=1 /D_ITERATOR_DEBUG_LEVEL=0 /DPy_NO_ENABLE_SHARED /I%TASK_ROOT%\Code\BF2\External\python-embedded\py-src-2.7.18\Include /I%TASK_ROOT%\Code\BF2\External\python-embedded\py-src-2.7.18\PC %BF2_RUNTIME_OPT%"
for %%F in (Menu\HudVehicleInformation Menu\BfOccupiedVehicleData Menu\BF2HudManager Menu\HudInformationAdapter Menu\Ref2System Scene\Object\PlayerManager Game\Objects\IPlayer Game\Objects\Fx\PersistentExplosionEffectManager Game\HudInformationLayer Menu\HudBlinker Core\EventManager Core\StringUtil Core\Debug External\BFMeme\Data External\BFMeme\Object External\BFMeme\TypeDescriptor External\BFMeme\System External\BFMeme\NamedObjectRegistry External\BFMeme\Stream External\BFMeme\OStream) do (
  set "TASK_OBJECT=%%F"
  set "TASK_OBJECT=!TASK_OBJECT:\=_!"
  cl %TASK_FLAGS% /FI"%TASK_ROOT%\Code\BF2\Core\BuildConfig.h" /c "%TASK_ROOT%\Code\BF2\%%F.cpp" /Fo"%BF2_BUILD_OUT%\!TASK_OBJECT!.obj" >>"%BF2_BUILD_OUT%\compile.log" 2>&1
  if errorlevel 1 (type "%BF2_BUILD_OUT%\compile.log" & exit /b 1)
)
cl %TASK_FLAGS% /FI"%TASK_ROOT%\Code\BF2\Core\BuildConfig.h" /c "%~dp0hud_vehicle_construct_runtime.cpp" /Fo"%BF2_BUILD_OUT%\fixture.obj" >>"%BF2_BUILD_OUT%\compile.log" 2>&1
if errorlevel 1 (type "%BF2_BUILD_OUT%\compile.log" & exit /b 1)
link /nologo /FORCE:UNRESOLVED /OPT:REF /INCREMENTAL:NO /DEBUG /SUBSYSTEM:CONSOLE /OUT:"%BF2_BUILD_OUT%\hud_vehicle_construct_runtime.exe" /PDB:"%BF2_BUILD_OUT%\fixture.pdb" "%BF2_BUILD_OUT%\*.obj" user32.lib >"%BF2_BUILD_OUT%\link_force.log" 2>&1
if not exist "%BF2_BUILD_OUT%\hud_vehicle_construct_runtime.exe" exit /b 1
"%BF2_BUILD_OUT%\hud_vehicle_construct_runtime.exe" >"%BF2_BUILD_OUT%\runtime.log" 2>&1
set "TASK_RESULT=%errorlevel%"
type "%BF2_BUILD_OUT%\runtime.log"
exit /b %TASK_RESULT%
