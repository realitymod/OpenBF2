@echo off
setlocal
rem ===========================================================================
rem Builds the bundled CPython 2.7.18 for the batch build and test scripts.
rem
rem   usage: build_python.cmd [x86|x64]      (default x86)
rem
rem Runs Code\BF2\External\python-embedded\CMakeLists.txt on its own - the same
rem build the CMake executables use - and lays the result out the way an
rem executable expects it:
rem
rem   x86  External\python-embedded\OBJ\python\release\
rem   x64  External\python-embedded\OBJ\python\x64\release\
rem          dice_py.dll  dice_py.lib  dice_py.pdb
rem          bin\win32\ (bin\win64\)  pylib-2.7.18.zip  lib-dynload\*.pyd
rem
rem BF2_PYTHON_OUT overrides the output directory. A script that runs Python
rem must copy dice_py.dll AND the bin directory beside its executable.
rem
rem Keep this file plain ASCII; cmd.exe misparses non-ASCII .cmd files.
rem ===========================================================================
set "PYARCH=%~1"
if not defined PYARCH set "PYARCH=x86"
set "PYARCHDIR="
if /i "%PYARCH%"=="x86" set "PYARCHDIR=win32"
if /i "%PYARCH%"=="x64" set "PYARCHDIR=win64"
if not defined PYARCHDIR (
    echo Usage: build_python.cmd [x86^|x64]
    exit /b 2
)

call "%~dp0..\vsdevcmd.cmd" %PYARCH%
if errorlevel 1 (
    echo Visual Studio %PYARCH% environment failed
    exit /b 1
)

for %%I in ("%~dp0..\..\BF2\External\python-embedded") do set "EMBED=%%~fI"
set "OUT=%EMBED%\OBJ\python\release"
if /i "%PYARCH%"=="x64" set "OUT=%EMBED%\OBJ\python\x64\release"
if defined BF2_PYTHON_OUT set "OUT=%BF2_PYTHON_OUT%"
set "BUILD=%OUT%\cmake"
set "RUNTIME=%OUT%\bin\%PYARCHDIR%"

cmake -S "%EMBED%" -B "%BUILD%" -G Ninja -DCMAKE_BUILD_TYPE=Release -DDICE_PY_OUT="%BUILD%\dice_py"
if errorlevel 1 exit /b 1
cmake --build "%BUILD%" --target dice_py_runtime
if errorlevel 1 exit /b 1

if not exist "%RUNTIME%\lib-dynload" mkdir "%RUNTIME%\lib-dynload"
copy /y "%BUILD%\dice_py\dice_py.dll" "%OUT%" >nul || exit /b 1
copy /y "%BUILD%\dice_py\dice_py.lib" "%OUT%" >nul || exit /b 1
if exist "%BUILD%\dice_py\dice_py.pdb" copy /y "%BUILD%\dice_py\dice_py.pdb" "%OUT%" >nul
copy /y "%BUILD%\dice_py\pylib-2.7.18.zip" "%RUNTIME%" >nul || exit /b 1
copy /y "%BUILD%\dice_py\lib-dynload\*.pyd" "%RUNTIME%\lib-dynload" >nul || exit /b 1
echo dice_py %PYARCH%: %OUT%
exit /b 0
