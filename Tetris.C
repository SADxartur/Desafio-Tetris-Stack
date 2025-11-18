#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Definicoes basicas
#define ALTURA_CAMPO 20
#define LARGURA_CAMPO 10
#define LARGURA_BLOCO 4
#define ALTURA_BLOCO 4

// O campo de jogo principal
int campo[ALTURA_CAMPO][LARGURA_CAMPO] = {0};

// Coordenadas da peca atual
int atualX = LARGURA_CAMPO / 2;
int atualY = 0;
int atualPeca = 0;
int atualRotacao = 0;

// Formatos das 7 pecas do Tetris (4 rotacoes cada)
const int Tetrominos[7][4][LARGURA_BLOCO * ALTURA_BLOCO] = {
    // I Piece
    {{{0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
     {{0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0}},
     {{0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
     {{0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0}}},
    // ... (outras pecas precisariam ser definidas aqui)
};

// Funcao para desenhar o campo e a peca
void desenhar_campo() {
    clear(); // Limpa a tela do terminal
    for (int y = 0; y < ALTURA_CAMPO; y++) {
        for (int x = 0; x < LARGURA_CAMPO; x++) {
            if (campo[y][x]) {
                mvprintw(y, x * 2, "[]"); // Desenha blocos fixos
            } else {
                mvprintw(y, x * 2, " ."); // Desenha espaco vazio
            }
        }
    }
    // Desenha a peca atual caindo (logica de iteracao omitida para brevidade)
    // ... 
    refresh(); // Atualiza a tela
}

// Funcao para checar colisoes (essencial)
int checar_colisao(int pX, int pY, int pRotacao, int pPeca) {
    // A logica complexa de colisao fica aqui (checa limites e outros blocos)
    // ...
    return 0; // 0 = sem colisao, 1 = colisao
}

int main() {
    // Inicializa ncurses
    initscr();
    curs_set(0); // Esconde o cursor
    timeout(100); // Define um tempo limite para getch()
    noecho(); // Nao mostra a entrada do usuario

    srand(time(NULL)); // Inicializa gerador de numeros aleatorios
    atualPeca = rand() % 7; // Escolhe a primeira peca

    while (1) {
        // Logica principal do jogo
        int input = getch(); // Captura entrada do usuario
        switch (input) {
            case 'a': // Move para esquerda (exemplo)
                if (!checar_colisao(atualX - 1, atualY, atualRotacao, atualPeca)) atualX--;
                break;
            case 'd': // Move para direita (exemplo)
                if (!checar_colisao(atualX + 1, atualY, atualRotacao, atualPeca)) atualX++;
                break;
            case 'w': // Rotaciona (exemplo)
                // Logica de rotacao e colisao de rotacao
                break;
        }

        // Gravidade: mover a peca para baixo automaticamente
        // ... (logica de tempo e movimento para baixo)
        
        desenhar_campo();
        usleep(100000); // Pequena pausa
    }

    endwin(); // Finaliza ncurses
    return 0;
}