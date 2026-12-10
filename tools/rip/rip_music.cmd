@echo off
rem Not yet tested against a real disc.
rem
rem rip_music.cmd DRIVE_LETTER GAME_FOLDER
rem
rem Reads the music of the original Heavy Gear CD for this port: audio tracks 2 to 12 of the disc in
rem drive DRIVE_LETTER become GAME_FOLDER\MUSIC\Track02.ogg ... Track12.ogg (Ogg Vorbis, 44.1 kHz
rem stereo). Files that already exist in GAME_FOLDER\MUSIC are skipped.
rem
rem Needs ffmpeg and ffprobe on the PATH, built with libcdio and libvorbis (a "full" build has both).
rem
rem   rip_music.cmd E "D:\Games\HeavyGear"
rem
rem How it reads the disc: ffmpeg's libcdio input device (-f libcdio -i DEVICE) gives the whole disc as
rem one stream and has no option to pick a track; it lists the tracks as chapters named "track NN".
rem So the chapters' start and end times are read with ffprobe first, and each track is then read
rem with -ss START -to END in front of the input.
setlocal enabledelayedexpansion
set "DRIVE=%~1"
set "GAME=%~2"
if not defined DRIVE goto :usage
if not defined GAME goto :usage
rem "E", "E:" and "E:\" are all taken
set "DRIVE=%DRIVE:~0,1%"
set "DEVICE=%DRIVE%:"
if not exist "%DEVICE%\" (
    echo ERROR: drive %DEVICE% is not there, or there is no disc in it.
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
where ffprobe >nul 2>&1
if errorlevel 1 (
    echo ERROR: ffprobe was not found on the PATH. It comes with ffmpeg, in the same bin folder.
    exit /b 1
)
ffmpeg -hide_banner -devices 2>nul | findstr /c:"libcdio" >nul
if errorlevel 1 (
    echo ERROR: this ffmpeg cannot read audio CDs: it was built without libcdio. Get an ffmpeg "full" build.
    exit /b 1
)
ffmpeg -hide_banner -encoders 2>nul | findstr /c:"libvorbis" >nul
if errorlevel 1 (
    echo ERROR: this ffmpeg has no libvorbis encoder. Get an ffmpeg "full" build.
    exit /b 1
)

if not exist "%GAME%\MUSIC\" mkdir "%GAME%\MUSIC"
if not exist "%GAME%\MUSIC\" (
    echo ERROR: could not create "%GAME%\MUSIC".
    exit /b 1
)

rem The disc's tracks: one line per chapter, "start_time,end_time,track NN" (times in seconds).
set "TOC=%TEMP%\hg_rip_music_toc_%RANDOM%.txt"
ffprobe -v error -f libcdio -i %DEVICE% -show_entries "chapter=start_time,end_time:chapter_tags=title" -of csv=p=0 > "%TOC%"
if errorlevel 1 (
    echo ERROR: ffprobe could not read the disc in %DEVICE%.
    del "%TOC%" >nul 2>&1
    exit /b 1
)

set /a DONE=0
set /a SKIPPED=0
set /a FAILED=0
set /a SEEN=0
for /f "usebackq tokens=1-3 delims=," %%a in ("%TOC%") do (
    set "TITLE=%%c"
    if /i "!TITLE:~0,6!"=="track " (
        set "NN=!TITLE:~6,2!"
        rem 1NN - 100 gives the number without its leading zero: set /a does not take 08 or 09
        set /a N=1!NN! - 100
        if !N! geq 2 if !N! leq 12 (
            set /a SEEN+=1
            set "OUT=%GAME%\MUSIC\Track!NN!.ogg"
            if exist "!OUT!" (
                echo Skipping track !NN!: "!OUT!" exists
                set /a SKIPPED+=1
            ) else (
                echo Reading track !NN!
                ffmpeg -hide_banner -loglevel error -nostdin -f libcdio -ss %%a -to %%b -i %DEVICE% -vn -c:a libvorbis -q:a 6 -ar 44100 -ac 2 "!OUT!"
                if errorlevel 1 (
                    echo FAILED: track !NN!
                    if exist "!OUT!" del "!OUT!"
                    set /a FAILED+=1
                ) else (
                    set /a DONE+=1
                )
            )
        )
    )
)
del "%TOC%" >nul 2>&1

echo.
echo Read %DONE%, skipped %SKIPPED%, failed %FAILED%.
if %SEEN% lss 11 (
    echo ERROR: only %SEEN% of the tracks 2 to 12 were found on the disc in %DEVICE%. Is it the Heavy Gear CD?
    exit /b 1
)
if %FAILED% gtr 0 exit /b 1
exit /b 0

:usage
echo Usage: rip_music.cmd DRIVE_LETTER GAME_FOLDER
echo   DRIVE_LETTER  the CD drive with the original Heavy Gear disc, for example E
echo   GAME_FOLDER   your game folder; the music goes to GAME_FOLDER\MUSIC\Track02.ogg ... Track12.ogg
exit /b 1
