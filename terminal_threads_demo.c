/*
 * terminal_threads_demo_windows.c
 *
 * Demonstracao de:
 *   - Threads nativas do Windows (CreateThread)
 *   - Sincronizacao de dados compartilhados (CRITICAL_SECTION)
 *   - Atualizacao de regioes do terminal (SetConsoleCursorPosition)
 *   - Leitura de teclado sem bloquear a interface (_kbhit / _getch)
 *
 * Compilacao com MinGW-w64:
 *   gcc -Wall -Wextra -std=c11 terminal_threads_demo_windows.c -o demo.exe
 *
 * Execucao:
 *   .\demo.exe
 */

#include <windows.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    double temperatura;
    double oxigenio;
    double pressao;
    int contador;
    int pausado;
    int encerrar;
    int intervalo_ms;
} EstadoSimulacao;

static EstadoSimulacao estado = {
    22.5, 98.0, 101.3, 0, 0, 0, 500
};

static CRITICAL_SECTION trava;
static HANDLE thread_simulacao;
static HANDLE saida_console;

static void posicionar_cursor(short coluna, short linha) {
    COORD posicao;
    posicao.X = coluna;
    posicao.Y = linha;
    SetConsoleCursorPosition(saida_console, posicao);
}

static void definir_cor(WORD cor) {
    SetConsoleTextAttribute(saida_console, cor);
}

static void escrever_em(short coluna, short linha, WORD cor, const char *texto) {
    posicionar_cursor(coluna, linha);
    definir_cor(cor);
    printf("%s", texto);
    definir_cor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    fflush(stdout);
}

static DWORD WINAPI thread_atualizacao(LPVOID parametro) {
    (void)parametro;

    for (;;) {
        int intervalo;

        EnterCriticalSection(&trava);

        if (estado.encerrar) {
            LeaveCriticalSection(&trava);
            break;
        }

        intervalo = estado.intervalo_ms;

        if (!estado.pausado) {
            /* Pequenas variacoes aleatorias para simular sensores. */
            estado.temperatura += ((rand() % 101) - 50) / 100.0;
            estado.oxigenio += ((rand() % 101) - 50) / 100.0;
            estado.pressao += ((rand() % 101) - 50) / 100.0;

            if (estado.temperatura < 18.0) estado.temperatura = 18.0;
            if (estado.temperatura > 30.0) estado.temperatura = 30.0;
            if (estado.oxigenio < 85.0) estado.oxigenio = 85.0;
            if (estado.oxigenio > 100.0) estado.oxigenio = 100.0;
            if (estado.pressao < 95.0) estado.pressao = 95.0;
            if (estado.pressao > 108.0) estado.pressao = 108.0;

            estado.contador++;
        }

        LeaveCriticalSection(&trava);

        Sleep((DWORD)intervalo);
    }

    return 0;
}

