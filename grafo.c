#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <float.h>

#define MAX_NOME 50
#define MAX_ESTACOES 100
#define INF FLT_MAX


// Matriz de adjacencia

int matrizAdj[MAX_ESTACOES][MAX_ESTACOES];
int totalEstacoes = 0;

// Estruturas

typedef struct Estacao Estacao;

typedef struct Conexao {
    Estacao *destino;
    float km;
    struct Conexao *prox;
} Conexao;

struct Estacao {
    char nome[MAX_NOME];
    int id;                 // indice pra usar na matriz de adjacencia
    Conexao *listaCon;
    Estacao *prox;
};

Estacao *inicio = NULL;


Estacao* buscarEstacao(char nome[]) {
    Estacao *aux = inicio;
    while (aux != NULL) {
        if (strcmp(aux->nome, nome) == 0) // se os nomes forem iguais ele retorna 0, entao ele verifica aqui se o retorno é == 0
            return aux;
        aux = aux->prox;
    }
    return NULL;
}

Estacao* inserirEstacao(char nome[]) {
    Estacao *achou = buscarEstacao(nome);
    if (achou != NULL) return achou;

    Estacao *nova = malloc(sizeof(Estacao));
    strcpy(nova->nome, nome);
    nova->listaCon = NULL;
    nova->prox = NULL;
    nova->id = totalEstacoes++; // incrementa o total de estacoes e ja atribui a nova->id 

    // aquie ordena alfabeticamente
    if (inicio == NULL || strcmp(nome, inicio->nome) < 0) { //ve se i nome é menor que o inicio->nome
        nova->prox = inicio;
        inicio = nova;
        return nova;
    }

    //se inicio nao for nulo ou se inicio-> é maior que nome
    Estacao *ant = inicio;
    Estacao *aux = inicio->prox;

    while (aux != NULL && strcmp(nome, aux->nome) > 0) {
        ant = aux;
        aux = aux->prox;
    }

    ant->prox = nova;
    nova->prox = aux;

    return nova;
}

void adicionarConexao(Estacao *orig, Estacao *dest, float km) {
    // verifica se ja existe conexao
    Conexao *conexao = orig->listaCon; // pega a lista de conexoes da estacao de origem
    while (conexao != NULL) {
        if (conexao->destino == dest) {
            // se ja existir, so atualiza
            conexao->km = km;
            return;
        }
        conexao = conexao->prox;
    }

    // se nao existir, cria nova
    Conexao *nova = malloc(sizeof(Conexao));
    nova->destino = dest;
    nova->km = km;
    nova->prox = orig->listaCon;
    orig->listaCon = nova;
}


void conectar(char a[], char b[], float km) {
    Estacao *A = inserirEstacao(a);
    Estacao *B = inserirEstacao(b);

    adicionarConexao(A, B, km);
    adicionarConexao(B, A, km);

    // atualiza matriz, ele usa os ids para achar as estacoes 
    matrizAdj[A->id][B->id] = 1;
    matrizAdj[B->id][A->id] = 1;

    printf("Conexao criada: %s <-> %s (%.1f km)\n", a, b, km);
}

void listarConexoes() {
    char nome[MAX_NOME];
    printf("Estacao: ");
    scanf(" %[^\n]", nome);

    Estacao *estacao = buscarEstacao(nome);
    if (estacao == NULL) {
        printf("Estacao nao encontrada.\n");
        return;
    }

    int count = 0;
    Conexao *conexao = estacao->listaCon;

    while (conexao != NULL) {
        count++;
        conexao = conexao->prox;
    }

    if (count == 0) {
        printf("Sem conexoes.\n");
        return;
    }

    Conexao *vet[count];
    conexao = estacao->listaCon;
    for (int i = 0; i < count; i++) {
        vet[i] = conexao;
        conexao = conexao->prox;
    }

    // insertion sort para ordernar por km
    for (int i = 1; i < count; i++) {
        Conexao *key = vet[i];
        int j = i - 1;

        while (j >= 0 && vet[j]->km > key->km) {
            vet[j + 1] = vet[j];
            j--;
        }

        vet[j + 1] = key;
    }

    printf("\nConexoes de %s):\n", estacao->nome);
    for (int i = 0; i < count; i++) {
        printf("%s -> %s (%.1f km)\n",
            estacao->nome, vet[i]->destino->nome, vet[i]->km);
    }
}

