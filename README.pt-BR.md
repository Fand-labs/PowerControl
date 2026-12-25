# PowerControl

[![Release](https://img.shields.io/github/v/release/Fand-labs/PowerControl?color=e5484d)](https://github.com/Fand-labs/PowerControl/releases)
[![License](https://img.shields.io/badge/license-MIT-e5484d)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%2010%2F11%20x86-242426)](#requisitos)
[![C](https://img.shields.io/badge/C-Win32-242426)](#compilar-do-código-fonte)

[English](README.md) · **Português (Brasil)**

<p align="center">
  <img src="assets/social-preview.png" alt="PowerControl — alternador de modos de energia da CPU para Windows" width="800">
</p>

**O PowerControl é um utilitário gratuito e open source para a bandeja do Windows** que alterna a
CPU entre um modo de energia mínimo e um modo de alto desempenho. Ele restaura o plano de
energia original ao sair.

Página do projeto: **https://fand-labs.github.io/pt-BR/#powercontrol**

## Funcionalidades

- **Modo mínimo** (Baixo Consumo): menor desempenho e consumo de energia da CPU.
- **Modo máximo** (Alto Desempenho): alto desempenho, com Precision Boost preservado.
- **Ícone na bandeja do sistema** com menu de contexto.
- **Instância única** (protegida por mutex).
- **Restaura o plano de energia original** ao sair.
- **Aplicativo Win32 nativo**: um executável, manifesto UAC e configurações em `PowerControl.ini`.

## Requisitos

- Windows 10/11 x86.
- Direitos de administrador (UAC) para alterar o plano de energia.

## Download

Pacote na página de [Releases](https://github.com/Fand-labs/PowerControl/releases):

- **Portátil**: baixe `PowerControl.exe`, coloque em qualquer pasta e execute. Aceite o aviso do
  UAC.

Link direto da versão atual (1.0.0):

| Arquivo | Download | SHA-256 |
|---|---|---|
| PowerControl.exe | [baixar](https://github.com/Fand-labs/PowerControl/releases/download/v1.0.0/PowerControl.exe) | `73bfb99bb4ed1554f928661ce8c98280990c719f90a1b5b56de4828e2eb66c63` |

Confira antes de executar:

```powershell
Get-FileHash .\PowerControl.exe -Algorithm SHA256
```

O executável **ainda não tem assinatura de código**, então o SmartScreen do Windows pode mostrar
um aviso. Versões anteriores continuam nas tags de release.

## Compilar do código-fonte

```bat
rc app.rc
cl /O2 /FePowerControl.exe src\main.c user32.lib gdi32.lib shell32.lib app.res /link /SUBSYSTEM:WINDOWS /MACHINE:X86
```

Ou rode `build-release.ps1` em um Prompt de Comando do Desenvolvedor.

### Ícone

O ícone canônico é `assets\icon.svg`. `assets\icon.ico` traz os tamanhos usados pelo executável e
pela bandeja.

## Estrutura do projeto

```
PowerControl\
├── src\main.c          aplicativo Win32
├── assets\             icon.svg, icon.ico, ícones da bandeja e capa social
├── app.rc              recursos
├── app.manifest        manifesto UAC
├── PowerControl.ini    configurações
└── build-release.ps1
```

## Contribuindo

Ideias, bug reports e PRs são bem-vindos: veja [CONTRIBUTING.md](CONTRIBUTING.md) e
[SECURITY.md](SECURITY.md) para reportar vulnerabilidades. Veja [CHANGELOG.md](CHANGELOG.md) para
o histórico de versões.

## Licença

[MIT](LICENSE) © Fand-labs

---

Parte da **[Fand-labs](https://github.com/Fand-labs)** — laboratório independente de software open
source que cria aplicativos desktop práticos, utilitários para Windows, ferramentas de
monitoramento de hardware e recursos para desenvolvedores. Hub dos projetos:
[fand-labs.github.io/pt-BR](https://fand-labs.github.io/pt-BR/). Outros projetos:
[RedCore](https://github.com/Fand-labs/RedCore),
[VeloCopy](https://github.com/Fand-labs/VeloCopy) e
[Net Speed Monitor](https://github.com/Fand-labs/NetSpeedMonitor).
