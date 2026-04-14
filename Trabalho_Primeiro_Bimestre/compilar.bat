@echo off
echo === Compilando Interpretador JavaScript ===
echo.

rem Compila todos os arquivos fonte
gcc -std=c99 -Wall -Wextra ^
    main.c ^
    src/lista_gen.c ^
    src/pilha.c ^
    src/tokens.c ^
    src/parser.c ^
    src/avaliador.c ^
    src/runtime.c ^
    src/ui.c ^
    -o interprete.exe ^
    -lm

if %ERRORLEVEL% EQU 0 (
    echo.
    echo === Compilacao bem-sucedida! ===
    echo Execute: interprete.exe tests/prog1.js
    echo.
    pause
) else (
    echo.
    echo === Erro na compilacao ===
    echo Verifique os erros acima
    pause
)
