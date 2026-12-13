@echo off

rem
setlocal
cd /d %~dp0
where clang-cl >nul 2>nul || (echo [!] clang-cl не найден в PATH & exit /b 1)
where nasm     >nul 2>nul || (echo [!] nasm не найден в PATH     & exit /b 1)
where lld-link >nul 2>nul || (echo [!] lld-link не найден в PATH & exit /b 1)
echo == Ассемблирование модуля solve.asm (NASM, формат win64) ==
nasm -f win64 -g solve.asm -o solve.obj || exit /b 1
echo == Компиляция main.c (clang-cl) ==
clang-cl /nologo /W4 /O2 /Z7 /utf-8 /TC /c main.c /Fomain.obj || exit /b 1
echo == Компоновка (lld-link, статическая MSVC CRT) ==
lld-link /nologo /subsystem:console /debug /ignore:4099 /out:lab_win.exe main.obj solve.obj ^
    /libpath:"%VCToolsInstallDir%lib\x64" ^
    /libpath:"%WindowsSdkDir%Lib\%WindowsSDKVersion%ucrt\x64" ^
    /libpath:"%WindowsSdkDir%Lib\%WindowsSDKVersion%um\x64" ^
    libcmt.lib libvcruntime.lib libucrt.lib kernel32.lib || exit /b 1
echo.
echo Готово: lab_win.exe
