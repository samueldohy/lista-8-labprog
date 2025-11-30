#include <stdio.h>
#include <stdlib.h>

#define TAM 50

typedef struct {
    char nome[TAM];
    int idade;
    char email[TAM];
} Usuario;

int main() {
    FILE *arq;
    int n;

    printf("Quantos usuarios deseja cadastrar? ");
    scanf("%d", &n);
    getchar(); 

    Usuario *users = (Usuario *) malloc(n * sizeof(Usuario));

    if (users == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Usuario %d ---\n", i+1);

        printf("Nome: ");
        fgets(users[i].nome, TAM, stdin);

        printf("Idade: ");
        scanf("%d", &users[i].idade);
        getchar();

        printf("Email: ");
        fgets(users[i].email, TAM, stdin);
    }

    arq = fopen("usuarios.csv", "w");
    if (arq == NULL) {
        printf("Erro ao abrir arquivo!\n");
        free(users);
        return 1;
    }

    fprintf(arq, "nome,idade,email\n");

    for (int i = 0; i < n; i++) {
        fprintf(arq, "%s,%d,%s",
                users[i].nome,
                users[i].idade,
                users[i].email);
    }

    fclose(arq);
    free(users);

    printf("\nDados gravados em usuarios.csv com sucesso!\n");

    return 0;
}
