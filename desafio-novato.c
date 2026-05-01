#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Estrutura que representa um território
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// Protótipos das funções
void cadastrarTerritorios(Territorio *mapa, int n);
void exibirTerritorios(Territorio *mapa, int n);
void atacar(Territorio *atacante, Territorio *defensor);
void liberarMemoria(Territorio *mapa);
void limparBuffer();

int main() {
    int n, opAtacante, opDefensor;
    srand(time(NULL)); // Inicializa o gerador de números aleatórios

    printf("=== BEM-VINDO AO SIMULADOR DE GUERRA ===\n");
    printf("Instrucoes: Cadastre os territorios e use os IDs para atacar.\n\n");
    
    printf("Quantos territórios deseja cadastrar? ");
    while (1) {
        int res = scanf("%d", &n);
        if (res == EOF) return 0; // Sai do programa se a entrada fechar
        if (res == 1 && n > 0) break;
        
        printf("Entrada invalida! Digite um numero maior que 0: ");
        limparBuffer();
    }
    limparBuffer(); // Garante que o buffer esteja limpo após ler 'n'

    // Alocação dinâmica
    Territorio *mapa = (Territorio *)malloc(n * sizeof(Territorio));
    if (mapa == NULL) {
        printf("Erro ao alocar memória\n");
        return 1;
    }

    cadastrarTerritorios(mapa, n);

    int continua = 1;
    while (continua) {
        exibirTerritorios(mapa, n);
        
        printf("\nEscolha o território atacante (ID 0 a %d): ", n - 1);
        int resAtk = scanf("%d", &opAtacante);
        if (resAtk == EOF) break;
        if (resAtk != 1) {
            limparBuffer();
            printf("Por favor, digite um numero valido.\n");
            continue;
        }
        limparBuffer();

        printf("Escolha o território defensor (ID 0 a %d): ", n - 1);
        int resDef = scanf("%d", &opDefensor);
        if (resDef == EOF) break;
        if (resDef != 1) {
            limparBuffer();
            printf("Por favor, digite um numero valido.\n");
            continue;
        }
        limparBuffer();

        if (opAtacante < 0 || opAtacante >= n || opDefensor < 0 || opDefensor >= n) {
            printf("ID inválido!\n");
        } else if (strcmp(mapa[opAtacante].cor, mapa[opDefensor].cor) == 0) {
            printf("Erro: Não pode atacar um território da mesma cor!\n");
        } else if (mapa[opAtacante].tropas <= 1) {
            printf("Erro: O atacante precisa de pelo menos 2 tropas para atacar!\n");
        } else {
            atacar(&mapa[opAtacante], &mapa[opDefensor]);
        }

        printf("\nDeseja realizar outro ataque? (1-Sim, 0-Não): ");
        int resCont = scanf("%d", &continua);
        if (resCont == EOF) break;
        if (resCont != 1) {
            printf("Entrada invalida! Digite 1 para Sim ou 0 para Nao: ");
            limparBuffer();
            continua = 1; // Força continuar para pedir de novo se der erro
        } else {
            limparBuffer();
        }
    }

    liberarMemoria(mapa);
    return 0;
}

// --- Implementações das funções ---

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void cadastrarTerritorios(Territorio *mapa, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nCadastro do território %d:\n", i);
        printf("Nome: ");
        if (scanf("%29s", mapa[i].nome) == EOF) return;
        limparBuffer();

        printf("Cor: ");
        if (scanf("%9s", mapa[i].cor) == EOF) return;
        limparBuffer();

        printf("Tropas: ");
        while (1) {
            int resT = scanf("%d", &mapa[i].tropas);
            if (resT == EOF) return;
            if (resT == 1) break;
            
            printf("Valor invalido! Digite um numero para as tropas: ");
            limparBuffer();
        }
        limparBuffer();
    }
}

void exibirTerritorios(Territorio *mapa, int n) {
    printf("\n--- MAPA ATUAL ---\n");
    for (int i = 0; i < n; i++) {
        printf("[%d] %s | Cor: %s | Tropas: %d\n", i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("------------------\n");
}

void atacar(Territorio *atacante, Territorio *defensor) {
    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("\nAtaque de %s (%d) vs Defesa de %s (%d)\n", atacante->nome, dadoAtacante, defensor->nome, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("Vitória! %s conquistou %s.\n", atacante->nome, defensor->nome);
        strcpy(defensor->cor, atacante->cor);
        defensor->tropas = atacante->tropas - 1;
        atacante->tropas = 1;
    } else {
        printf("O defensor resistiu ao ataque!\n");
    }
}

void liberarMemoria(Territorio *mapa) {
    free(mapa);
    printf("\nMemoria liberada. Fim do jogo.\n");
}
