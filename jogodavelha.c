#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <conio.h>  // Para ocultar senha no Windows

#define USERNAME_SIZE 50
#define PASSWORD_SIZE 50
#define ROWS 3
#define COLS 3
#define ARQUIVO_USUARIOS "usuarios.dat"
#define ARQUIVO_PARTIDA "partida_salva.dat"

typedef struct {
    char username[USERNAME_SIZE];
    char password[PASSWORD_SIZE];
    int wins;
} User;

typedef struct {
    char tabuleiro[ROWS][COLS];
    char jogadorAtual;
    int indexP1;
    int indexP2;
} PartidaSalva;

User* users = NULL;
int userCount = 0;
int userCapacity = 0;

// === Funções ===
void carregarUsuariosDoArquivo();
void salvarUsuariosEmArquivo();
void exportarUsuariosParaTXT();
int criarLogin();
int logarUsuario();
char* ocultarSenha(char senha[], int max);
void exibirRanking();
void ordenarRanking();
char jogarPartidaComLogin(int indexP1, int indexP2);
char jogarPartidaSemLogin();
void inicializarTabuleiro(char tabuleiro[ROWS][COLS]);
void exibirTabuleiro(const char tabuleiro[ROWS][COLS]);
bool fazerJogada(char tabuleiro[ROWS][COLS], int linha, int coluna, char jogador);
bool verificarVitoria(const char tabuleiro[ROWS][COLS], char jogador);
bool verificarEmpate(const char tabuleiro[ROWS][COLS]);
bool carregarPartida(PartidaSalva* partida);
void salvarPartida(PartidaSalva partida);
void removerPartidaSalva();

int main() {
    carregarUsuariosDoArquivo();
    int opcao;

    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Criar login\n");
        printf("2. Jogar com login (P1 e P2)\n");
        printf("3. Jogar sem login\n");
        printf("4. Ranking de vencedores\n");
        printf("0. Sair\n");
        printf("==========================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch(opcao) {
            case 1:
                criarLogin();
                break;

            case 2: {
                printf("\n=== JOGAR COM LOGIN ===\n");

                PartidaSalva partida;
                if (carregarPartida(&partida)) {
                    printf("Uma partida salva foi encontrada. Deseja continuar? (s/n): ");
                    char r;
                    scanf(" %c", &r);
                    getchar();
                    if (r == 's' || r == 'S') {
                        char vencedor = jogarPartidaComLogin(partida.indexP1, partida.indexP2);
                        if (vencedor == 'X') {
                            users[partida.indexP1].wins++;
                            printf("\n%s (X) venceu a partida!\n", users[partida.indexP1].username);
                        } else if (vencedor == 'O') {
                            users[partida.indexP2].wins++;
                            printf("\n%s (O) venceu a partida!\n", users[partida.indexP2].username);
                        } else {
                            printf("\nA partida terminou em empate!\n");
                        }
                        removerPartidaSalva();
                        break;
                    }
                }

                printf("Para o Jogador X:\n");
                int indexP1 = logarUsuario();
                if(indexP1 < 0) break;

                printf("\nPara o Jogador O:\n");
                int indexP2 = logarUsuario();
                if(indexP2 < 0) break;

                char vencedor = jogarPartidaComLogin(indexP1, indexP2);
                if(vencedor == 'X') {
                    users[indexP1].wins++;
                    printf("\n%s (X) venceu a partida!\n", users[indexP1].username);
                } else if(vencedor == 'O') {
                    users[indexP2].wins++;
                    printf("\n%s (O) venceu a partida!\n", users[indexP2].username);
                } else {
                    printf("\nA partida terminou em empate!\n");
                }
                break;
            }

            case 3: {
                printf("\n=== JOGAR SEM LOGIN ===\n");
                char vencedor = jogarPartidaSemLogin();
                if(vencedor == 'X') printf("\nO jogador X venceu a partida!\n");
                else if(vencedor == 'O') printf("\nO jogador O venceu a partida!\n");
                else printf("\nA partida terminou em empate!\n");
                break;
            }

            case 4:
                exibirRanking();
                break;

            case 0:
                printf("\nSaindo...\n");
                break;

            default:
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }
    } while(opcao != 0);

    salvarUsuariosEmArquivo();
    free(users);
    return 0;
}

void carregarUsuariosDoArquivo() {
    FILE* arquivo = fopen(ARQUIVO_USUARIOS, "rb");
    if (arquivo == NULL) {
        userCapacity = 2;
        userCount = 0;
        users = (User*)malloc(userCapacity * sizeof(User));
        return;
    }

    fread(&userCount, sizeof(int), 1, arquivo);
    userCapacity = userCount * 2;
    users = (User*)malloc(userCapacity * sizeof(User));
    fread(users, sizeof(User), userCount, arquivo);
    fclose(arquivo);
}

