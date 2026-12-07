@echo off
rem Leonida Tools - make the ready-to-install release zips: dist\LeonidaTools-<version>-victory-darner.zip and dist\LeonidaTools-<version>-larp.zip
rem
rem   Double-click this file.
rem
rem It builds LeonidaTools.asi (build.bat), then makes two zips of the same build, same version:
rem   dist\LeonidaTools-<version>-victory-darner.zip  VIctory, foxhound, darner: mods\ (ViceHook.dll, LeonidaTools.asi, LeonidaTools\)
rem   dist\LeonidaTools-<version>-larp.zip            larp (CNF), laid out like larp's own folder: bin\xinput1_4.dll
rem                                               (ViceHook's loader for larp) and the same mods\
rem each with its install guide, the changelog and the licences; their SHA-256 is printed (GitHub also lists it
rem beside each release file). ViceHook is not built here:
rem put the files you ship at build\ViceHook.dll and build\xinput1_4.dll, or set VICEHOOK_DLL and
rem VICEHOOK_LOADER to their paths.
setlocal EnableExtensions
cd /d "%~dp0"
echo %CMDCMDLINE% | findstr /I /C:"/c " >nul && set "PAUSE_AT_END=1"

rem ---- Version, from src\version.h -------------------------------------------------------------
set "VER="
for /f "tokens=3" %%V in ('findstr /c:"LEONIDA_VERSION_STRING" src\version.h') do set "VER=%%~V"
if not defined VER (echo Could not read the version from src\version.h & goto fail)
echo Leonida Tools %VER%

rem ---- 1. Build ---------------------------------------------------------------------------------
cmd /d /c "build.bat < nul"
if errorlevel 1 goto fail
if not exist build\LeonidaTools.asi (echo build\LeonidaTools.asi is missing & goto fail)

rem ---- 2. ViceHook.dll ----------------------------------------------------------------------------
if "%VICEHOOK_DLL%"=="" set "VICEHOOK_DLL=%~dp0build\ViceHook.dll"
if not exist "%VICEHOOK_DLL%" (
  echo ViceHook.dll not found at %VICEHOOK_DLL%
  echo Put the ViceHook.dll to ship at build\ViceHook.dll, or set VICEHOOK_DLL.
  goto fail
)
if "%VICEHOOK_LOADER%"=="" set "VICEHOOK_LOADER=%~dp0build\xinput1_4.dll"
if not exist "%VICEHOOK_LOADER%" (
  echo ViceHook's larp loader not found at %VICEHOOK_LOADER%
  echo Build ViceHook's ViceHookLoader target and put xinput1_4.dll at build\xinput1_4.dll, or set VICEHOOK_LOADER.
  goto fail
)

rem ---- 3. Lay out the packages ----------------------------------------------------------------
set "NAME=LeonidaTools-%VER%-victory-darner"
set "LNAME=LeonidaTools-%VER%-larp"
set "STAGE=%~dp0dist\%NAME%"
set "LSTAGE=%~dp0dist\%LNAME%"
for %%D in ("%STAGE%" "%LSTAGE%") do if exist "%%~D" rmdir /s /q "%%~D"
for %%Z in ("dist\%NAME%.zip" "dist\%LNAME%.zip") do if exist "%%~Z" del /q "%%~Z"
mkdir "%STAGE%\mods\LeonidaTools" "%STAGE%\licenses" || goto fail
copy /y build\LeonidaTools.asi "%STAGE%\mods\" >nul || goto fail
copy /y "%VICEHOOK_DLL%" "%STAGE%\mods\ViceHook.dll" >nul || goto fail
xcopy /e /i /q /y data "%STAGE%\mods\LeonidaTools" >nul || goto fail
copy /y CHANGELOG.md "%STAGE%\CHANGELOG.md" >nul || goto fail
copy /y LICENSE "%STAGE%\licenses\LeonidaTools-LICENSE.txt" >nul || goto fail
copy /y sdk\vicehook\LICENSE "%STAGE%\licenses\ViceHook-LICENSE.txt" >nul || goto fail
copy /y sdk\vicehook\NOTICE.md "%STAGE%\licenses\ViceHook-NOTICE.md" >nul || goto fail
copy /y release\THIRD-PARTY.txt "%STAGE%\licenses\THIRD-PARTY.txt" >nul || goto fail
rem The larp package: the same mods, changelog and licences, plus bin\xinput1_4.dll.
xcopy /e /i /q /y "%STAGE%" "%LSTAGE%" >nul || goto fail
mkdir "%LSTAGE%\bin" || goto fail
copy /y "%VICEHOOK_LOADER%" "%LSTAGE%\bin\xinput1_4.dll" >nul || goto fail
copy /y release\INSTALL.txt "%STAGE%\INSTALL.txt" >nul || goto fail
copy /y release\INSTALL-larp.txt "%LSTAGE%\INSTALL.txt" >nul || goto fail
rem ---- 4. Zip -----------------------------------------------------------------------------------
rem Windows 10 and 11 ship tar.exe, which writes a standard zip.
tar -a -c -f "%~dp0dist\%NAME%.zip" -C "%STAGE%" INSTALL.txt CHANGELOG.md mods licenses || goto fail
tar -a -c -f "%~dp0dist\%LNAME%.zip" -C "%LSTAGE%" INSTALL.txt CHANGELOG.md bin mods licenses || goto fail

echo.
echo Made dist\%NAME%.zip and dist\%LNAME%.zip
goto done

:fail
echo.
echo Release stopped.
set "FAILED=1"

:done
if defined PAUSE_AT_END (
  echo.
  pause
)
if defined FAILED exit /b 1
exit /b 0
