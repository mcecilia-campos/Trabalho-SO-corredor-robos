#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include "corredor.h"
#include "robo.h"

int main(int argc, char *argv[]) {
    // Valida se a quantidade de robôs foi informada na linha de comando
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <quantidade_de_robos>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int qtd_robos = atoi(argv[1]);
    if (qtd_robos <= 0) {
        fprintf(stderr, "Erro: a quantidade de robôs deve ser maior que zero.\n");
        return EXIT_FAILURE;
    }

    // Semente usada apenas na thread principal para gerar sementes individuais em criarRobo()
    srand((unsigned int) time(NULL));

    printf("=========================================\n");
    printf("SISTEMA DE CONTROLE DO CORREDOR\n");
    printf("=========================================\n\n");

    // 1. Inicializa o corredor compartilhado
    Corredor corredor;
    iniciarCorredor(&corredor);

    // 2. Aloca dinamicamente o vetor de threads
    pthread_t *threads = malloc((size_t) qtd_robos * sizeof(pthread_t));
    if (threads == NULL) {
        perror("Erro ao alocar memória para as threads");
        limparCorredor(&corredor);
        return EXIT_FAILURE;
    }

    // 3. Cria os robôs verificando se pthread_create() obteve sucesso
    int criadas = 0;
    int houve_erro = 0;

    for (int i = 0; i < qtd_robos; i++) {
        Robo *r = criarRobo(i + 1, &corredor);
        int erro = pthread_create(&threads[i], NULL, executarRobo, r);

        if (erro != 0) {
            fprintf(stderr, "Erro ao criar thread do robô %d: %s\n", i + 1, strerror(erro));
            free(r); // Libera a struct cuja thread não chegou a iniciar
            houve_erro = 1;
            break;
        }

        criadas++;
    }

    // 4. Aguarda a finalização de todas as threads que foram criadas
    for (int i = 0; i < criadas; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("[SISTEMA] %d de %d robôs finalizaram a travessia.\n", criadas, qtd_robos);

    // 5. Libera memória e destrói mutex, semáforos e variáveis de condição
    free(threads);
    limparCorredor(&corredor);

    return houve_erro ? EXIT_FAILURE : EXIT_SUCCESS;
}