static void desenhar_tela(void) {
    CONSOLE_SCREEN_BUFFER_INFO info;
    EstadoSimulacao copia;
    char linha[160];
    WORD cor_status;

    EnterCriticalSection(&trava);
    copia = estado;
    LeaveCriticalSection(&trava);

    GetConsoleScreenBufferInfo(saida_console, &info);

    snprintf(linha, sizeof(linha), "THREADS + CURSOR - DEMO WINDOWS");
    escrever_em(2, 1, FOREGROUND_GREEN | FOREGROUND_INTENSITY, linha);

    escrever_em(2, 3, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY,
                "PAINEL DE SENSORES");

    snprintf(linha, sizeof(linha), "Temperatura : %5.1f C       ", copia.temperatura);
    escrever_em(2, 5, FOREGROUND_GREEN | FOREGROUND_INTENSITY, linha);

    snprintf(linha, sizeof(linha), "Oxigenio    : %5.1f %%       ", copia.oxigenio);
    cor_status = (copia.oxigenio < 90.0)
        ? FOREGROUND_RED | FOREGROUND_INTENSITY
        : FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    escrever_em(2, 6, cor_status, linha);

    snprintf(linha, sizeof(linha), "Pressao     : %5.1f kPa      ", copia.pressao);
    escrever_em(2, 7, FOREGROUND_GREEN | FOREGROUND_INTENSITY, linha);

    snprintf(linha, sizeof(linha), "Atualizacoes: %d             ", copia.contador);
    escrever_em(2, 9, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY, linha);

    snprintf(linha, sizeof(linha), "Simulacao   : %s             ",
             copia.pausado ? "PAUSADA " : "EM EXECUCAO");
    escrever_em(2, 10,
                copia.pausado
                    ? FOREGROUND_RED | FOREGROUND_INTENSITY
                    : FOREGROUND_GREEN | FOREGROUND_INTENSITY,
                linha);

    snprintf(linha, sizeof(linha), "Intervalo   : %d ms          ", copia.intervalo_ms);
    escrever_em(2, 11, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY, linha);

    escrever_em(2, 14, FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY,
                "CONTROLES");
    escrever_em(2, 15, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
                "[ESPACO] Pausar/retomar");
    escrever_em(2, 16, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
                "[+] ou [=] Aumentar velocidade");
    escrever_em(2, 17, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
                "[-] Diminuir velocidade");
    escrever_em(2, 18, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
                "[Q] Encerrar");

    posicionar_cursor(0, 20);
    fflush(stdout);
}

int main(void) {
    CONSOLE_CURSOR_INFO cursor_info;
    int tecla;

    srand((unsigned int)time(NULL));
    saida_console = GetStdHandle(STD_OUTPUT_HANDLE);

    if (saida_console == INVALID_HANDLE_VALUE || saida_console == NULL) {
        fprintf(stderr, "Nao foi possivel acessar o console.\n");
        return 1;
    }

    InitializeCriticalSection(&trava);

    /* Limpa a tela e esconde o cursor enquanto a interface e exibida. */
    system("cls");
    cursor_info.dwSize = 25;
    cursor_info.bVisible = FALSE;
    SetConsoleCursorInfo(saida_console, &cursor_info);

    thread_simulacao = CreateThread(
        NULL, 0, thread_atualizacao, NULL, 0, NULL
    );

    if (thread_simulacao == NULL) {
        fprintf(stderr, "Falha ao criar a thread de simulacao.\n");
        DeleteCriticalSection(&trava);
        return 1;
    }

    escrever_em(2, 0, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
                "==============================================================");

    for (;;) {
        desenhar_tela();

        /* A interface continua responsiva enquanto a thread atualiza os dados. */
        if (_kbhit()) {
            tecla = _getch();

            if (tecla == 'q' || tecla == 'Q') {
                break;
            }

            EnterCriticalSection(&trava);

            if (tecla == ' ') {
                estado.pausado = !estado.pausado;
            } else if (tecla == '+' || tecla == '=') {
                if (estado.intervalo_ms > 100) {
                    estado.intervalo_ms -= 100;
                }
            } else if (tecla == '-') {
                if (estado.intervalo_ms < 2000) {
                    estado.intervalo_ms += 100;
                }
            }

            LeaveCriticalSection(&trava);
        }

        Sleep(50);
    }

    /* Solicita o encerramento e aguarda a thread terminar. */
    EnterCriticalSection(&trava);
    estado.encerrar = 1;
    LeaveCriticalSection(&trava);

    WaitForSingleObject(thread_simulacao, INFINITE);
    CloseHandle(thread_simulacao);

    /* Restaura a visibilidade do cursor e as cores padrao. */
    cursor_info.dwSize = 25;
    cursor_info.bVisible = TRUE;
    SetConsoleCursorInfo(saida_console, &cursor_info);
    definir_cor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    system("cls");
    printf("Simulacao encerrada. Ate a proxima!\n");

    DeleteCriticalSection(&trava);
    return 0;
}
