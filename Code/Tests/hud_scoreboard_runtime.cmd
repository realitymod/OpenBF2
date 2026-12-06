@echo off
setlocal
rem [TEMP] Actual Scoreboard/list selector, explicit client image and uncalled /FORCE boundaries.
call "%~dp0..\Build\vsdevcmd.cmd" x86
set "TASK_ROOT=%~dp0..\BF2"
if not defined BF2_BUILD_OUT set "BF2_BUILD_OUT=%~dp0..\Build\hud_list_finish_20260906\runtime"
if not exist "%BF2_BUILD_OUT%" mkdir "%BF2_BUILD_OUT%"
type nul >"%BF2_BUILD_OUT%\compile.log"
set "TASK_FLAGS=/nologo /O2 /EHsc /std:c++14 /permissive /MD /Z7 /Gy /DDEDICATED=0 /DBF2_PLUGIN_ABI_NATIVE=1 /D_ITERATOR_DEBUG_LEVEL=0 /DPy_NO_ENABLE_SHARED /I"%TASK_ROOT%\External\python-embedded\py-src-2.7.18\Include" /I"%TASK_ROOT%\External\python-embedded\py-src-2.7.18\PC" %BF2_RUNTIME_OPT%"
set "TASK_OBJECTS="
for %%F in (Menu\HudScoreboard Menu\BF2HudManagerLists Menu\HudSquad Menu\HudCommander Menu\HudChat Menu\HudVoteMap Menu\BF2HudManager Menu\BfListBoxData External\BFMeme\Data External\BFMeme\Object External\BFMeme\TypeDescriptor External\BFMeme\System Game\HudInformationLayer Menu\HudBlinker Core\EventManager Core\StringUtil Core\Debug Scene\Object\PlayerManager Game\Objects\IPlayer Game\Objects\Fx\PersistentExplosionEffectManager) do (
  for %%D in ("%BF2_BUILD_OUT%\%%F.obj") do if not exist "%%~dpD" mkdir "%%~dpD"
  cl %TASK_FLAGS% /FI"%TASK_ROOT%\Core\BuildConfig.h" /c "%TASK_ROOT%\%%F.cpp" /Fo"%BF2_BUILD_OUT%\%%F.obj" >>"%BF2_BUILD_OUT%\compile.log" 2>&1
  if errorlevel 1 exit /b 1
  call set "TASK_OBJECTS=%%TASK_OBJECTS%% "%BF2_BUILD_OUT%\%%F.obj""
)
cl %TASK_FLAGS% /d1reportSingleClassLayoutHudScoreboard /FI"%TASK_ROOT%\Core\BuildConfig.h" /c "%~dp0hud_scoreboard_runtime.cpp" /Fo"%BF2_BUILD_OUT%\fixture.obj" >>"%BF2_BUILD_OUT%\compile.log" 2>&1
if errorlevel 1 exit /b 1
link /nologo /FORCE:UNRESOLVED /OPT:REF /INCREMENTAL:NO /DEBUG /SUBSYSTEM:CONSOLE /OUT:"%BF2_BUILD_OUT%\hud_scoreboard_runtime.exe" /PDB:"%BF2_BUILD_OUT%\fixture.pdb" %TASK_OBJECTS% "%BF2_BUILD_OUT%\fixture.obj" user32.lib >"%BF2_BUILD_OUT%\link_force.log" 2>&1
if not exist "%BF2_BUILD_OUT%\hud_scoreboard_runtime.exe" exit /b 1
"%BF2_BUILD_OUT%\hud_scoreboard_runtime.exe" >"%BF2_BUILD_OUT%\runtime.log" 2>&1
set "TASK_RESULT=%errorlevel%"
type "%BF2_BUILD_OUT%\runtime.log"
exit /b %TASK_RESULT%
