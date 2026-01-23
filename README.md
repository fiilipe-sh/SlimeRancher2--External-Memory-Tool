# Slime Rancher 2 - External Memory Tool (C++)
<img width="563" height="417" alt="Captura de tela 2026-01-22 205226" src="https://github.com/user-attachments/assets/fa73030d-c9af-4ad6-bef8-b8d0795cae3a" />





Este é um projeto educacional demonstrando como realizar a manipulação de memória externa em um processo Windows de 64 bits utilizando a API do Windows.

🚀 Funcionalidades
Localização Dinâmica de Processo: Identifica o jogo através do título da janela.

Base Address Discovery: Localiza o endereço base da GameAssembly.dll dinamicamente para contornar o ASLR.

Pointer Chain Walking: Navega por uma cadeia de ponteiros e offsets (Multi-level pointers).

Memory Injection: Altera valores de memória (Newbucks/Moedas) de forma externa.

🛠️ Tecnologias Utilizadas
Linguagem: C++

API: Windows API (WinAPI)

Compilador: MinGW/g++ (x64)

⚠️ Aviso Legal (Disclaimer)
Este projeto foi criado estritamente para fins de estudo sobre arquitetura de memória e segurança de software. O autor não se responsabiliza pelo uso indevido desta ferramenta. Não utilize em jogos online ou competitivos.


📋 Como Compilar
Para compilar este projeto, certifique-se de estar usando um compilador de 64 bits (como o MinGW-w64) e execute o seguinte comando:

```bash
g++ CheatSlimeRancher2.cpp -o SlimeCheat.exe -static-libgcc -static-libstdc++
Nota: É necessário compilar como x64 porque o Slime Rancher 2 é um processo de 64 bits.
