# Trabalho-SO-corredor-robos

# Controle de Movimentação de Robôs em Hospital

Trabalho Prático de Sistemas Operacionais (IFNMG - 2026). Simulação concorrente em linguagem C utilizando `pthreads` e semáforos POSIX para controlar o tráfego de robôs autônomos em um corredor hospitalar estreito.

## Regras do Sistema
* **Capacidade:** Máximo de 3 robôs simultaneamente no corredor.
* **Sentido único:** Apenas um sentido por vez (`A -> B` ou `B -> A`).
* **Justiça:** Alternância de sentido quando há robôs aguardando no lado oposto, evitando inanição (*starvation*).

## Estrutura dos Arquivos
* `main.c`: leitura dos argumentos, criação e espera das threads.
* `robo.h` / `robo.c`: estrutura e ciclo de vida individual de cada robô.
* `corredor.h` / `corredor.c`: controle de exclusão mútua, semáforos e variáveis de condição.
* `Makefile`: automação de compilação, limpeza e teste com Valgrind.

## Como Compilar e Executar

Para compilar o projeto:
```bash
make
```

Para executar com uma quantidade específica de robôs (16, 32, 64, 128, 512 ou 1024):
```bash
./corredor 32
```

Para executar o teste de memória exigido com Valgrind:
```bash
make exeRobos
```

Para limpar os arquivos compilados:
```bash
make clean
```