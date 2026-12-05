#ifndef CORREDOR_H
#define CORREDOR_H

#include <pthread.h>
#include <semaphore.h>

#define MAX_ROBOS 3

// Sentidos possíveis no corredor
#define LIVRE 0
#define AB 1
#define BA 2

typedef struct {
    int dentro;          // Quantos robôs estão no corredor agora (0 a 3)
    int sentido;         // LIVRE, AB ou BA
    int espera_AB;       // Quantos robôs estão esperando para ir A -> B
    int espera_BA;       // Quantos robôs estão esperando para ir B -> A
    int passaram;        // Conta quantos passaram seguidos (evita fome/starvation)

    pthread_mutex_t trava;    // Garante que só 1 thread mexa nos números por vez
    pthread_cond_t fila_AB;   // Onde os robôs A -> B dormem esperando a vez
    pthread_cond_t fila_BA;   // Onde os robôs B -> A dormem esperando a vez
    sem_t vagas;              // Semáforo com 3 vagas para limitar o corredor
} Corredor;

// Funções para iniciar e limpar o corredor
void iniciarCorredor(Corredor *c);
void limparCorredor(Corredor *c);

// Funções obrigatórias do trabalho
void solicitarAcesso(Corredor *c, int id, int sentido);
void entrarCorredor(Corredor *c, int id, int sentido);
void sairCorredor(Corredor *c, int id);
void liberarAcesso(Corredor *c, int id, int sentido);
void exibirEstado(Corredor *c);

#endif