@echo off
rem rip_videos.cmd SOURCE_FOLDER GAME_FOLDER
rem
rem Converts the game's movies for this port: every *.AVI in SOURCE_FOLDER (the VIDEO folder of the
rem original CD: 19 files, Indeo 5 video) becomes GAME_FOLDER\VIDEO\NAME.webm (AV1 video, Opus sound).
rem Files that already exist in GAME_FOLDER\VIDEO are skipped.
rem
rem Needs ffmpeg on the PATH, built with libsvtav1 and libopus (a "full" build has both).
rem
rem   rip_videos.cmd E:\VIDEO "D:\Games\HeavyGear"
setlocal enabledelayedexpansion
set "SRC=%~1"
set "GAME=%~2"
if not defined SRC goto :usage
if not defined GAME goto :usage
if not exist "%SRC%\" (
    echo ERROR: the source folder "%SRC%" does not exist.
    exit /b 1
)
if not exist "%GAME%\" (
    echo ERROR: the game folder "%GAME%" does not exist.
    exit /b 1
)

where ffmpeg >nul 2>&1
if errorlevel 1 (
    echo ERROR: ffmpeg was not found on the PATH. Get an ffmpeg "full" build and add its bin folder to the PATH.
    exit /b 1
)
ffmpeg -hide_banner -encoders 2>nul | findstr /c:"libsvtav1" >nul
if errorlevel 1 (
    echo ERROR: this ffmpeg has no libsvtav1 encoder. Get an ffmpeg "full" build.
    exit /b 1
)
ffmpeg -hide_banner -encoders 2>nul | findstr /c:"libopus" >nul
if errorlevel 1 (
    echo ERROR: this ffmpeg has no libopus encoder. Get an ffmpeg "full" build.
    exit /b 1
)

if not exist "%SRC%\*.AVI" (
    echo ERROR: no .AVI files in "%SRC%".
    exit /b 1
)
if not exist "%GAME%\VIDEO\" mkdir "%GAME%\VIDEO"
if not exist "%GAME%\VIDEO\" (
    echo ERROR: could not create "%GAME%\VIDEO".
    exit /b 1
)

set /a DONE=0
set /a SKIPPED=0
set /a FAILED=0
for %%F in ("%SRC%\*.AVI") do (
    set "OUT=%GAME%\VIDEO\%%~nF.webm"
    if exist "!OUT!" (
        echo Skipping %%~nxF: "!OUT!" exists
        set /a SKIPPED+=1
    ) else (
        echo Converting %%~nxF
        ffmpeg -hide_banner -loglevel error -nostdin -i "%%~fF" -c:v libsvtav1 -crf 30 -c:a libopus -b:a 96k "!OUT!"
        if errorlevel 1 (
            echo FAILED: %%~nxF
            if exist "!OUT!" del "!OUT!"
            set /a FAILED+=1
        ) else (
            set /a DONE+=1
        )
    )
)

echo.
echo Converted %DONE%, skipped %SKIPPED%, failed %FAILED%.
if %FAILED% gtr 0 exit /b 1
exit /b 0

:usage
echo Usage: rip_videos.cmd SOURCE_FOLDER GAME_FOLDER
echo   SOURCE_FOLDER  the VIDEO folder of the original CD, with the .AVI files
echo   GAME_FOLDER    your game folder; the movies go to GAME_FOLDER\VIDEO\NAME.webm
exit /b 1
