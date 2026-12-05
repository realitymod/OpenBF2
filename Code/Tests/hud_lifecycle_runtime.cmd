@echo off
setlocal
rem [TEMP] Actual lifecycle/update bodies; all unused /FORCE frontiers stay uncalled.
call "%~dp0..\Build\vsdevcmd.cmd" x86
set "TASK_ROOT=%~dp0..\BF2"
if not defined BF2_BUILD_OUT set "BF2_BUILD_OUT=%~dp0..\Build\hud_final_primary_20260906\runtime"
if not exist "%BF2_BUILD_OUT%" mkdir "%BF2_BUILD_OUT%"
set "TASK_FLAGS=/nologo /EHsc /std:c++14 /permissive /MD /Z7 /Gy /DDEDICATED=0 /DBF2_PLUGIN_ABI_NATIVE=1 /D_ITERATOR_DEBUG_LEVEL=0 /DPy_NO_ENABLE_SHARED /I"%TASK_ROOT%\External\python-embedded\py-src-2.7.18\Include" /I"%TASK_ROOT%\External\python-embedded\py-src-2.7.18\PC" /O2 %HUD_LIFECYCLE_EXTRA_FLAGS%"
set "TASK_OBJECTS="
for %%F in (Menu\BF2HudManager Menu\BF2HudManagerLifecycle Menu\BF2HudManagerUpdate Menu\BF2HudManagerOrders Menu\BF2HudManagerChatInput Menu\HudKitSelection Menu\HudBlinker Menu\HudInformationAdapter Menu\HudQuestionManager Menu\Ref2System Menu\Bf2HudBuilder Menu\HudSquad Menu\HudCommander Menu\HudMessages Menu\HudChat Menu\HudRadio Menu\HudScoreboard Menu\HudVoteMap Menu\HudAmmo Menu\HudVehicleInformation Menu\HudLoadingScreen Core\EventManager Core\StringUtil Core\System Core\Debug External\BFMeme\System External\BFMeme\OStream External\BFMeme\Data External\BFMeme\Object External\BFMeme\TypeDescriptor Scene\Object\PlayerManager Game\Objects\IPlayer Game\Objects\Fx\PersistentExplosionEffectManager Game\GameServer\ServerInfo Game\GameLogic\ScoreSystem\TeamScore Sound\NullSound Math\Vec3 Math\Mat4) do (
  for %%D in ("%BF2_BUILD_OUT%\%%F.obj") do if not exist "%%~dpD" mkdir "%%~dpD"
  cl %TASK_FLAGS% /FI"%TASK_ROOT%\Core\BuildConfig.h" /c "%TASK_ROOT%\%%F.cpp" /Fo"%BF2_BUILD_OUT%\%%F.obj" >>"%BF2_BUILD_OUT%\compile.log" 2>&1
  if errorlevel 1 exit /b 1
  call set "TASK_OBJECTS=%%TASK_OBJECTS%% "%BF2_BUILD_OUT%\%%F.obj""
)
cl %TASK_FLAGS% /FI"%TASK_ROOT%\Core\BuildConfig.h" /c "%~dp0hud_lifecycle_runtime.cpp" /Fo"%BF2_BUILD_OUT%\fixture.obj" >>"%BF2_BUILD_OUT%\compile.log" 2>&1
if errorlevel 1 exit /b 1
link /nologo /FORCE:UNRESOLVED /OPT:REF /INCREMENTAL:NO /DEBUG /SUBSYSTEM:CONSOLE /OUT:"%BF2_BUILD_OUT%\hud_lifecycle_runtime.exe" /PDB:"%BF2_BUILD_OUT%\hud_lifecycle_runtime.pdb" %TASK_OBJECTS% "%BF2_BUILD_OUT%\fixture.obj" user32.lib >"%BF2_BUILD_OUT%\link_force.log" 2>&1
if errorlevel 1 exit /b 1
"%BF2_BUILD_OUT%\hud_lifecycle_runtime.exe" >"%BF2_BUILD_OUT%\runtime.log" 2>&1
set "TASK_RESULT=%errorlevel%"
type "%BF2_BUILD_OUT%\runtime.log"
exit /b %TASK_RESULT%