void salvarUsuariosEmArquivo() {
    FILE* arquivo = fopen(ARQUIVO_USUARIOS, "wb");
    if (arquivo == NULL) {
        printf("Erro ao salvar os dados dos usuarios.\n");
        return;
    }
    fwrite(&userCount, sizeof(int), 1, arquivo);
    fwrite(users, sizeof(User), userCount, arquivo);
    fclose(arquivo);
    exportarUsuariosParaTXT();
}

void exportarUsuariosParaTXT() {
    FILE* arquivo = fopen("usuarios.txt", "w");
    if (arquivo == NULL) {
        printf("Erro ao criar o arquivo usuarios.txt\n");
        return;
    }

    fprintf(arquivo, "=== Lista de Usuarios Cadastrados ===\n");
    for (int i = 0; i < userCount; i++) {
        fprintf(arquivo, "%d) %s - %d vitorias\n", i + 1, users[i].username, users[i].wins);
    }

    fclose(arquivo);
}

int criarLogin() {
    printf("\n=== CRIAR LOGIN ===\n");

    if(userCount == userCapacity) {
        userCapacity *= 2;
        User* temp = (User*)realloc(users, userCapacity * sizeof(User));
        if(temp == NULL) {
            printf("Erro ao realocar memoria para usuarios.\n");
            return -1;
        }
        users = temp;
    }

    char username[USERNAME_SIZE];
    printf("Digite um nome de usuario: ");
    fgets(username, USERNAME_SIZE, stdin);
    username[strcspn(username, "\n")] = '\0';

    for(int i = 0; i < userCount; i++) {
        if(strcmp(users[i].username, username) == 0) {
            printf("Esse nome de usuario ja existe. Tente outro.\n");
            return -1;
        }
    }

    char senha[PASSWORD_SIZE];
    printf("Digite sua senha: ");
    ocultarSenha(senha, PASSWORD_SIZE);

    strcpy(users[userCount].username, username);
    strcpy(users[userCount].password, senha);
    users[userCount].wins = 0;
    userCount++;

    printf("Usuario criado com sucesso!\n");
    return userCount - 1;
}

int logarUsuario() {
    char username[USERNAME_SIZE];
    char senha[PASSWORD_SIZE];

    printf("Digite seu nome de usuario: ");
    fgets(username, USERNAME_SIZE, stdin);
    username[strcspn(username, "\n")] = '\0';

    printf("Digite sua senha: ");
    ocultarSenha(senha, PASSWORD_SIZE);

    for(int i = 0; i < userCount; i++) {
        if(strcmp(users[i].username, username) == 0 && strcmp(users[i].password, senha) == 0) {
            printf("Login bem-sucedido!\n");
            return i;
        }
    }

    printf("Usuario ou senha incorretos.\n");
    return -1;
}

char* ocultarSenha(char senha[], int max) {
    int i = 0;
    char ch;

    while ((ch = getch()) != '\r' && i < max - 1) {
        if (ch == '\b' && i > 0) {
            i--;
            printf("\b \b");
        } else if (ch != '\b') {
            senha[i++] = ch;
            printf("*");
        }
    }
    senha[i] = '\0';
    printf("\n");

    return senha;
}

void exibirRanking() {
    if(userCount == 0) {
        printf("\nNenhum usuario cadastrado ainda.\n");
        return;
    }

    ordenarRanking();
    printf("\n=== RANKING DE VENCEDORES ===\n");
    for(int i = 0; i < userCount; i++) {
        printf("%d) %s - %d vitorias\n", i + 1, users[i].username, users[i].wins);
    }
    printf("\n");
}

void ordenarRanking() {
    for(int i = 0; i < userCount - 1; i++) {
        for(int j = 0; j < userCount - i - 1; j++) {
            if(users[j].wins < users[j + 1].wins) {
                User temp = users[j];
                users[j] = users[j + 1];
                users[j + 1] = temp;
            }
        }
    }
}

