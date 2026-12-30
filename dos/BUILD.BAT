@echo off
rem Native DOS build script for video-poker (SFAVP.DLL)
rem No Python required. Override tool paths via environment variables:
rem   set BC_DIR=C:\BC45
rem   set WG_INC=C:\WGSDEV\INC
rem   set WG_LIB=C:\WGSDEV\LIB
rem   set PHAR_DIR=C:\PHARLAP

if "%BC_DIR%"=="" set BC_DIR=C:\BC45
if "%WG_INC%"=="" set WG_INC=C:\WGSDEV\INC
if "%WG_LIB%"=="" set WG_LIB=C:\WGSDEV\LIB
if "%PHAR_DIR%"=="" set PHAR_DIR=C:\PHARLAP

if not exist obj mkdir obj
if not exist out mkdir out

echo Building DOS target SFAVP.DLL using %BC_DIR%\BIN\BCC.EXE ...
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\SFAVP.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\VPPLAY.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\VPCS.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\DATETIME.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\ISACTIVE.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\ROTATE.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\BLANKS.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\ERRMSG.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\SHA.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\ISONLINE.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\PRODUCT.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\NEXTCHAR.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\NEXTWORD.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\RANDOM.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\REGCHECK.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\SETOTHER.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\SPR2.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\FINDUSER.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\UPTEXT.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\REGLABEL.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\MSGUTIL.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\VSPR2.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\KEYS.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\AGENT.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\REPLCODE.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\JOINLINE.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\CLIENTXT.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -c -ml -2 -w- -K -k- -N- -d -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\TRIMLINE.C
if errorlevel 1 goto fail

echo Generating TLINK response file obj\link.rsp ...
echo /Tw /c /C /m /n + > obj\link.rsp
echo obj\SFAVP.obj + >> obj\link.rsp
echo obj\VPPLAY.obj + >> obj\link.rsp
echo obj\VPCS.obj + >> obj\link.rsp
echo obj\DATETIME.obj + >> obj\link.rsp
echo obj\ISACTIVE.obj + >> obj\link.rsp
echo obj\ROTATE.obj + >> obj\link.rsp
echo obj\BLANKS.obj + >> obj\link.rsp
echo obj\ERRMSG.obj + >> obj\link.rsp
echo obj\SHA.obj + >> obj\link.rsp
echo obj\ISONLINE.obj + >> obj\link.rsp
echo obj\PRODUCT.obj + >> obj\link.rsp
echo obj\NEXTCHAR.obj + >> obj\link.rsp
echo obj\NEXTWORD.obj + >> obj\link.rsp
echo obj\RANDOM.obj + >> obj\link.rsp
echo obj\REGCHECK.obj + >> obj\link.rsp
echo obj\SETOTHER.obj + >> obj\link.rsp
echo obj\SPR2.obj + >> obj\link.rsp
echo obj\FINDUSER.obj + >> obj\link.rsp
echo obj\UPTEXT.obj + >> obj\link.rsp
echo obj\REGLABEL.obj + >> obj\link.rsp
echo obj\MSGUTIL.obj + >> obj\link.rsp
echo obj\VSPR2.obj + >> obj\link.rsp
echo obj\KEYS.obj + >> obj\link.rsp
echo obj\AGENT.obj + >> obj\link.rsp
echo obj\REPLCODE.obj + >> obj\link.rsp
echo obj\JOINLINE.obj + >> obj\link.rsp
echo obj\CLIENTXT.obj + >> obj\link.rsp
echo obj\TRIMLINE.obj + >> obj\link.rsp
echo , out\SFAVP.DLL, out\SFAVP.map, %WG_LIB%\wgserver.lib %WG_LIB%\galgsbl.lib %BC_DIR%\LIB\cl.lib, ..\src\SFAVP.DEF >> obj\link.rsp
%BC_DIR%\BIN\TLINK.EXE @obj\link.rsp
if errorlevel 1 goto fail
echo SUCCESS: Built out\SFAVP.DLL
goto end

:fail
echo ERROR: DOS build of SFAVP.DLL failed.
exit /b 1

:end
