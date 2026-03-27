#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_ALUNOS 100
#define MAX_DISC 5
#define TAM_NOME 100
#define TAM_DISC 50
#define TAM_TURMA 10

typedef struct {
    char nome[TAM_DISC];
    char turma[TAM_TURMA];
} Disciplina;

typedef struct {
    char nome[TAM_NOME];
    int matricula;
    int qtdDisciplinas;
    Disciplina disciplinas[MAX_DISC];
} Aluno;

typedef struct {
    Aluno dado;
    int prox;
} No;

typedef struct {
    No alunos[MAX_ALUNOS];
    int inicio;
    int livre;
    int qtd;
} Lista;

/*FUNÇÕES BÁSICAS*/

void iniciarLista(Lista *L) {
    int i;
    L->inicio = -1;
    L->livre = 0;
    L->qtd = 0;

    for (i = 0; i < MAX_ALUNOS - 1; i++) {
        L->alunos[i].prox = i + 1;
    }
    L->alunos[MAX_ALUNOS - 1].prox = -1;
}

int listaCheia(Lista *L) {
    return L->livre == -1;
}

int listaVazia(Lista *L) {
    return L->inicio == -1;
}

int alocarNo(Lista *L) {
    int pos;

    if (listaCheia(L)) {
        return -1;
    }

    pos = L->livre;
    L->livre = L->alunos[pos].prox;
    return pos;
}

void liberarNo(Lista *L, int pos) {
    L->alunos[pos].prox = L->livre;
    L->livre = pos;
}

int compararNomes(const char *a, const char *b) {
    return strcmp(a, b);
}

/*CADASTRO*/

void lerAluno(Aluno *a) {
    int i;

    printf("Nome do aluno: ");
    getchar();
    fgets(a->nome, TAM_NOME, stdin);
    a->nome[strcspn(a->nome, "\n")] = '\0';

    printf("Matricula: ");
    scanf("%d", &a->matricula);

    do {
        printf("Quantidade de disciplinas (max %d): ", MAX_DISC);
        scanf("%d", &a->qtdDisciplinas);
    } while (a->qtdDisciplinas < 1 || a->qtdDisciplinas > MAX_DISC);

    for (i = 0; i < a->qtdDisciplinas; i++) {
        printf("Nome da disciplina %d: ", i + 1);
        getchar();
        fgets(a->disciplinas[i].nome, TAM_DISC, stdin);
        a->disciplinas[i].nome[strcspn(a->disciplinas[i].nome, "\n")] = '\0';

        printf("Turma da disciplina %d (ex: A, B, C): ", i + 1);
        fgets(a->disciplinas[i].turma, TAM_TURMA, stdin);
        a->disciplinas[i].turma[strcspn(a->disciplinas[i].turma, "\n")] = '\0';
    }
}

/*INSERÇÃO*/

void inserirOrdenadoMatricula(Lista *L, Aluno a) {
    int novo, ant, atual;

    novo = alocarNo(L);
    if (novo == -1) {
        printf("\nLista cheia! Nao foi possivel inserir.\n");
        return;
    }

    L->alunos[novo].dado = a;
    L->alunos[novo].prox = -1;

    if (listaVazia(L) || a.matricula < L->alunos[L->inicio].dado.matricula) {
        L->alunos[novo].prox = L->inicio;
        L->inicio = novo;
    } else {
        ant = L->inicio;
        atual = L->alunos[L->inicio].prox;

        while (atual != -1 && L->alunos[atual].dado.matricula < a.matricula) {
            ant = atual;
            atual = L->alunos[atual].prox;
        }

        L->alunos[novo].prox = atual;
        L->alunos[ant].prox = novo;
    }

    L->qtd++;
    printf("\nAluno inserido com sucesso!\n");
}

/*IMPRESSÃO*/

void imprimirAluno(Aluno a) {
    int i;

    printf("\nNome: %s\n", a.nome);
    printf("Matricula: %d\n", a.matricula);
    printf("Disciplinas:\n");

    for (i = 0; i < a.qtdDisciplinas; i++) {
        printf("  - %s (Turma %s)\n", a.disciplinas[i].nome, a.disciplinas[i].turma);
    }
}

void imprimirTodos(Lista *L) {
    int atual;

    if (listaVazia(L)) {
        printf("\nLista vazia!\n");
        return;
    }

    atual = L->inicio;
    while (atual != -1) {
        imprimirAluno(L->alunos[atual].dado);
        atual = L->alunos[atual].prox;
    }
}

