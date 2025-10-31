#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Pra iniciar o jogo é só executar no terminal: gcc war_missoes.c -o war e depois ./war_missoes
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

char currentPlayerColor[10];

void atribuirMissao(char* destino, char* missoes[], int totalMissoes,
                    const char* corJogador, char** missoesAtribuidas, int numAtribuidas) {
    int idx;
    int tentativas = 0;
    while (1) {
        idx = rand() % totalMissoes;
        tentativas++;
        if (tentativas > 1000) break;

        if ((strstr(missoes[idx], "vermelha") && strcmp(corJogador, "vermelha") == 0) ||
            (strstr(missoes[idx], "azul") && strcmp(corJogador, "azul") == 0)) {
            continue;
        }

        int duplicada = 0;
        for (int j = 0; j < numAtribuidas; ++j) {
            if (missoesAtribuidas[j] && strcmp(missoes[idx], missoesAtribuidas[j]) == 0) {
                duplicada = 1;
                break;
            }
        }
        if (duplicada) continue;

        break;
    }

    strcpy(destino, missoes[idx]);
}

void exibirMissao(const char* missao) {
    printf("\n--- MISSAO ATRIBUIDA ---\n%s\n------------------------\n\n", missao);
}

void atacar(Territorio* atacante, Territorio* defensor) {
    if (!atacante || !defensor) return;

    int dadoAt = (rand() % 6) + 1;
    int dadoDf = (rand() % 6) + 1;

    printf("%s (tropas: %d, cor: %s) ataca %s (tropas: %d, cor: %s)\n",
           atacante->nome, atacante->tropas, atacante->cor,
           defensor->nome, defensor->tropas, defensor->cor);
    printf("Rolagem -> atacante: %d  defensor: %d\n", dadoAt, dadoDf);

    if (dadoAt > dadoDf && atacante->tropas > 1) {
        int movimento = atacante->tropas / 2;
        if (movimento < 1) movimento = 1;
        atacante->tropas -= movimento;
        defensor->tropas = movimento;
        strncpy(defensor->cor, atacante->cor, sizeof(defensor->cor)-1);
        defensor->cor[sizeof(defensor->cor)-1] = '\0';
        printf("Atacante vence! %s agora tem %d tropas e cor %s\n\n",
               defensor->nome, defensor->tropas, defensor->cor);
    } else {
        if (atacante->tropas > 0) atacante->tropas -= 1;
        printf("Atacante perde 1 tropa (agora tem %d)\n\n", atacante->tropas);
    }
}

