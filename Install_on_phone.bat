ECHO OFF
SETLOCAL EnableDelayedExpansion
cls
SET "BADAPATH=C:\bada\1.0.0\temp"
SET "BADABROKER=C:\bada\1.0.0\Tools\Broker"
SET "BADAMAKEPACKAGE=C:\bada\1.0.0\Tools\MakePackage"
rem SET "PACKAGE=Easymart_Target_Release_100_LP1.zip"
SET "PACKAGE=Easymart_Target-Release.zip"

rem %BADAMAKEPACKAGE%\MakePackage.exe -td .\
%BADAMAKEPACKAGE%\MakePackage.exe -tr .\

rem extract package
IF EXIST _temp (
rmdir /S /Q _temp
)
mkdir _temp
ECHO --------------UNzip package...
%BADAPATH%\..\Tools\7za.exe x %PACKAGE% -o_temp >_log.txt
rem **GET ID**
ECHO --------------Read Application ID...
FOR /F %%i IN (_temp\Info\manifest.xml) DO (
SET G=%%i
IF "!G:~0,4!"=="<Id>" (
	GOTO :EXIT_FOR_ID
)
)
:EXIT_FOR_ID
SET G=!G:^<Id^>=!
SET G=!G:^</Id^>=!
IF EXIST "%BADAPATH%\!G!" (
rmdir /S /Q "%BADAPATH%\!G!"
)
mkdir "%BADAPATH%\!G!"
ECHO --------------Copy to simulator folder...
xcopy /S /Q _temp\* "%BADAPATH%\!G!"
rem ** read name **
FOR /F %%j IN (_temp\Info\application.xml) DO (
SET T=%%j
IF "!T:~0,7!"=="<Entry>" (
	GOTO :EXIT_FOR_NAME
)
)
:EXIT_FOR_NAME
SET T=!T:^<Entry^>=!
SET T=!T:^</Entry^>=!
ECHO APP ID: !G!
ECHO APP NAME: !T!
rem ** run **
%BADABROKER%\Broker.exe -l %BADAPATH%\!G!\bin\!T!.exe -i !G! -f %BADAPATH%\!G! -r /Osp/Applications -p 6200 --dbginfo-folder=DebugInfo
:EXIT
pause