void imprimirPorDisciplinaETurma(Lista *L, char disciplina[], char turma[]) {
    int atual, i, achou = 0;

    if (listaVazia(L)) {
        printf("\nLista vazia!\n");
        return;
    }

    atual = L->inicio;
    while (atual != -1) {
        for (i = 0; i < L->alunos[atual].dado.qtdDisciplinas; i++) {
            if (strcmp(L->alunos[atual].dado.disciplinas[i].nome, disciplina) == 0 &&
                strcmp(L->alunos[atual].dado.disciplinas[i].turma, turma) == 0) {
                printf("\nNome: %s\n", L->alunos[atual].dado.nome);
                printf("Matricula: %d\n", L->alunos[atual].dado.matricula);
                achou = 1;
                break;
            }
        }
        atual = L->alunos[atual].prox;
    }

    if (!achou) {
        printf("\nNenhum aluno encontrado nessa disciplina/turma.\n");
    }
}

void buscarPorDisciplina(Lista *L, char disciplina[]) {
    int atual, i, achou = 0;

    if (listaVazia(L)) {
        printf("\nLista vazia!\n");
        return;
    }

    atual = L->inicio;
    while (atual != -1) {
        for (i = 0; i < L->alunos[atual].dado.qtdDisciplinas; i++) {
            if (strcmp(L->alunos[atual].dado.disciplinas[i].nome, disciplina) == 0) {
                printf("\nNome: %s\n", L->alunos[atual].dado.nome);
                printf("Matricula: %d\n", L->alunos[atual].dado.matricula);
                printf("Turma: %s\n", L->alunos[atual].dado.disciplinas[i].turma);
                achou = 1;
            }
        }
        atual = L->alunos[atual].prox;
    }

    if (!achou) {
        printf("\nNenhum aluno encontrado nessa disciplina.\n");
    }
}

/*BUSCAS*/

void buscarAlunoPorMatricula(Lista *L, int matricula) {
    int atual;

    atual = L->inicio;
    while (atual != -1) {
        if (L->alunos[atual].dado.matricula == matricula) {
            imprimirAluno(L->alunos[atual].dado);
            return;
        }
        atual = L->alunos[atual].prox;
    }

    printf("\nAluno nao encontrado.\n");
}

void buscarAlunoPorNome(Lista *L, char nome[]) {
    int atual;

    atual = L->inicio;
    while (atual != -1) {
        if (strcmp(L->alunos[atual].dado.nome, nome) == 0) {
            imprimirAluno(L->alunos[atual].dado);
            return;
        }
        atual = L->alunos[atual].prox;
    }

    printf("\nAluno nao encontrado.\n");
}

/*MENU*/

int main() {
    setlocale(LC_ALL, "");

    Lista L;
    Aluno a;
    int opcao;
    int matricula;
    char nome[TAM_NOME];
    char disciplina[TAM_DISC];
    char turma[TAM_TURMA];

    iniciarLista(&L);

    do {
        printf("\n=========== MENU ===========\n");
        printf("1 - Inserir aluno\n");
        printf("2 - Imprimir todos os alunos\n");
        printf("3 - Buscar alunos por disciplina\n");
        printf("4 - Imprimir alunos por disciplina e turma\n");
        printf("5 - Buscar aluno por matricula\n");
        printf("6 - Buscar aluno por nome\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                lerAluno(&a);
                inserirOrdenadoMatricula(&L, a);
                break;

            case 2:
                imprimirTodos(&L);
                break;

            case 3:
                printf("Digite o nome da disciplina: ");
                getchar();
                fgets(disciplina, TAM_DISC, stdin);
                disciplina[strcspn(disciplina, "\n")] = '\0';
                buscarPorDisciplina(&L, disciplina);
                break;

            case 4:
                printf("Digite o nome da disciplina: ");
                getchar();
                fgets(disciplina, TAM_DISC, stdin);
                disciplina[strcspn(disciplina, "\n")] = '\0';

                printf("Digite a turma: ");
                fgets(turma, TAM_TURMA, stdin);
                turma[strcspn(turma, "\n")] = '\0';

                imprimirPorDisciplinaETurma(&L, disciplina, turma);
                break;

            case 5:
                printf("Digite a matricula: ");
                scanf("%d", &matricula);
                buscarAlunoPorMatricula(&L, matricula);
                break;

            case 6:
                printf("Digite o nome do aluno: ");
                getchar();
                fgets(nome, TAM_NOME, stdin);
                nome[strcspn(nome, "\n")] = '\0';
                buscarAlunoPorNome(&L, nome);
                break;

            case 0:
                printf("\nSaindo...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;

    #include <stdio.h>

    int main() {
        return 0;
    }
}