char jogarPartidaComLogin(int indexP1, int indexP2) {
    PartidaSalva partida;
    inicializarTabuleiro(partida.tabuleiro);
    partida.jogadorAtual = 'X';
    partida.indexP1 = indexP1;
    partida.indexP2 = indexP2;

    char vencedor = 'D';
    bool partidaRodando = true;

    while(partidaRodando) {
        exibirTabuleiro(partida.tabuleiro);

        int linha, coluna;
        if(partida.jogadorAtual == 'X') {
            printf("%s (X), escolha a linha [0..2]: ", users[indexP1].username);
        } else {
            printf("%s (O), escolha a linha [0..2]: ", users[indexP2].username);
        }
        scanf("%d", &linha);
        printf("Escolha a coluna [0..2]: ");
        scanf("%d", &coluna);

        if(linha == -1 && coluna == -1) {
            salvarPartida(partida);
            printf("\nPartida salva com sucesso!\n");
            return 'D';
        }

        if(linha < 0 || linha >= ROWS || coluna < 0 || coluna >= COLS) {
            printf("\nPosicao invalida! Tente novamente.\n");
            continue;
        }

        if(fazerJogada(partida.tabuleiro, linha, coluna, partida.jogadorAtual)) {
            if(verificarVitoria(partida.tabuleiro, partida.jogadorAtual)) {
                exibirTabuleiro(partida.tabuleiro);
                vencedor = partida.jogadorAtual;
                partidaRodando = false;
            } else if(verificarEmpate(partida.tabuleiro)) {
                exibirTabuleiro(partida.tabuleiro);
                vencedor = 'D';
                partidaRodando = false;
            } else {
                partida.jogadorAtual = (partida.jogadorAtual == 'X') ? 'O' : 'X';
            }
        } else {
            printf("\nPosicao ja ocupada! Tente novamente.\n");
        }
    }

    return vencedor;
}

char jogarPartidaSemLogin() {
    char tabuleiro[ROWS][COLS];
    inicializarTabuleiro(tabuleiro);

    char jogadorAtual = 'X';
    char vencedor = 'D';
    bool partidaRodando = true;

    while(partidaRodando) {
        exibirTabuleiro(tabuleiro);
        int linha, coluna;
        printf("Jogador %c, escolha a linha [0..2]: ", jogadorAtual);
        scanf("%d", &linha);
        printf("Escolha a coluna [0..2]: ");
        scanf("%d", &coluna);

        if(linha < 0 || linha >= ROWS || coluna < 0 || coluna >= COLS) {
            printf("\nPosicao invalida! Tente novamente.\n");
            continue;
        }

        if(fazerJogada(tabuleiro, linha, coluna, jogadorAtual)) {
            if(verificarVitoria(tabuleiro, jogadorAtual)) {
                exibirTabuleiro(tabuleiro);
                vencedor = jogadorAtual;
                partidaRodando = false;
            } else if(verificarEmpate(tabuleiro)) {
                exibirTabuleiro(tabuleiro);
                vencedor = 'D';
                partidaRodando = false;
            } else {
                jogadorAtual = (jogadorAtual == 'X') ? 'O' : 'X';
            }
        } else {
            printf("\nPosicao ja ocupada! Tente novamente.\n");
        }
    }
    return vencedor;
}

void inicializarTabuleiro(char tabuleiro[ROWS][COLS]) {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            tabuleiro[i][j] = ' ';
        }
    }
}

void exibirTabuleiro(const char tabuleiro[ROWS][COLS]) {
    printf("\n     0     1     2\n");
    for (int i = 0; i < ROWS; i++) {
        printf("  %d ", i);
        for (int j = 0; j < COLS; j++) {
            printf("[%c]", tabuleiro[i][j]);
            if (j < COLS - 1) printf(" | ");
        }
        printf("\n");
        if (i < ROWS - 1) {
            printf("    ---------------\n");
        }
    }
    printf("\n");
}

bool fazerJogada(char tabuleiro[ROWS][COLS], int linha, int coluna, char jogador) {
    if(tabuleiro[linha][coluna] == ' ') {
        tabuleiro[linha][coluna] = jogador;
        return true;
    }
    return false;
}

bool verificarVitoria(const char tabuleiro[ROWS][COLS], char jogador) {
    for(int i = 0; i < ROWS; i++) {
        if(tabuleiro[i][0] == jogador && tabuleiro[i][1] == jogador && tabuleiro[i][2] == jogador) return true;
    }
    for(int j = 0; j < COLS; j++) {
        if(tabuleiro[0][j] == jogador && tabuleiro[1][j] == jogador && tabuleiro[2][j] == jogador) return true;
    }
    if(tabuleiro[0][0] == jogador && tabuleiro[1][1] == jogador && tabuleiro[2][2] == jogador) return true;
    if(tabuleiro[0][2] == jogador && tabuleiro[1][1] == jogador && tabuleiro[2][0] == jogador) return true;
    return false;
}

bool verificarEmpate(const char tabuleiro[ROWS][COLS]) {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            if(tabuleiro[i][j] == ' ') return false;
        }
    }
    return true;
}

void salvarPartida(PartidaSalva partida) {
    FILE* f = fopen(ARQUIVO_PARTIDA, "wb");
    if (f) {
        fwrite(&partida, sizeof(PartidaSalva), 1, f);
        fclose(f);
    }
}

bool carregarPartida(PartidaSalva* partida) {
    FILE* f = fopen(ARQUIVO_PARTIDA, "rb");
    if (f) {
        fread(partida, sizeof(PartidaSalva), 1, f);
        fclose(f);
        return true;
    }
    return false;
}

void removerPartidaSalva() {
    remove(ARQUIVO_PARTIDA);
}
