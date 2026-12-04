# COLONY OS
Gerenciador de uma colonia espacial em C. Inclui CRUD de habitantes, recursos e tarefas, memoria dinamica e persistencia binaria.

## Compilar no MSYS2 UCRT64
Na pasta do projeto: `gcc -Wall -Wextra -std=c11 -Iinclude main.c src/*.c -o colony.exe`
Executar: `./colony.exe`

A pasta `data` e criada automaticamente. Os arquivos `.dat` sao binarios do programa.

## Estrutura
- `main.c`: inicializacao e encerramento.
- `include/`: estruturas e prototipos.
- `src/`: implementacao dos modulos.
- `data/`: persistencia criada na primeira gravacao.

O projeto usa `calloc` na inicializacao, `realloc` para ampliar vetores e `malloc` ao carregar os arquivos. A interface e textual para manter compatibilidade com o terminal do Windows.
