@echo off
cls

gcc -std=c89 -O3 -Wall -Wextra -pedantic -Werror ^
    -Wstrict-prototypes -Wmissing-prototypes ^
    -Wold-style-definition -Wstrict-aliasing ^
    -D_FORTIFY_SOURCE=2 ^
    -Iinclude ^
    -I"test-includes/" ^
    -Llib ^
    -L"test-libs/" ^
    DOOM/test_doom.c ^
    -o TWOM_DoomTest.exe ^
    -lTWOM -lTimWorksAPI -lopengl32 -lkernel32 -luser32 -lgdi32 -static ^
    -static-libgcc ^
    -Wl,-Bstatic -lwinpthread ^
    -Wl,-Bdynamic

if errorlevel 1 (
    echo.
    echo Build failed!
    exit /b 1
)

echo.
echo Build successful!
echo.

"TWOM_DoomTest.exe"