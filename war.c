#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define MAX_NOME 30
#define MAX_COR 10

typedef struct {
    char nome[MAX_NOME];
    char cor[MAX_COR];
    int tropas;
} territorio;

int main() { 
    srand(time(NULL)); // gerador de numeros aleatorios

    int total;

    printf("Quantos territórios deseja registrar? ");
    scanf("%d", &total);

    territorio *mapa = (territorio*) malloc(total * sizeof(territorio));

    // Cadastro dos territórios
    for (int i = 0; i < total; i++) {
        printf("\n==== CADASTRO DO %dº TERRITÓRIO ====\n", i + 1);

        printf("- Nome do território: ");
        scanf("%s", mapa[i].nome);

        printf("- Cor do exército: ");
        scanf("%s", mapa[i].cor);

        printf("- Quantidade de tropas: ");
        scanf("%d", &mapa[i].tropas);
    }

    // Exibição inicial do mapa
    printf("\n===== MAPA DO MUNDO - ESTADO INICIAL =====\n\n");
    for (int i = 0; i < total; i++) {
        printf("TERRITÓRIO %d\n", i + 1);
        printf("- Nome: %s\n", mapa[i].nome);
        printf("- Dominado por: Exército %s\n", mapa[i].cor);
        printf("- Tropas: %d\n\n", mapa[i].tropas);
    }

    int continuar = 1;

    //  loop de ataques
    while (continuar) {
        int atacante, defensor;

        printf("\nEscolha o número do território atacante (ou 0 para sair): ");
        scanf("%d", &atacante);

        if (atacante == 0) {
            printf("\nlimpando memoria...\n");
            break;
        }

        printf("Escolha o número do território defensor: ");
        scanf("%d", &defensor);

        // Ajuste para índices de vetor
        atacante--;
        defensor--;

        // Valida índices
        if (atacante < 0 || atacante >= total || defensor < 0 || defensor >= total) {
            printf("\n Território inválido! Tente novamente.\n");
            continue;
        }

        // Verifica se ataque é válido
        if (strcmp(mapa[atacante].cor, mapa[defensor].cor) == 0) {
            printf("\n Ataque inválido! Não é possível atacar o próprio exército.\n");
            continue;
        }

        if (mapa[atacante].tropas <= 0) {
            printf("\n O território atacante (%s) não possui tropas suficientes!\n", mapa[atacante].nome);
            continue;
        }

        if (mapa[defensor].tropas <= 0) {
            printf("\n O território defensor (%s) já foi neutralizado!\n", mapa[defensor].nome);
            continue;
        }

        // Rolagem dos dados
        int dadoatacante = (rand() % 6) + 1;
        int dadodefensor = (rand() % 6) + 1;

        printf("\n Dado do atacante: %d\n", dadoatacante);
        printf(" Dado do defensor: %d\n", dadodefensor);

        if (dadoatacante > dadodefensor) {
            printf("\n O atacante venceu a batalha!\n");
            strcpy(mapa[defensor].cor, mapa[atacante].cor);
            mapa[defensor].tropas = mapa[atacante].tropas / 2;
            mapa[atacante].tropas /= 2;
        } else {
            printf("\n O defensor resistiu ao ataque!\n");
            mapa[atacante].tropas -= 1;
        }

        // Aviso se tropas zerarem
        for (int i = 0; i < total; i++) {
            if (mapa[i].tropas <= 0) {
                mapa[i].tropas = 0;
                printf("\n O território %s foi neutralizado! \n", mapa[i].nome);
            }
        }

        // Exibição pós-ataque
        printf("\n===== MAPA DO MUNDO - APÓS O ATAQUE =====\n\n");
        for (int i = 0; i < total; i++) {
            printf("TERRITÓRIO %d\n", i + 1);
            printf("- Nome: %s\n", mapa[i].nome);
            printf("- Dominado por: Exército %s\n", mapa[i].cor);
            printf("- Tropas: %d\n\n", mapa[i].tropas);
        }
    }

    free(mapa); 
    


    return 0;
}