#include <stdio.h>
#include "corredor.h"


static const char* textoSentido(int sentido) {
    if (sentido == AB) return "A -> B";
    if (sentido == BA) return "B -> A";
    return "LIVRE";
}

//  1 = sim, 0 = esperar)
static int podeEntrar(Corredor *c, int sentido) {
    int oposto_esperando = (sentido == AB) ? c->espera_BA : c->espera_AB;

    if (c->dentro >= MAX_ROBOS) {
        return 0;
    }

    if (c->sentido != LIVRE && c->sentido != sentido) {
        return 0;
    }

    // se já passaram 3 deste lado e há fila no outro, cede a vez
    if (c->sentido == sentido && oposto_esperando > 0 && c->passaram >= MAX_ROBOS) {
        return 0;
    }

    return 1;
}

static void acordarFila(pthread_cond_t *fila, int qtd) {
    for (int i = 0; i < qtd; i++) {
        pthread_cond_signal(fila);
    }
}

void iniciarCorredor(Corredor *c) {
    c->dentro = 0;
    c->sentido = LIVRE;
    c->espera_AB = 0;
    c->espera_BA = 0;
    c->passaram = 0;
    c->total_concluidos = 0;

    for (int i = 0; i < MAX_ROBOS; i++) {
        c->posicoes[i] = 0;
    }

    pthread_mutex_init(&c->trava, NULL);
    pthread_cond_init(&c->fila_AB, NULL);
    pthread_cond_init(&c->fila_BA, NULL);
    sem_init(&c->vagas, 0, MAX_ROBOS);
    sem_init(&c->sem_dados, 0, 1);
}

void limparCorredor(Corredor *c) {
    pthread_mutex_destroy(&c->trava);
    pthread_cond_destroy(&c->fila_AB);
    pthread_cond_destroy(&c->fila_BA);
    sem_destroy(&c->vagas);
    sem_destroy(&c->sem_dados);
}

void exibirEstado(Corredor *c) {
    int ocupadas = 0;

    printf("          [ESTADO] Posições: [");
    for (int i = 0; i < MAX_ROBOS; i++) {
        if (c->posicoes[i] != 0) {
            printf("R%02d", c->posicoes[i]);
            ocupadas++;
        } else {
            printf("---");
        }
        if (i < MAX_ROBOS - 1) {
            printf(" | ");
        }
    }
    printf("] | Ocupação: %d/%d | Concluídos: %d\n",
           ocupadas, MAX_ROBOS, c->total_concluidos);
}

void solicitarAcesso(Corredor *c, int id, int sentido) {
    pthread_mutex_lock(&c->trava);

    printf("[ROBO %02d] Aguardando autorização - %s\n", id, textoSentido(sentido));

    int *minha_fila_qtd = (sentido == AB) ? &c->espera_AB : &c->espera_BA;
    pthread_cond_t *minha_fila = (sentido == AB) ? &c->fila_AB : &c->fila_BA;

    (*minha_fila_qtd)++;

    while (!podeEntrar(c, sentido)) {
        pthread_cond_wait(minha_fila, &c->trava);
    }

    (*minha_fila_qtd)--;

    c->sentido = sentido;
    c->dentro++;
    c->passaram++;

    pthread_mutex_unlock(&c->trava);
}

void entrarCorredor(Corredor *c, int id, int sentido) {
    
    sem_wait(&c->vagas);

    sem_wait(&c->sem_dados);

    for (int i = 0; i < MAX_ROBOS; i++) {
        if (c->posicoes[i] == 0) {
            c->posicoes[i] = id;
            break;
        }
    }

    printf("[ROBO %02d] Entrou no corredor - %s\n", id, textoSentido(sentido));
    exibirEstado(c);

    sem_post(&c->sem_dados);
}

void sairCorredor(Corredor *c, int id) {
   
    sem_wait(&c->sem_dados);

    for (int i = 0; i < MAX_ROBOS; i++) {
        if (c->posicoes[i] == id) {
            c->posicoes[i] = 0;
            break;
        }
    }
    c->total_concluidos++;

    printf("[ROBO %02d] Saiu do corredor\n", id);
    exibirEstado(c);

    sem_post(&c->sem_dados);

    sem_post(&c->vagas);
}

void liberarAcesso(Corredor *c, int id, int sentido) {
    (void) id; 

    pthread_mutex_lock(&c->trava);

    c->dentro--;

    int oposto = (sentido == AB) ? BA : AB;
    int espera_mesmo = (sentido == AB) ? c->espera_AB : c->espera_BA;
    int espera_oposto = (sentido == AB) ? c->espera_BA : c->espera_AB;
    pthread_cond_t *fila_mesmo = (sentido == AB) ? &c->fila_AB : &c->fila_BA;
    pthread_cond_t *fila_oposto = (sentido == AB) ? &c->fila_BA : &c->fila_AB;

    if (c->dentro == 0) {
        printf("\n[SISTEMA] Corredor liberado\n\n");
        c->passaram = 0;

        if (espera_oposto > 0) {
            c->sentido = oposto;
            acordarFila(fila_oposto, MAX_ROBOS);
        } else if (espera_mesmo > 0) {
            c->sentido = sentido;
            acordarFila(fila_mesmo, MAX_ROBOS);
        } else {
            c->sentido = LIVRE;
        }
    } else if (espera_mesmo > 0 && (espera_oposto == 0 || c->passaram < MAX_ROBOS)) {
        // Ainda há robôs dentro, abriu 1 vaga e o limite da rodada não foi excedido
        acordarFila(fila_mesmo, 1);
    }

    pthread_mutex_unlock(&c->trava);
}