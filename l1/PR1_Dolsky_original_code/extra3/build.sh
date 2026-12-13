set -euo pipefail

cd "$(dirname "$0")"
TOOLS="$PWD/tools"
MSVC="$TOOLS/msvc"
SDK="$TOOLS/winsdk"
CC="clang-cl"
ASM="nasm"
LINK="$TOOLS/bin/lld-link"
command -v "$CC" >/dev/null || {
    echo "не найден $CC" >&2
    exit 1
}
command -v "$ASM" >/dev/null || {
    echo "не найден $ASM" >&2
    exit 1
}
[ -x "$LINK" ] || {
    echo "не найден $LINK" >&2
    exit 1
}
echo "== Ассемблирование модуля solve.asm (NASM, формат win64) =="
"$ASM" -f win64 -g solve.asm -o solve.obj
echo "== Компиляция main.c (clang-cl, режим C, без оптимизации) =="
"$CC" /nologo /W4 /Od /Z7 /utf-8 /TC /c \
    "/external:I$MSVC/include" \
    "/external:I$SDK/include/ucrt" "/external:I$SDK/include/shared" "/external:I$SDK/include/um" \
    /external:W0 \
    "/I$MSVC/include" \
    "/I$SDK/include/ucrt" "/I$SDK/include/shared" "/I$SDK/include/um" \
    main.c /Fomain.obj
echo "== Компоновка (lld-link, статическая MSVC CRT) =="
"$LINK" /nologo /subsystem:console /debug /ignore:4099 /out:lab_win.exe main.obj solve.obj \
    "/libpath:$MSVC/lib/x64" \
    "/libpath:$SDK/lib/x64/ucrt" "/libpath:$SDK/lib/x64/um" \
    libcmt.lib libvcruntime.lib libucrt.lib kernel32.lib
echo
echo "Готово: lab_win.exe"
if command -v wine >/dev/null; then
    echo "Запуск под wine (ввод — с клавиатуры):"
    wine lab_win.exe
fi
