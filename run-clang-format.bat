@echo off
setlocal EnableDelayedExpansion

echo Running clang-format on tracked files...

for /f "delims=" %%f in ('git ls-files *.cpp *.hpp *.h *.cc *.cxx *.c') do (
    set "file=%%f"
    set "skip="

    echo !file! | findstr /i "/third_party/" >nul && set "skip=1"
    echo !file! | findstr /i "/build/" >nul && set "skip=1"
    echo !file! | findstr /i "/install/" >nul && set "skip=1"

    for %%n in ("!file!") do (
        if /i "%%~nxn"=="json.hpp" set "skip=1"
        if /i "%%~nxn"=="cxxopts.hpp" set "skip=1"
    )

    if not defined skip (
        echo Formatting: !file!
        clang-format -i -style=file "!file!"
    ) else (
        echo Skipping: !file!
    )
)

echo Done.
pause@echo off
setlocal EnableDelayedExpansion

echo Running clang-format on tracked files...

for /f "delims=" %%f in ('git ls-files *.cpp *.hpp *.h *.cc *.cxx *.c') do (
    set "file=%%f"
    set "skip="

    echo !file! | findstr /i "/third_party/" >nul && set "skip=1"
    echo !file! | findstr /i "/build/" >nul && set "skip=1"
    echo !file! | findstr /i "/install/" >nul && set "skip=1"

    for %%n in ("!file!") do (
        if /i "%%~nxn"=="json.hpp" set "skip=1"
        if /i "%%~nxn"=="cxxopts.hpp" set "skip=1"
    )

    if not defined skip (
        echo Formatting: !file!
        clang-format -i -style=file "!file!"
    ) else (
        echo Skipping: !file!
    )
)

echo Done.
pause