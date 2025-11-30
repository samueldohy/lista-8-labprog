#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define TAM 50

typedef struct {
    int registro;         
    char nome[TAM];       
    int qtd;              
    float custo;          
} Ferramenta;

void inicializarArquivo() {
    FILE *arq = fopen("hardware.dat", "wb");
    if (!arq) {
        printf("Erro ao criar arquivo!\n");
        exit(1);
    }

    Ferramenta vazia = {0, "", 0, 0.0};

    for (int i = 0; i < MAX; i++)
        fwrite(&vazia, sizeof(Ferramenta), 1, arq);

    fclose(arq);
    printf("Arquivo inicializado com sucesso!\n");
}

void inserirFerramenta() {
    FILE *arq = fopen("hardware.dat", "rb+");
    if (!arq) {
        printf("Arquivo inexistente!\n");
        return;
    }

    int pos;
    Ferramenta f;

    printf("Digite o número do registro (0 a 99): ");
    scanf("%d", &pos);
    getchar();

    if (pos < 0 || pos >= MAX) {
        printf("Registro inválido!\n");
        return;
    }

    f.registro = pos;

    printf("Nome da ferramenta: ");
    fgets(f.nome, TAM, stdin);
    f.nome[strcspn(f.nome, "\n")] = '\0';

    printf("Quantidade: ");
    scanf("%d", &f.qtd);

    printf("Custo: ");
    scanf("%f", &f.custo);

    fseek(arq, pos * sizeof(Ferramenta), SEEK_SET);

    fwrite(&f, sizeof(Ferramenta), 1, arq);

    fclose(arq);
    printf("Ferramenta inserida!\n");
}

void listar() {
    FILE *arq = fopen("hardware.dat", "rb");
    if (!arq) {
        printf("Arquivo inexistente!\n");
        return;
    }

    Ferramenta f;

    printf("\nLISTA DE FERRAMENTAS:\n");

    for (int i = 0; i < MAX; i++) {
        fread(&f, sizeof(Ferramenta), 1, arq);

        if (f.qtd > 0) {
            printf("Registro: %d\n", f.registro);
            printf("Nome: %s\n", f.nome);
            printf("Quantidade: %d\n", f.qtd);
            printf("Custo: %.2f\n", f.custo);
            printf("----------------------------------------------\n");
        }
    }
    
    fclose(arq);
}

void excluir() {
    FILE *arq = fopen("hardware.dat", "rb+");
    if (!arq) {
        printf("Arquivo inexistente!\n");
        return;
    }

    int pos;
    printf("Digite o número do registro a excluir: ");
    scanf("%d", &pos);

    if (pos < 0 || pos >= MAX) {
        printf("Registro inválido!\n");
        return;
    }

    Ferramenta vazia = {0, "", 0, 0.0};

    fseek(arq, pos * sizeof(Ferramenta), SEEK_SET);
    fwrite(&vazia, sizeof(Ferramenta), 1, arq);

    fclose(arq);
    printf("Registro excluído!\n");
}

void atualizar() {
    FILE *arq = fopen("hardware.dat", "rb+");
    if (!arq) {
        printf("Arquivo inexistente!\n");
        return;
    }

    int pos;
    Ferramenta f;

    printf("Número do registro a atualizar: ");
    scanf("%d", &pos);
    getchar();

    if (pos < 0 || pos >= MAX) {
        printf("Registro inválido!\n");
        return;
    }

    fseek(arq, pos * sizeof(Ferramenta), SEEK_SET);
    fread(&f, sizeof(Ferramenta), 1, arq);

    if (f.qtd == 0) {
        printf("Registro vazio!\n");
        fclose(arq);
        return;
    }

    printf("Novo nome: ");
    fgets(f.nome, TAM, stdin);
    f.nome[strcspn(f.nome, "\n")] = '\0';

    printf("Nova quantidade: ");
    scanf("%d", &f.qtd);

    printf("Novo custo: ");
    scanf("%f", &f.custo);

    fseek(arq, pos * sizeof(Ferramenta), SEEK_SET);
    fwrite(&f, sizeof(Ferramenta), 1, arq);

    fclose(arq);
    printf("Registro atualizado!\n");
}

int main() {
    int opcao;

    do {
        printf("\n---- MENU ----\n");
        printf("1. Inicializar arquivo\n");
        printf("2. Inserir ferramenta\n");
        printf("3. Listar ferramentas\n");
        printf("4. Excluir ferramenta\n");
        printf("5. Atualizar ferramenta\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1: inicializarArquivo(); break;
            case 2: inserirFerramenta(); break;
            case 3: listar(); break;
            case 4: excluir(); break;
            case 5: atualizar(); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }
    } while (opcao != 0);

    return 0;
}
