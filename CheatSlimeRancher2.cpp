#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <vector>
#include <TlHelp32.h>


void BannerSlime() {

    std::cout << "      ____  _ _              " << std::endl;
    std::cout << "     / ___|| (_)_ __ ___   ___ " << std::endl;
    std::cout << "     \\___ \\| | | '_ ` _ \\ / _ \\" << std::endl;
    std::cout << "      ___) | | | | | | | |  __/" << std::endl;
    std::cout << "     |____/|_|_|_| |_| |_|\\___|" << std::endl;
    std::cout << "    >> SLIME RANCHER 2 CHEAT <<" << std::endl;
    std::cout << "-------------------------------" << std::endl;

}




// Função para achar a DLL
DWORD_PTR ObterModuloBase(DWORD pid, const char* nomeModulo) {
    DWORD_PTR base = 0;
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
    if (hSnapshot != INVALID_HANDLE_VALUE) {
        MODULEENTRY32 moduloEntrada;
        moduloEntrada.dwSize = sizeof(moduloEntrada);
        if (Module32First(hSnapshot, &moduloEntrada)) {
            do {
                if (strcmp(moduloEntrada.szModule, nomeModulo) == 0) {
                    base = (DWORD_PTR)moduloEntrada.modBaseAddr;
                    break;
                }
            } while (Module32Next(hSnapshot, &moduloEntrada));
        }
    }
    CloseHandle(hSnapshot);
    return base;
}


DWORD_PTR AcharEnderecoFinal(HANDLE hProc, DWORD_PTR ptrInicial, std::vector<unsigned int> offsets) {
    DWORD_PTR addr = ptrInicial;
    for (unsigned int i = 0; i < offsets.size(); ++i) {
        // Lê o endereço guardado no ponto atual e pula para ele
        if (!ReadProcessMemory(hProc, (LPCVOID)addr, &addr, sizeof(addr), 0)) {
            return 0; // Se falhar a leitura, retorna 0
        }
        // Soma o offset do próximo nível
        addr += offsets[i];
    }
    return addr;
}

int main() {
	BannerSlime();

	
    DWORD pid = 0;
    DWORD ValorMoedas = 99999;

    HWND JanelaSlime = FindWindowA(NULL, "SlimeRancher2");
    if (JanelaSlime == NULL) {
        printf("Jogo nao encontrado! Abra o jogo antes de rodar o programa.\n");
        return 1;
    }

    GetWindowThreadProcessId(JanelaSlime, &pid);
    std::cout << "PID encontrado: " << pid << std::endl;

    HANDLE ProcessSlimeRancher = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
    if (ProcessSlimeRancher == NULL) {
        printf("Nao foi possivel abrir o processo! Tente rodar como Administrador.\n");
        return 1;
    }

    // Pega a base da DLL
    DWORD_PTR baseDLL = ObterModuloBase(pid, "GameAssembly.dll");
    if (baseDLL == 0) {
        printf("Nao foi possivel encontrar a GameAssembly.dll\n");
        return 1;
    }
    
    // Início da cadeia: Base + primeiro offset verde do Cheat Engine
    DWORD_PTR baseAddress = baseDLL + 0x03440948;

    // Lista de offsets de baixo para cima
    std::vector<unsigned int> offsets = { 0x48, 0x40, 0xB8, 0x28, 0x20, 0x450 };

    // Calcula o endereço final pulando de ponteiro em ponteiro
    DWORD_PTR coinAddress = AcharEnderecoFinal(ProcessSlimeRancher, baseAddress, offsets);
    
    if (coinAddress != 0) {
        std::cout << "Endereco das Moedas: 0x" << std::hex << std::uppercase << coinAddress << std::endl;
        
        // Escreve o novo valor
        if (WriteProcessMemory(ProcessSlimeRancher, (LPVOID)coinAddress, &ValorMoedas, sizeof(ValorMoedas), NULL)) {
            printf("Sucesso! Moedas alteradas.\n");
        } else {
            printf("Erro ao escrever o valor final.\n");
        }
    } else {
        printf("Erro ao seguir a cadeia de ponteiros.\n");
    }

    CloseHandle(ProcessSlimeRancher);
    system("pause"); // Para o console não fechar sozinho
    return 0;
}