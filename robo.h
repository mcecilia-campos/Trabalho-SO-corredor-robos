#ifndef ROBO_H
#define ROBO_H

#include <pthread.h>
#include "corredor.h"

typedef struct {
    int id;               // Número do robô (1, 2, 3...)
    int sentido;          // AB (1) ou BA (2)
    unsigned int seed;    // Semente própria da thread (uso thread-safe com rand_r)
    Corredor *corredor;   // Acesso ao corredor compartilhado
} Robo;

// Funções obrigatórias do robô
Robo* criarRobo(int id, Corredor *corredor);
void aguardarEntrada(unsigned int *seed);
void moverRobo(unsigned int *seed);
void finalizarRobo(Robo *r);

// Função executada por cada thread
void* executarRobo(void *arg);

#endif