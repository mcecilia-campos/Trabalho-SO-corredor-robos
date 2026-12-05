#ifndef ROBO_H
#define ROBO_H

#include <pthread.h>
#include "corredor.h"

typedef struct {
    int id;               // Número do robô (1, 2, 3...)
    int sentido;          // AB (1) ou BA (2)
    Corredor *corredor;   // Acesso ao corredor compartilhado
} Robo;

// Funções obrigatórias do robô
Robo* criarRobo(int id, Corredor *corredor);
void aguardarEntrada(void);
void moverRobo(void);
void finalizarRobo(Robo *r);

// Função que a thread vai rodar
void* executarRobo(void *arg);

#endif