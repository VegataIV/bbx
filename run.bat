@echo off
if exist "%~dp0HvU.exe" (
    start "" "%~dp0HvU.exe"
) else if exist "%~dp0HumanVsUndead.exe" (
    start "" "%~dp0HumanVsUndead.exe"
) else (
    start "" "%~dp0MedievalTowerDefense.exe"
)
