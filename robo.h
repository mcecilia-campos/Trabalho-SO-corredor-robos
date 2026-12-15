#ifndef ROBO_H
#define ROBO_H

#include <pthread.h>
#include "corredor.h"

typedef struct {
    int id;               
    int sentido;          // AB 1 ou BA 2
    unsigned int seed;    // semente propria pra usar rand_r na thread
    Corredor *corredor;   
} Robo;

Robo* criarRobo(int id, Corredor *corredor);
void aguardarEntrada(unsigned int *seed);
void moverRobo(unsigned int *seed);
void finalizarRobo(Robo *r);

void* executarRobo(void *arg);

#endif