void distanciaEntre() {
    char A[MAX_NOME], B[MAX_NOME];
    printf("Primeira estacao: ");
    scanf(" %[^\n]", A);
    printf("Segunda estacao: ");
    scanf(" %[^\n]", B);

    Estacao *orig = buscarEstacao(A);
    if (orig == NULL) {
        printf("Estacao nao encontrada.\n");
        return;
    }

    Conexao *conexao = orig->listaCon;
    while (conexao != NULL) {
        if (strcmp(conexao->destino->nome, B) == 0) {
            printf("Distancia direta: %.1f km\n", conexao->km);
            return;
        }
        conexao = conexao->prox;
    }

    printf("Nao existe conexao direta.\n");
}

void mostrarTotalConexoes() {
    printf("\nGTotal de conexoes:\n");

    Estacao *estacao = inicio;
    while (estacao != NULL) {
        int cont = 0;

        Conexao *conexao = estacao->listaCon;
        while (conexao != NULL) {
            cont++;
            conexao = conexao->prox;
        }

        printf("%s -> %d conexoes\n", estacao->nome, cont);
        estacao = estacao->prox;
    }
}

//------------------------------------------------------
// MATRIZ DE ADJACÊNCIA (0/1)
//------------------------------------------------------

void imprimirMatriz() {
    int n = totalEstacoes;

    if (n == 0) {
        printf("Nenhuma estacao cadastrada.\n");
        return;
    }

    // vetor com ponteiros
    Estacao *vet[n];
    Estacao *aux = inicio;
    for (int i = 0; i < n; i++) {
        vet[i] = aux;
        aux = aux->prox;
    }

    printf("\nMatriz de adjacencia:\n\n");

    // cabecalho
    printf("%15s", "");
    for (int i = 0; i < n; i++)
        printf("%15s", vet[i]->nome);
    printf("\n");

    // linhas
    for (int i = 0; i < n; i++) {
        printf("%15s", vet[i]->nome);

        for (int j = 0; j < n; j++) {
            int ligado = 0; // se possui conexao

            Conexao *conexao = vet[i]->listaCon;
            while (conexao != NULL) {
                if (conexao->destino == vet[j]) {
                    ligado = 1;
                    break;
                }
                conexao = conexao->prox;
            }

            printf("%15d", ligado);
        }
        printf("\n");
    }
}


