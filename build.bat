@echo off
echo ===================================================
echo  Compiling HvU - Human vs Undead (Pure C++ / OpenGL)
echo ===================================================
windres resource.rc -O coff -o resource.o
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Resource compilation failed!
    goto :done
)
g++ -O2 -s -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -fno-threadsafe-statics -fno-asynchronous-unwind-tables -fno-unwind-tables -fno-stack-protector -fno-math-errno -fmerge-all-constants -fomit-frame-pointer -fno-ident -fvisibility=hidden -fvisibility-inlines-hidden -mwindows -std=c++17 main.cpp resource.o -o HvU.exe -Wl,--gc-sections,-O2,--as-needed,--strip-all -lopengl32 -lglu32 -lgdi32 -luser32 -lkernel32 -lwinmm -lws2_32 -lgdiplus
set BUILD_EC=%ERRORLEVEL%
del /Q resource.o >nul 2>&1
if %BUILD_EC% EQU 0 (
    echo [SUCCESS] HvU.exe built successfully!
) else (
    echo [ERROR] Build failed! Check compiler errors above.
)
:done
if "%1" neq "nopause" (
    pause
)
exit /b %BUILD_EC%
