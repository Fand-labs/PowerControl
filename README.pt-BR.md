# PowerControl

Utilitário portátil para Windows que alterna entre modos de economia e alto desempenho de CPU.

## Funcionalidades
- MODO MINIMO: menor consumo de energia.
- MODO MAXIMO: alto desempenho, Precision Boost preservado.
- Restaura o plano de energia original ao sair.
- Aplicação Win32 nativa, executável único, elevação UAC.
- Instância única (mutex).
- Ícone na bandeja com menu de contexto.

## Compilação
```bat
rc app.rc
cl /O2 /FePowerControl.exe src\main.c user32.lib gdi32.lib shell32.lib app.res /link /SUBSYSTEM:WINDOWS /MACHINE:X86
```

## Licença
MIT © Fand-labs
