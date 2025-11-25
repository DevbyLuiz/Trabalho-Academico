#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ==========================================================
   TRABALHO DE ESTRUTURA DE DADOS – JOGO ESTILO "WAR"
   Autor: Luiz Felipe Maia Teodoro

   Descrição:
   Sistema acadêmico simplificado que simula territórios,
   ataques e missões. O foco é praticar struct, funções,
   vetores dinâmicos e organização de código.
   ==========================================================*/

/* ----------------------------------------------------------
   STRUCT DO TERRITÓRIO
   Armazena: nome, cor do exército e quantidade de tropas.
-----------------------------------------------------------*/
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

/* ----------------------------------------------------------
   Cadastra vários territórios informados pelo usuário
-----------------------------------------------------------*/
void cadastrarTerritorios(Territorio* mapa, int qtd) {
    printf("\n=== CADASTRO DE TERRITÓRIOS ===\n");

    for (int i = 0; i < qtd; i++) {
        printf("\nTerritório %d:\n", i + 1);

        printf("Nome: ");
        scanf("%s", mapa[i].nome);

        printf("Cor do exército: ");
        scanf("%s", mapa[i].cor);

        printf("Quantidade de tropas: ");
        scanf("%d", &mapa[i].tropas);
    }
}

/* ----------------------------------------------------------
   Exibe todas as informações dos territórios cadastrados
-----------------------------------------------------------*/
void exibirMapa(Territorio* mapa, int qtd) {
    printf("\n=== MAPA ATUAL ===\n");

    for (int i = 0; i < qtd; i++) {
        printf("\nTerritório %d\n", i + 1);
        printf("Nome: %s\n", mapa[i].nome);
        printf("Cor: %s\n", mapa[i].cor);
        printf("Tropas: %d\n", mapa[i].tropas);
    }
}

/* ----------------------------------------------------------
   Função de ataque entre dois territórios
   Cada lado rola um dado (1 a 6) e o maior vence.
-----------------------------------------------------------*/
void atacar(Territorio* atacante, Territorio* defensor) {
    printf("\n=== ATAQUE INICIADO ===\n");

    int dadoA = (rand() % 6) + 1;  // Dado do atacante
    int dadoD = (rand() % 6) + 1;  // Dado do defensor

    printf("Atacante (%s) rolou: %d\n", atacante->nome, dadoA);
    printf("Defensor (%s) rolou: %d\n", defensor->nome, dadoD);

    if (dadoA > dadoD) {
        printf("\nResultado: O atacante venceu!\n");

        // Troca de domínio do território
        strcpy(defensor->cor, atacante->cor);

        // Tropas do defensor reduzidas pela metade
        defensor->tropas /= 2;
        if (defensor->tropas < 1)
            defensor->tropas = 1;

        printf("O território %s agora pertence ao exército %s.\n",
               defensor->nome, defensor->cor);

    } else {
        printf("\nResultado: O defensor resistiu!\n");

        atacante->tropas -= 1;
        if (atacante->tropas < 0)
            atacante->tropas = 0;
    }
}

/* ----------------------------------------------------------
   Sorteia automaticamente uma missão
-----------------------------------------------------------*/
void atribuirMissao(char* destino, char* missoes[], int total) {
    int sorteio = rand() % total;
    strcpy(destino, missoes[sorteio]);
}

/* ----------------------------------------------------------
   Verifica se a missão foi cumprida
   (Regra reduzida para fins acadêmicos)
-----------------------------------------------------------*/
int verificarMissao(char* missao, Territorio* mapa, int tamanho) {

    // Missão: conquistar ou possuir 3 territórios
    if (strstr(missao, "3 territorios")) {

        int count = 0;

        for (int i = 0; i < tamanho; i++)
            if (mapa[i].tropas > 0)
                count++;

        if (count >= 3)
            return 1;
    }
    return 0;
}

/* ----------------------------------------------------------
   Libera toda a memória alocada dinamicamente
-----------------------------------------------------------*/
void liberarMemoria(Territorio* mapa, char* missao1, char* missao2) {
    free(mapa);
    free(missao1);
    free(missao2);
}

/* ----------------------------------------------------------
   MAIN – Fluxo geral do programa
-----------------------------------------------------------*/
int main() {
    srand(time(NULL)); // Inicializa geração aleatória

    int qtd;

    printf("Quantos territórios deseja cadastrar? ");
    scanf("%d", &qtd);

    // Verificação simples de segurança
    if (qtd <= 0) {
        printf("Quantidade inválida.\n");
        return 1;
    }

    // Aloca o vetor de territórios
    Territorio* mapa = (Territorio*) malloc(qtd * sizeof(Territorio));

    cadastrarTerritorios(mapa, qtd);

    printf("\nMapa carregado com sucesso!\n");
    exibirMapa(mapa, qtd);

    /* ---------------- MISSÕES DISPONÍVEIS ---------------- */
    char* missoes[] = {
        "Conquistar 3 territorios seguidos",
        "Eliminar todas as tropas da cor vermelha",
        "Dominar metade do mapa",
        "Conquistar qualquer territorio azul",
        "Acumular mais de 20 tropas no total"
    };

    // Armazena missão de cada jogador
    char* missaoJog1 = (char*) malloc(100 * sizeof(char));
    char* missaoJog2 = (char*) malloc(100 * sizeof(char));

    atribuirMissao(missaoJog1, missoes, 5);
    atribuirMissao(missaoJog2, missoes, 5);

    printf("\nMissão do Jogador 1: %s\n", missaoJog1);
    printf("Missão do Jogador 2: %s\n", missaoJog2);

    /* ---------------- ATAQUE ---------------- */
    int atq, def;

    printf("\nEscolha o número do território atacante: ");
    scanf("%d", &atq);

    printf("Escolha o número do território defensor: ");
    scanf("%d", &def);

    // Ajuste de índice do usuário para índice do vetor
    atacar(&mapa[atq - 1], &mapa[def - 1]);

    exibirMapa(mapa, qtd);

    if (verificarMissao(missaoJog1, mapa, qtd))
        printf("\nJogador 1 venceu cumprindo sua missão!\n");

    if (verificarMissao(missaoJog2, mapa, qtd))
        printf("\nJogador 2 venceu cumprindo sua missão!\n");

    liberarMemoria(mapa, missaoJog1, missaoJog2);

    return 0;
}

