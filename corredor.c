#include <stdio.h>
#include "corredor.h"

// Converte o número do sentido em texto para imprimir na tela
static const char* textoSentido(int sentido) {
    if (sentido == AB) return "A -> B";
    if (sentido == BA) return "B -> A";
    return "LIVRE";
}

// Verifica se um robô pode entrar agora (retorna 1 se sim, 0 se deve esperar)
static int podeEntrar(Corredor *c, int sentido) {
    int oposto_esperando = (sentido == AB) ? c->espera_BA : c->espera_AB;

    // 1. Corredor cheio (máximo de 3 robôs)
    if (c->dentro >= MAX_ROBOS) {
        return 0;
    }

    // 2. Corredor ocupado no sentido contrário
    if (c->sentido != LIVRE && c->sentido != sentido) {
        return 0;
    }

    // 3. Regra de justiça: se já passaram 3 deste lado e há fila no outro, cede a vez
    if (c->sentido == sentido && oposto_esperando > 0 && c->passaram >= MAX_ROBOS) {
        return 0;
    }

    return 1;
}

// Acorda até 'qtd' robôs que estão dormindo na fila escolhida
static void acordarFila(pthread_cond_t *fila, int qtd) {
    int i;
    for (i = 0; i < qtd; i++) {
        pthread_cond_signal(fila);
    }
}

void iniciarCorredor(Corredor *c) {
    c->dentro = 0;
    c->sentido = LIVRE;
    c->espera_AB = 0;
    c->espera_BA = 0;
    c->passaram = 0;

    pthread_mutex_init(&c->trava, NULL);
    pthread_cond_init(&c->fila_AB, NULL);
    pthread_cond_init(&c->fila_BA, NULL);
    sem_init(&c->vagas, 0, MAX_ROBOS);
}

void limparCorredor(Corredor *c) {
    pthread_mutex_destroy(&c->trava);
    pthread_cond_destroy(&c->fila_AB);
    pthread_cond_destroy(&c->fila_BA);
    sem_destroy(&c->vagas);
}

void exibirEstado(Corredor *c) {
    printf("          [ESTADO] Sentido: %s | Ocupacao: %d/%d | Fila A->B: %d | Fila B->A: %d\n",
           textoSentido(c->sentido), c->dentro, MAX_ROBOS, c->espera_AB, c->espera_BA);
}

void solicitarAcesso(Corredor *c, int id, int sentido) {
    pthread_mutex_lock(&c->trava);

    printf("[ROBO %02d] Aguardando autorizacao - %s\n", id, textoSentido(sentido));

    // Escolhe a fila e o contador correspondentes ao sentido do robô
    int *minha_fila_qtd = (sentido == AB) ? &c->espera_AB : &c->espera_BA;
    pthread_cond_t *minha_fila = (sentido == AB) ? &c->fila_AB : &c->fila_BA;

    (*minha_fila_qtd)++;

    // Enquanto não puder entrar, dorme na fila liberando o mutex
    while (!podeEntrar(c, sentido)) {
        pthread_cond_wait(minha_fila, &c->trava);
    }

    (*minha_fila_qtd)--;

    entrarCorredor(c, id, sentido);

    pthread_mutex_unlock(&c->trava);
}

void entrarCorredor(Corredor *c, int id, int sentido) {
    sem_wait(&c->vagas); // Ocupa 1 das 3 vagas do semáforo

    c->sentido = sentido;
    c->dentro++;
    c->passaram++;

    printf("[ROBO %02d] Entrou no corredor - %s\n", id, textoSentido(sentido));
    exibirEstado(c);
}

void sairCorredor(Corredor *c, int id) {
    c->dentro--;
    sem_post(&c->vagas); // Devolve 1 vaga ao semáforo

    printf("[ROBO %02d] Saiu do corredor\n", id);
    exibirEstado(c);
}

void liberarAcesso(Corredor *c, int id, int sentido) {
    pthread_mutex_lock(&c->trava);

    sairCorredor(c, id);

    // Identifica quem é o mesmo lado e quem é o lado oposto
    int oposto = (sentido == AB) ? BA : AB;
    int espera_mesmo = (sentido == AB) ? c->espera_AB : c->espera_BA;
    int espera_oposto = (sentido == AB) ? c->espera_BA : c->espera_AB;
    pthread_cond_t *fila_mesmo = (sentido == AB) ? &c->fila_AB : &c->fila_BA;
    pthread_cond_t *fila_oposto = (sentido == AB) ? &c->fila_BA : &c->fila_AB;

    if (c->dentro == 0) {
        // Último robô saiu: corredor ficou vazio
        printf("\n[SISTEMA] Corredor liberado\n\n");
        c->passaram = 0;

        if (espera_oposto > 0) {
            // Prioridade ao sentido oposto para evitar starvation
            c->sentido = oposto;
            acordarFila(fila_oposto, MAX_ROBOS);
        } else if (espera_mesmo > 0) {
            // Ninguém no lado oposto: continua no mesmo sentido
            c->sentido = sentido;
            acordarFila(fila_mesmo, MAX_ROBOS);
        } else {
            // Ninguém esperando: corredor fica livre
            c->sentido = LIVRE;
        }
    } else if (espera_mesmo > 0 && (espera_oposto == 0 || c->passaram < MAX_ROBOS)) {
        // Ainda há robôs dentro, mas abriu 1 vaga e ainda pode passar gente deste lado
        acordarFila(fila_mesmo, 1);
    }

    pthread_mutex_unlock(&c->trava);
}