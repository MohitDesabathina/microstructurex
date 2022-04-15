@echo off
setlocal
cd /d "%~dp0"
set "TEMP=%CD%\.runtime"
set "TMP=%TEMP%"
for /f "usebackq tokens=*" %%v in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%v"
if not defined VSROOT exit /b 2
call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" || exit /b 1
set "PATH=%CD%\.venv\Scripts;%PATH%"
if not exist .runtime\native mkdir .runtime\native
cl /nologo /std:c++20 /utf-8 /EHsc /O2 /MD /I.tools\python\include /I.venv\Lib\site-packages\pybind11\include /Fo.runtime\native\module.obj /LD module.cpp /link /LIBPATH:.tools\python\libs /IMPLIB:.runtime\native\module.lib /OUT:.runtime\native\_flow.pyd || exit /b 1
cl /nologo /std:c++20 /utf-8 /EHsc /O2 /MD /Fo.runtime\native\check.obj /Fe.runtime\native\check_flow.exe check.cpp || exit /b 1
copy /y tests\CTestTestfile.cmake .runtime\native\CTestTestfile.cmake >nul || exit /b 1
ctest --test-dir .runtime/native --output-on-failure || exit /b 1
