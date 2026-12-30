@echo off
rem Native Windows NT (Win32) build script for video-poker (SFAVP.DLL)
rem No Python required. Override tool paths via environment variables:
rem   set BC5_DIR=C:\BC5
rem   set WG_INC=C:\WGSDEV\INC
rem   set WG_LIB=C:\WGSDEV\LIB

if "%BC5_DIR%"=="" set BC5_DIR=C:\BC5
if "%WG_INC%"=="" set WG_INC=vendor\inc
if "%WG_LIB%"=="" set WG_LIB=vendor\lib

if not exist obj mkdir obj
if not exist out mkdir out

echo Building NT target SFAVP.DLL using %BC5_DIR%\BIN\BCC32.EXE ...
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\SFAVP.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\VPPLAY.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\VPCS.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\DATETIME.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\ISACTIVE.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\ROTATE.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\BLANKS.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\ERRMSG.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\SHA.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\ISONLINE.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\PRODUCT.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\NEXTCHAR.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\NEXTWORD.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\RANDOM.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\REGCHECK.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\SETOTHER.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\SPR2.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\FINDUSER.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\UPTEXT.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\REGLABEL.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\MSGUTIL.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\VSPR2.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\KEYS.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\AGENT.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\REPLCODE.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\JOINLINE.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\CLIENTXT.C
if errorlevel 1 goto fail
%BC5_DIR%\BIN\BCC32.EXE -w- -c -3 -Od -k- -K -a8 -D_RTLDLL -DGCWINNT -I..\src -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj ..\src\TRIMLINE.C
if errorlevel 1 goto fail

echo Generating TLINK32 response file obj\link32.rsp ...
echo -V3.10 -Tpd -ap -m %BC5_DIR%\LIB\c0d32.obj + > obj\link32.rsp
echo obj\SFAVP.obj + >> obj\link32.rsp
echo obj\VPPLAY.obj + >> obj\link32.rsp
echo obj\VPCS.obj + >> obj\link32.rsp
echo obj\DATETIME.obj + >> obj\link32.rsp
echo obj\ISACTIVE.obj + >> obj\link32.rsp
echo obj\ROTATE.obj + >> obj\link32.rsp
echo obj\BLANKS.obj + >> obj\link32.rsp
echo obj\ERRMSG.obj + >> obj\link32.rsp
echo obj\SHA.obj + >> obj\link32.rsp
echo obj\ISONLINE.obj + >> obj\link32.rsp
echo obj\PRODUCT.obj + >> obj\link32.rsp
echo obj\NEXTCHAR.obj + >> obj\link32.rsp
echo obj\NEXTWORD.obj + >> obj\link32.rsp
echo obj\RANDOM.obj + >> obj\link32.rsp
echo obj\REGCHECK.obj + >> obj\link32.rsp
echo obj\SETOTHER.obj + >> obj\link32.rsp
echo obj\SPR2.obj + >> obj\link32.rsp
echo obj\FINDUSER.obj + >> obj\link32.rsp
echo obj\UPTEXT.obj + >> obj\link32.rsp
echo obj\REGLABEL.obj + >> obj\link32.rsp
echo obj\MSGUTIL.obj + >> obj\link32.rsp
echo obj\VSPR2.obj + >> obj\link32.rsp
echo obj\KEYS.obj + >> obj\link32.rsp
echo obj\AGENT.obj + >> obj\link32.rsp
echo obj\REPLCODE.obj + >> obj\link32.rsp
echo obj\JOINLINE.obj + >> obj\link32.rsp
echo obj\CLIENTXT.obj + >> obj\link32.rsp
echo obj\TRIMLINE.obj + >> obj\link32.rsp
echo , out\SFAVP.DLL, out\SFAVP.map, %WG_LIB%\wgserver.lib %WG_LIB%\galgsbl.lib %BC5_DIR%\LIB\import32.lib %BC5_DIR%\LIB\cw32mti.lib, ..\src\SFAVP.DEF >> obj\link32.rsp
%BC5_DIR%\BIN\TLINK32.EXE @obj\link32.rsp
if errorlevel 1 goto fail
echo SUCCESS: Built out\SFAVP.DLL
goto end

:fail
echo ERROR: NT build of SFAVP.DLL failed.
exit /b 1

:end
