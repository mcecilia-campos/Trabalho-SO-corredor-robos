#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "robo.h"

Robo* criarRobo(int id, Corredor *corredor) {
    Robo *r = (Robo*) malloc(sizeof(Robo));
    if (r == NULL) {
        perror("Erro ao alocar memoria para o robo");
        exit(EXIT_FAILURE);
    }

    r->id = id;
    r->corredor = corredor;

    // Sorteia o sentido: 1 (AB) ou 2 (BA)
    if (rand() % 2 == 0) {
        r->sentido = AB;
    } else {
        r->sentido = BA;
    }

    return r;
}

void aguardarEntrada(void) {
    // Espera um tempo aleatorio entre 100ms e 500ms antes de pedir passagem
    int tempo = (rand() % 401 + 100) * 1000;
    usleep(tempo);
}

void moverRobo(void) {
    // Simula o tempo atravessando o corredor (entre 100ms e 300ms)
    int tempo = (rand() % 201 + 100) * 1000;
    usleep(tempo);
}

void finalizarRobo(Robo *r) {
    free(r);
    pthread_exit(NULL);
}

void* executarRobo(void *arg) {
    Robo *r = (Robo*) arg;

    aguardarEntrada();
    solicitarAcesso(r->corredor, r->id, r->sentido);
    moverRobo();
    liberarAcesso(r->corredor, r->id, r->sentido);
    finalizarRobo(r);

    return NULL;
}