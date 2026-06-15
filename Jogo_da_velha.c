#include <stdio.h>

char jogador1[20], jogador2[20];  //Nomes dos jogadores
char tabuleiro[3][3];  //Tabuleiro do jogo

void inicializarTabuleiro(char tabuleiro[3][3]) {  //Inicializa o tabuleiro com espaços em branco
    int i,j;
    for(i=0; i<3; i++) {
        for(j=0; j<3; j++) {
            tabuleiro[i][j] = ' ';
        }
    }
}

void printtabuleiro(char tabuleiro[3][3]) {  //Imprime o tabuleiro na tela
    int i,j;
    for(i=0; i<3; i++) {
        for(j=0; j<3; j++) {
            printf("%c", tabuleiro[i][j]);
            if(j<2) printf("|");
        }
        printf("\n");
        if(i<2) printf("-----\n");
    }
}

int verificarVencedor(char tabuleiro[3][3]) {  //Verifica se há um vencedor
    int i;
    // Verifica as linhas
    for(i=0; i<3; i++) {
        if(tabuleiro[i][0] == tabuleiro[i][1] && tabuleiro[i][1] == tabuleiro[i][2] && tabuleiro[i][0] != ' ') {
            return 1;  // Jogador 1 vence
        }
    }
    // Verifica as colunas
    for(i=0; i<3; i++) {
        if(tabuleiro[0][i] == tabuleiro[1][i] && tabuleiro[1][i] == tabuleiro[2][i] && tabuleiro[0][i] != ' ') {
            return 1;  // Jogador 1 vence
        }
    }
    // Verifica as diagonais
    if(tabuleiro[0][0] == tabuleiro[1][1] && tabuleiro[1][1] == tabuleiro[2][2] && tabuleiro[0][0] != ' ') {
        return 1;  // Jogador 1 vence
    }
    if(tabuleiro[0][2] == tabuleiro[1][1] && tabuleiro[1][1] == tabuleiro[2][0] && tabuleiro[0][2] != ' ') {
        return 1;  // Jogador 1 vence
    }
    return 0;  // Nenhum vencedor ainda
}

int main() {
    int linha, coluna, jogadorAtual = 1, jogadas = 0;
    
    printf("Digite o nome do Jogador 1 (X): "); // Inicializa o nome do jogador 1
    scanf("%s", jogador1);
    printf("Digite o nome do Jogador 2 (O): "); // Inicializa o nome do jogador 2
    scanf("%s", jogador2);
    
    inicializarTabuleiro(tabuleiro);
    
    while(jogadas < 9) {
        printtabuleiro(tabuleiro);
        if(jogadorAtual == 1) {
            printf("%s, digite a linha e coluna para jogar (0-2): ", jogador1);
        } else {
            printf("%s, digite a linha e coluna para jogar (0-2): ", jogador2);
        }
        scanf("%d %d", &linha, &coluna);
        
        if(linha >= 0 && linha < 3 && coluna >= 0 && coluna < 3 && tabuleiro[linha][coluna] == ' ') {
            if(jogadorAtual == 1) {
                tabuleiro[linha][coluna] = 'X';
            } else {
                tabuleiro[linha][coluna] = 'O';
            }
            jogadas++;
            
            if(verificarVencedor(tabuleiro)) {
                printtabuleiro(tabuleiro);
                if(jogadorAtual == 1) {
                    printf("Parabens %s! Voce venceu!\n", jogador1);
                } else {
                    printf("Parabens %s! Voce venceu!\n", jogador2);
                }
                return 0;
            }
            
            jogadorAtual = (jogadorAtual == 1) ? 2 : 1; // Alterna entre os jogadores
        } else {
            printf("Jogada invalida. Tente novamente.\n");
        }
    }
    
    printtabuleiro(tabuleiro);
    printf("Empate! O jogo terminou sem vencedores.\n");
    
    return 0;
}