void menorCaminhoDijkstra() {
    char nomeOrigem[MAX_NOME], nomeDestino[MAX_NOME];

    printf("Estacao de origem: ");
    scanf(" %[^\n]", nomeOrigem);

    printf("Estacao de destino: ");
    scanf(" %[^\n]", nomeDestino);

    Estacao *origemPtr = buscarEstacao(nomeOrigem);
    Estacao *destinoPtr = buscarEstacao(nomeDestino);

    if (origemPtr == NULL || destinoPtr == NULL) {
        printf("Estacao nao encontrada.\n");
        return;
    }

    int n = totalEstacoes;

    // Se o grafo estiver vazio ou tiver apenas uma estação
    if (n == 0 || origemPtr == destinoPtr) {
        if (origemPtr == destinoPtr) printf("Menor distancia: 0.0 km\nCaminho: %s\n", nomeOrigem);
        else printf("Nao existe caminho.\n");
        return;
    }
    
    // Vetor para acessar estacoes pela posição (ID)
    Estacao *estacoes[n];
    Estacao *aux = inicio;
    while (aux != NULL) {
        estacoes[aux->id] = aux;
        aux = aux->prox;
    }

    int origemID  = origemPtr->id;
    int destinoID = destinoPtr->id;

    float distancia[n];
    bool visitado[n];
    int anterior[n];

    for (int i = 0; i < n; i++) {
        distancia[i] = INF;
        visitado[i] = false;
        anterior[i] = -1;
    }

    distancia[origemID] = 0;

    // Algoritmo de Dijkstra
    for (int passo = 0; passo < n; passo++) {
        float menorDist = INF;
        int u = -1; // Vértice a ser visitado

        // Encontra o nó não visitado com a menor distância (O(V) por passo)
        for (int i = 0; i < n; i++) {
            if (!visitado[i] && distancia[i] < menorDist) {
                menorDist = distancia[i];
                u = i;
            }
        }

        if (u == -1) break; // Todos os nós alcançáveis foram visitados

        // Se a menor distância for INF, os nós restantes são inalcançáveis
        if (menorDist == INF) break;
        
        visitado[u] = true;

        // Se o destino foi visitado, podemos parar
        if (u == destinoID) break;

        // Relaxar arestas adjacentes a u
        Estacao *estacao_u = estacoes[u];
        Conexao *con = estacao_u->listaCon;
        
        while (con != NULL) {
            int v = con->destino->id;
            float peso_uv = con->km;
            float novaDist = distancia[u] + peso_uv;

            // Relaxamento: atualiza a distância se um caminho mais curto for encontrado
            if (!visitado[v] && novaDist < distancia[v]) {
                distancia[v] = novaDist;
                anterior[v] = u;
            }

            con = con->prox;
        }
    }

    // Saída de Resultados
    if (distancia[destinoID] == INF) {
        printf("Nao existe caminho entre %s e %s.\n", nomeOrigem, nomeDestino);
        return;
    }

    printf("\nMenor distancia: %.1f km\n", distancia[destinoID]);

    // Reconstrução do caminho
    int caminho[n];
    int tam = 0;

    int atual = destinoID;
    while (atual != -1) {
        caminho[tam++] = atual;
        atual = anterior[atual];
    }

    printf("Caminho: ");
    for (int i = tam - 1; i >= 0; i--) {
        printf("%s", estacoes[caminho[i]]->nome);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}

int menu() {
    printf("\n  .-------------------------.");
    printf("\n| 1) Inserir conexao         |");
    printf("\n| 2) Listar conexoes         |");
    printf("\n| 3) Distancia direta        |");
    printf("\n| 4) Mostrar total conexoes  |");
    printf("\n| 5) Matriz de adjacencia    |");
    printf("\n| 6) Menor caminho (Dijkstra)|");
    printf("\n| 0) Sair                    |");
    printf("\n  *-------------------------*\n");

    int op;
    printf("Opcao: ");
    scanf("%d", &op);
    return op;
}


int main() {

    // se o txt nao funfar
    conectar("Aurora", "DomPedro", 4);
    conectar("Aurora", "Pinheiros", 2);
    conectar("Aurora", "Forum", 3);
    conectar("DomPedro", "Rochedo", 6);
    conectar("Pinheiros", "Rochedo", 8);
    conectar("Pinheiros", "Matriz", 1);
    conectar("Rochedo", "Forum", 5);
    conectar("Forum", "Matriz", 3);

    int op;
    char A[MAX_NOME], B[MAX_NOME];
    float km;

    do {
        op = menu();

        switch (op) {
            case 1:
                printf("Primeira estacao: ");
                scanf(" %[^\n]", A);
                printf("Segunda estacao: ");
                scanf(" %[^\n]", B);
                printf("Distancia: ");
                scanf("%f", &km);
                conectar(A, B, km);
                break;

            case 2:
                listarConexoes();
                break;

            case 3:
                distanciaEntre();
                break;

            case 4:
                mostrarTotalConexoes();
                break;

            case 5:
                imprimirMatriz();
                break;

            case 6:
                menorCaminhoDijkstra();
                break;

            case 0:
                printf("TCHAU :) \n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (op != 0);

    return 0;
}
