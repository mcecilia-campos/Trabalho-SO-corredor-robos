#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include "corredor.h"
#include "robo.h"

int main(int argc, char *argv[]) {
    // Valida se o usuário passou a quantidade de robôs na linha de comando
    if (argc != 2) {
        printf("Uso: %s <quantidade_de_robos>\n", argv[0]);
        return 1;
    }

    int qtd_robos = atoi(argv[1]);
    if (qtd_robos <= 0) {
        printf("A quantidade de robos deve ser maior que zero.\n");
        return 1;
    }

    // Semente para os sorteios aleatórios (sentido e tempos em robo.c)
    srand(time(NULL));

    printf("=========================================\n");
    printf("SISTEMA DE CONTROLE DO CORREDOR\n");
    printf("=========================================\n\n");

    // 1. Inicializa o corredor compartilhado
    Corredor corredor;
    iniciarCorredor(&corredor);

    // 2. Aloca dinamicamente o vetor de threads (suporta 16 até 1024 ou mais)
    pthread_t *threads = malloc(qtd_robos * sizeof(pthread_t));
    if (threads == NULL) {
        perror("Erro ao alocar memoria");
        limparCorredor(&corredor);
        return 1;
    }

    int i;
    // 3. Cria cada robô e dispara sua thread
    for (i = 0; i < qtd_robos; i++) {
        Robo *r = criarRobo(i + 1, &corredor);
        pthread_create(&threads[i], NULL, executarRobo, r);
    }

    // 4. Espera todas as threads terminarem a travessia
    for (i = 0; i < qtd_robos; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("[SISTEMA] Todos os %d robos finalizaram.\n", qtd_robos);

    // 5. Libera memória e destrói mutex, semáforo e variáveis de condição
    free(threads);
    limparCorredor(&corredor);

    return 0;
}