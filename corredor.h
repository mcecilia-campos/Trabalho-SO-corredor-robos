#ifndef CORREDOR_H
#define CORREDOR_H

#include <pthread.h>
#include <semaphore.h>

#define MAX_ROBOS 3


#define LIVRE 0
#define AB 1
#define BA 2

typedef struct {

    int dentro;       // 0 a 3
    int sentido;            
    int espera_AB;           
    int espera_BA;           
    int passaram;    // quantos passaram seguidos no mesmo sentido

   
    int posicoes[MAX_ROBOS]; // 0 = livre, >0 = id do robo
    int total_concluidos;    

   
    pthread_mutex_t trava;   
    pthread_cond_t fila_AB;  
    pthread_cond_t fila_BA;  
    sem_t vagas;             
    sem_t sem_dados;         
} Corredor;


void iniciarCorredor(Corredor *c);
void limparCorredor(Corredor *c);


void solicitarAcesso(Corredor *c, int id, int sentido);
void entrarCorredor(Corredor *c, int id, int sentido);
void sairCorredor(Corredor *c, int id);
void liberarAcesso(Corredor *c, int id, int sentido);
void exibirEstado(Corredor *c);

#endif