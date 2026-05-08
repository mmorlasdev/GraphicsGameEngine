cls
@echo off
IF EXIST ..\.vscode\settings.json del /F ..\.vscode\settings.json
IF EXIST ..\.vscode rmdir /s /q ..\.vscode

IF EXIST ..\build\Static_Lib rmdir /s /q ..\build\Static_Lib
IF EXIST ..\build\Test_Static_lib rmdir /s /q ..\build\Test_Static_lib
IF EXIST ..\build\Main.sln del /F ..\build\Main.sln
IF EXIST ..\build\UpgradeLog.htm del /F ..\build\UpgradeLog.htm
IF EXIST ..\build rmdir /s /q ..\build


IF EXIST ..\bin\Debug rmdir /s /q ..\bin\Debug
IF EXIST ..\bin\Release rmdir /s /q ..\bin\Release
IF EXIST ..\bin rmdir /s /q ..\bin