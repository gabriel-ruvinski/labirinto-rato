#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

#define TAM 31

typedef struct {
    bool parede;
    bool visitada;
    bool beco;
} Posicao;

Posicao labirinto[TAM][TAM];

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// =============
// == FUNCOES ==
// =============

// Configurar a Seed
int configurarSeed() {
    unsigned int seed;

    printf("Deseja inserir uma semente? (0 para aleatoria)\n");
    printf("-> ");
    scanf("%u", &seed);

    // Se usuario digitar 0, e gerada uma seed aleatoria
    if(seed == 0)
        seed = time(NULL);

    srand(seed); // Gerando seed

    return seed;
}

// Inicializar as posicoes do labirinto
void inicializarLab() {
    int i, j;

    for(i = 0; i < TAM; i++) {
        for(j = 0; j < TAM; j++) {
            labirinto[i][j].parede = true;
            labirinto[i][j].visitada = false;
            labirinto[i][j].beco = false;
        }
    }
}

// Algoritmo de geracao do Labirinto
void dfs(int x, int y) {
    int dirs[4][2] = {
        {0, 2}, {0, -2}, {2, 0}, {-2, 0}
    };
    int i;

    labirinto[x][y].parede = false;
    labirinto[x][y].visitada = true;

    // Embaralhar direcoes com Fisher-Yates
    for(i = 3; i > 0; i--) {
        int r = rand() % (i + 1);
        int tmp0 = dirs[r][0], tmp1 = dirs[r][1];
        dirs[r][0] = dirs[i][0]; dirs[r][1] = dirs[i][1];
        dirs[i][0] = tmp0;       dirs[i][1] = tmp1;
    }

    // Iterar nas direcoes embaralhadas
    for(i = 0; i < 4; i++) {
        int nx = x + dirs[i][0];
        int ny = y + dirs[i][1];

        if(nx > 0 && nx < TAM-1 && ny > 0 && ny < TAM-1) {
            if(labirinto[nx][ny].visitada == false) {

                // abre caminho entre celulas
                labirinto[x + dirs[i][0]/2][y + dirs[i][1]/2].parede = false;

                dfs(nx, ny);
            }
        }
    }
}

// Gerando o labirinto
void gerarLab() {
    inicializarLab();
    dfs(1, 1);

    // Garantindo que terá uma entrada e uma saída
    labirinto[1][1].parede = false;
    labirinto[TAM-2][TAM-2].parede = false;
}

// Imprimir as posicoes do labirinto
void imprimirLab() {
    int i, j;
    system("cls");

    printf("---------- LABIRINTO GERADO -------------------------------------------------------");
    for(i = 0; i < TAM; i++) {
        gotoxy(22, i+2);
        // Repete cada linha 2x para ficar quadrado
            for(j = 0; j < TAM; j++) {

                // Entrada
                if(i == 1 && j == 1)
                    printf("EE");

                // Saida
                else if(i == TAM-2 && j == TAM-2)
                    printf("SS");

                // Parede
                else if(labirinto[i][j].parede)
                    printf("%c%c", 219, 219);

                // Vazio
                else
                    printf("  ");
            }
    }
}

int main() {
    unsigned int seed = configurarSeed();
    gerarLab();   // ja chama inicializarLab() internamente
    imprimirLab();

    gotoxy(2, 2);
    printf("* Seed: %u\n", seed);
    gotoxy(2, 3);
    printf("* Tempo:\n");
    gotoxy(2, 4);
    printf("* Movimentos:");
    gotoxy(0, 33);
    return 0;
}