void exibirMapa(Territorio* mapa, int tamanho) {
    printf("=== MAPA ===\n");
    for (int i = 0; i < tamanho; ++i) {
        printf("[%d] %s - cor: %s - tropas: %d\n", i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("============\n\n");
}

int verificarMissao(char* missao, Territorio* mapa, int tamanho) {
    if (!missao || !mapa) return 0;

    if (strstr(missao, "Conquistar 3")) {
        for (int i = 0; i <= tamanho - 3; ++i) {
            if (strcmp(mapa[i].cor, currentPlayerColor) == 0 &&
                strcmp(mapa[i+1].cor, currentPlayerColor) == 0 &&
                strcmp(mapa[i+2].cor, currentPlayerColor) == 0)
                return 1;
        }
        return 0;
    }

    if (strstr(missao, "Eliminar todas as tropas da cor")) {
        char *p = strstr(missao, "cor ");
        if (p) {
            char corAlvo[10];
            sscanf(p + 4, "%9s", corAlvo);
            for (int i = 0; i < tamanho; ++i)
                if (strcmp(mapa[i].cor, corAlvo) == 0 && mapa[i].tropas > 0) return 0;
            return 1;
        }
        return 0;
    }

    if (strstr(missao, "Ter 10 tropas")) {
        int soma = 0;
        for (int i = 0; i < tamanho; ++i)
            if (strcmp(mapa[i].cor, currentPlayerColor) == 0) soma += mapa[i].tropas;
        return (soma >= 10);
    }

    return 0;
}

void liberarMemoria(Territorio* mapa, int tamanho, char** missoesJogadores, int numPlayers) {
    if (mapa) free(mapa);
    if (missoesJogadores) {
        for (int i = 0; i < numPlayers; ++i)
            if (missoesJogadores[i]) free(missoesJogadores[i]);
        free(missoesJogadores);
    }
}

int main() {
    srand((unsigned)time(NULL));

    int numPlayers = 2;
    char coresJogadores[2][10] = {"vermelha", "azul"};

    char* missoesDisponiveis[] = {
        "Conquistar 3 territorios seguidos",
        "Eliminar todas as tropas da cor vermelha",
        "Ter 10 tropas no total",
        "Eliminar todas as tropas da cor azul",
        "Conquistar 4 territorios quaisquer"
    };
    int totalMissoes = sizeof(missoesDisponiveis) / sizeof(missoesDisponiveis[0]);

    int numTerritorios = 8;
    Territorio* mapa = (Territorio*) calloc(numTerritorios, sizeof(Territorio));
    if (!mapa) return 1;

    for (int i = 0; i < numTerritorios; ++i) {
        snprintf(mapa[i].nome, sizeof(mapa[i].nome), "Territorio-%d", i);
        if (i % 2 == 0) strncpy(mapa[i].cor, coresJogadores[0], sizeof(mapa[i].cor)-1);
        else strncpy(mapa[i].cor, coresJogadores[1], sizeof(mapa[i].cor)-1);
        mapa[i].cor[sizeof(mapa[i].cor)-1] = '\0';
        mapa[i].tropas = (rand() % 4) + 1;
    }

    char** missoesJogadores = (char**) malloc(sizeof(char*) * numPlayers);
    if (!missoesJogadores) { free(mapa); return 1; }

    for (int i = 0; i < numPlayers; ++i) {
        missoesJogadores[i] = (char*) malloc(128);
        if (!missoesJogadores[i]) {
            for (int j = 0; j < i; ++j) free(missoesJogadores[j]);
            free(missoesJogadores);
            free(mapa);
            return 1;
        }
        atribuirMissao(missoesJogadores[i], missoesDisponiveis, totalMissoes, coresJogadores[i], missoesJogadores, i);
    }

    for (int i = 0; i < numPlayers; ++i) {
        printf("Jogador %d (cor: %s):\n", i+1, coresJogadores[i]);
        exibirMissao(missoesJogadores[i]);
    }

    int turno = 0;
    int vencedor = -1;
    int maxTurnos = 200;

    while (turno < maxTurnos && vencedor == -1) {
        for (int jogador = 0; jogador < numPlayers && vencedor == -1; ++jogador) {
            printf("--- Turno do Jogador %d (cor: %s) ---\n", jogador+1, coresJogadores[jogador]);

            // reforço de tropas pra ngm ficar sem tropas no territorio kkkkk
            int reforco = 0;
            for (int i = 0; i < numTerritorios; ++i)
                if (strcmp(mapa[i].cor, coresJogadores[jogador]) == 0) reforco++;
            if (reforco < 1) reforco = 1;
            printf("Jogador %d recebe %d tropas\n", jogador+1, reforco);

            for (int i = 0; i < numTerritorios && reforco > 0; ++i)
                if (strcmp(mapa[i].cor, coresJogadores[jogador]) == 0) { mapa[i].tropas++; reforco--; }

            exibirMapa(mapa, numTerritorios);

            int idxOrigem, idxDestino;
            printf("Indice atacante (-1 para passar): ");
            if (scanf("%d", &idxOrigem) != 1) { while(getchar()!='\n'); idxOrigem=-1; }

            if (idxOrigem < 0 || idxOrigem >= numTerritorios) {
                printf("Passou o turno\n\n");
            } else {
                printf("Indice defensor: ");
                if (scanf("%d", &idxDestino) != 1) { while(getchar()!='\n'); idxDestino=-1; }

                if (idxDestino < 0 || idxDestino >= numTerritorios) {
                    printf("Defensor invalido\n\n");
                } else if (strcmp(mapa[idxOrigem].cor, coresJogadores[jogador]) != 0) {
                    printf("So pode atacar com seus territorios\n\n");
                } else if (strcmp(mapa[idxDestino].cor, coresJogadores[jogador]) == 0) {
                    printf("Nao pode atacar seu proprio territorio\n\n");
                } else if (mapa[idxOrigem].tropas < 1) {
                    printf("Sem tropas suficientes\n\n");
                } else {
                    atacar(&mapa[idxOrigem], &mapa[idxDestino]);
                }
            }

            strncpy(currentPlayerColor, coresJogadores[jogador], sizeof(currentPlayerColor)-1);
            currentPlayerColor[sizeof(currentPlayerColor)-1] = '\0';
            if (verificarMissao(missoesJogadores[jogador], mapa, numTerritorios)) {
                vencedor = jogador;
                break;
            }

            printf("Fim do turno do jogador %d\n\n", jogador+1);
        }
        turno++;
    }

    if (vencedor != -1) {
        printf("\n=== JOGO ENCERRADO ===\n");
        printf("Jogador %d (cor %s) venceu com a missao: %s\n", vencedor+1, coresJogadores[vencedor], missoesJogadores[vencedor]);
    } else {
        printf("\n=== JOGO ENCERRADO (sem vencedor) ===\n");
    }

    liberarMemoria(mapa, numTerritorios, missoesJogadores, numPlayers);
    return 0;
}
