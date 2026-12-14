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
    // Variáveis de controle de sentido e filas (protegidas por 'trava')
    int dentro;              // Quantos robôs estão autorizados no corredor (0 a 3)
    int sentido;             // LIVRE, AB ou BA
    int espera_AB;           // Quantos robôs aguardam para ir A -> B
    int espera_BA;           // Quantos robôs aguardam para ir B -> A
    int passaram;            // Quantos passaram seguidos neste sentido (evita starvation)

    // Estrutura compartilhada de ocupação física (protegida por 'sem_dados')
    int posicoes[MAX_ROBOS]; // ID do robô em cada uma das 3 posições (0 = vaga livre)
    int total_concluidos;    // Total de robôs que concluíram a travessia

    // Primitivas de sincronização
    pthread_mutex_t trava;   // Exclusão mútua para controle de sentido e filas
    pthread_cond_t fila_AB;  // Variável de condição para robôs A -> B
    pthread_cond_t fila_BA;  // Variável de condição para robôs B -> A
    sem_t vagas;             // Semáforo contador com 3 vagas físicas do corredor
    sem_t sem_dados;         // Semáforo binário para proteger posicoes[] e total_concluidos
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