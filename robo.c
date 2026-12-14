#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "robo.h"

Robo* criarRobo(int id, Corredor *corredor) {
    Robo *r = (Robo*) malloc(sizeof(Robo));
    if (r == NULL) {
        perror("Erro ao alocar memória para o robô");
        exit(EXIT_FAILURE);
    }

    r->id = id;
    r->corredor = corredor;

    // Gera uma semente única para esta thread (criarRobo roda na thread principal)
    r->seed = (unsigned int) rand();

    // Sorteia o sentido: AB (1) ou BA (2) usando rand_r()
    if (rand_r(&r->seed) % 2 == 0) {
        r->sentido = AB;
    } else {
        r->sentido = BA;
    }

    return r;
}

void aguardarEntrada(unsigned int *seed) {
    // Espera um tempo aleatório entre 100ms e 500ms antes de pedir passagem
    int tempo = (rand_r(seed) % 401 + 100) * 1000;
    usleep((useconds_t) tempo);
}

void moverRobo(unsigned int *seed) {
    // Simula o deslocamento pelo corredor (entre 100ms e 300ms)
    int tempo = (rand_r(seed) % 201 + 100) * 1000;
    usleep((useconds_t) tempo);
}

void finalizarRobo(Robo *r) {
    free(r);
    pthread_exit(NULL);
}

void* executarRobo(void *arg) {
    Robo *r = (Robo*) arg;

    aguardarEntrada(&r->seed);
    solicitarAcesso(r->corredor, r->id, r->sentido);
    entrarCorredor(r->corredor, r->id, r->sentido);
    moverRobo(&r->seed);
    sairCorredor(r->corredor, r->id);
    liberarAcesso(r->corredor, r->id, r->sentido);
    finalizarRobo(r);

    return NULL;
}