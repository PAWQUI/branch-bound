#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <getopt.h>

/* ------------------------------------------------------------------ */
/* Estruturas de Dados                                                */
/* ------------------------------------------------------------------ */

typedef struct {
    int p;   /* número de produtos */
    int c;   /* número de clientes */
    int **o; /* o[i][j]: oferta do cliente j pelo produto i */
} Instancia;

typedef struct {
    int sem_viabilidade; /* -f: desliga cortes por viabilidade */
    int sem_otimalidade; /* -o: desliga cortes por otimalidade */
    int limite_do_prof;  /* -a: usa a função limitante do professor */
} Flags;

/* Estado mutável compartilhado na recursão do B&B */
typedef struct {
    int melhor_valor;
    int *melhor_aloc; /* melhor_aloc[i] = cliente do produto i, ou -1 */
    long long nos;
} EstadoBnB;

/* ------------------------------------------------------------------ */
/* Input                                                              */
/* ------------------------------------------------------------------ */

/* Lê p, c e a matriz de ofertas da entrada padrão */
static Instancia *ler_entrada(void) {
    Instancia *inst = malloc(sizeof(Instancia));
    if (!inst) { perror("malloc"); exit(1); }

    if (scanf("%d %d", &inst->p, &inst->c) != 2) {
        fprintf(stderr, "erro: formato de entrada inválido\n");
        exit(1);
    }

    inst->o = malloc(inst->p * sizeof(int *));
    if (!inst->o) { perror("malloc"); exit(1); }

    for (int i = 0; i < inst->p; i++) {
        inst->o[i] = malloc(inst->c * sizeof(int));
        if (!inst->o[i]) { perror("malloc"); exit(1); }
        for (int j = 0; j < inst->c; j++)
            if (scanf("%d", &inst->o[i][j]) != 1) {
                fprintf(stderr, "erro: formato de entrada inválido\n");
                exit(1);
            }
    }
    return inst;
}

/* Libera a memória da instância */
static void liberar_instancia(Instancia *inst) {
    for (int i = 0; i < inst->p; i++)
        free(inst->o[i]);
    free(inst->o);
    free(inst);
}

/* ------------------------------------------------------------------ */
/* Output                                                             */
/* ------------------------------------------------------------------ */

/* Imprime as alocações aceitas e o valor total */
static void imprimir_solucao(Instancia *inst, EstadoBnB *estado) {
    for (int i = 0; i < inst->p; i++)
        if (estado->melhor_aloc[i] >= 0)
            printf("%d %d\n", i + 1, estado->melhor_aloc[i] + 1);
    printf("%d\n", estado->melhor_valor);
}

/* Imprime número de nós e tempo de execução (sem E/S) no stderr */
static void imprimir_relatorio(EstadoBnB *estado, double tempo) {
    fprintf(stderr, "nos: %lld\n", estado->nos);
    fprintf(stderr, "tempo: %.6f s\n", tempo);
}

/* ------------------------------------------------------------------ */
/* Funções de Bounding                                                */
/* ------------------------------------------------------------------ */

/* B_dada: valor_atual + |produtos_restantes| * max_oferta_global */
static int limite_professor(Instancia *inst, int nivel, int valor, const int *ocupado) {
    int max = 0;
    for (int i = nivel; i < inst->p; i++)
        for (int j = 0; j < inst->c; j++)
            if (!ocupado[j] && inst->o[i][j] > max)
                max = inst->o[i][j];
    return valor + (inst->p - nivel) * max;
}

/* B_matching: valor_atual + soma da melhor oferta por produto restante */
static int limite_matching(Instancia *inst, int nivel, int valor, const int *ocupado) {
    int total = valor;
    for (int i = nivel; i < inst->p; i++) {
        int melhor = 0;
        for (int j = 0; j < inst->c; j++)
            if (!ocupado[j] && inst->o[i][j] > melhor)
                melhor = inst->o[i][j];
        total += melhor;
    }
    return total;
}

/* ------------------------------------------------------------------ */
/* Branch & Bound                                                     */
/* ------------------------------------------------------------------ */

/*
 * Branch & Bound recursivo (DFS).
 * aloc[i] = cliente alocado ao produto i, ou -1.
 * ocupado[j] marca clientes já comprometidos.
 * Ambos são restaurados por backtracking.
 */
static void bb(Instancia *inst, Flags *flags, EstadoBnB *estado,
               int nivel, int valor_atual, int *aloc, int *ocupado) {
    estado->nos++;

    /* folha: todos os produtos foram decididos */
    if (nivel == inst->p) {
        if (valor_atual > estado->melhor_valor) {
            estado->melhor_valor = valor_atual;
            memcpy(estado->melhor_aloc, aloc, inst->p * sizeof(int));
        }
        return;
    }

    /* corte por otimalidade */
    if (!flags->sem_otimalidade) {
        int limite = flags->limite_do_prof
            ? limite_professor(inst, nivel, valor_atual, ocupado)
            : limite_matching(inst, nivel, valor_atual, ocupado);
        if (limite <= estado->melhor_valor)
            return;
    }

    /* ramo: não vender o produto `nivel` */
    aloc[nivel] = -1;
    bb(inst, flags, estado, nivel + 1, valor_atual, aloc, ocupado);

    /* ramo: vender o produto `nivel` para cada cliente disponível */
    for (int j = 0; j < inst->c; j++) {
        if (ocupado[j]) continue;
        /* corte por viabilidade: oferta 0 indica que o cliente não quer o produto */
        if (!flags->sem_viabilidade && inst->o[nivel][j] == 0) continue;

        ocupado[j] = 1;
        aloc[nivel] = j;
        bb(inst, flags, estado, nivel + 1, valor_atual + inst->o[nivel][j], aloc, ocupado);
        ocupado[j] = 0;
    }
    aloc[nivel] = -1;
}

/* ------------------------------------------------------------------ */
/* Main                                                               */
/* ------------------------------------------------------------------ */

int main(int argc, char *argv[]) {
    Flags flags = {0, 0, 0};
    int op;
    while ((op = getopt(argc, argv, "foa")) != -1) {
        switch (op) {
            case 'f': flags.sem_viabilidade = 1; break;
            case 'o': flags.sem_otimalidade = 1; break;
            case 'a': flags.limite_do_prof  = 1; break;
            default:
                fprintf(stderr, "Uso: %s [-f] [-o] [-a]\n", argv[0]);
                return 1;
        }
    }

    Instancia *inst = ler_entrada();

    int *aloc    = malloc(inst->p * sizeof(int));
    int *ocupado = calloc(inst->c, sizeof(int));
    if (!aloc || !ocupado) { perror("malloc"); return 1; }
    for (int i = 0; i < inst->p; i++) aloc[i] = -1;

    EstadoBnB estado = {
        .melhor_valor = 0,
        .melhor_aloc  = malloc(inst->p * sizeof(int)),
        .nos          = 0,
    };
    if (!estado.melhor_aloc) { perror("malloc"); return 1; }
    for (int i = 0; i < inst->p; i++) estado.melhor_aloc[i] = -1;

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    bb(inst, &flags, &estado, 0, 0, aloc, ocupado);

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double tempo = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) * 1e-9;

    imprimir_solucao(inst, &estado);
    imprimir_relatorio(&estado, tempo);

    free(aloc);
    free(ocupado);
    free(estado.melhor_aloc);
    liberar_instancia(inst);
    return 0;
}
