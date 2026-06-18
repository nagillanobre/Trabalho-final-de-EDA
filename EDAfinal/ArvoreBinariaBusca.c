#include<stdio.h>
#include<stdlib.h>

//Estrutura do nó da árvore
typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

//Essa função será usada dentro da inserirABB() sempre que a árvore estiver vazia ou quando chegar ao ponto correto de inserção.
No* criarNoABB(int valor) {
    No *novo = (No*) malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro ao alocar memoria.\n");
        exit(1);
    }

    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

//A função insere na árvore obedecendo o criterio de inserção em uma ABB, onde os nos menores devem ser inseridos a esquerda e os maiores a direita, onde primeiro ele tenta inserir um nó na raiz caso ela não exista ainda, caso já exista passara para os casos condicionais, caso novo valor que será inserido for menor que o valor da raiz, o novo valor será inserido no raiz->esq daquele nó e o contrario para o caso o valor inserido for maior que o valor do nó raiz, a raiz por sua vez não será fixa no quesito de comparações, pois a raiz de um nó que esta em um segundo nivel será algum nó do primeiro nivel da árvore não o nó raiz do nivel 0, a raiz do 3 é o 5 e a raiz do 6 é o 7
//    5
//   / \ 
//  3   7
// /   / \ 
//2   6   8

No* inserirABB(No *raiz, int valor) {
    if (raiz == NULL) {
        return criarNoABB(valor);
    }

    if (valor < raiz->valor) {
        raiz->esq = inserirABB(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = inserirABB(raiz->dir, valor);
    } else {
        printf("Valor %d ja existe na arvore.\n", valor);
    }

    return raiz;
}

//Na função buscarABB() ela vai buscar os nos percorrendo a arvore dessa maneira, começando pelo nó raiz, se não existe nó raiz ele retorna Null, caso exista ele retorna o valor do nó raiz, a raiz nesse contexto esta mais voltada para a ideia de nó atual onde o "olho" da função esta voltado no momento, nesse caso a raiz podendo ser ate um nó folha, nesse contexto de busca, então caso o valor buscado seja menor que o valor do no raiz atual ele chamara recursivamente a função de buscaABB, passando o endereço de memoria contendo o nó esquerdo, onde o valor de raiz->esq se tornara a raiz atual, e caso o valor seja maior que a raiz ele passara o nó da direita caso ele exista, assim a raiz se tornando agora o raiz->dir, caso o valor seja encontrado ele retornara o ponteiro do nó encontrado, se o valor buscado não existir ele retorna o Null como resposta
//Vou ver se tem alguma parte relacionado ao retorno da raiz buscada não ser encontrado, como ele deve ser mostrado caso ocorra uma busca falha
No* buscarABB(No *raiz, int valor) {
    if (raiz == NULL) {
        return NULL;
    }

    if (raiz->valor == valor) {
        return raiz;
    }

    if (valor < raiz->valor) {
        return buscarABB(raiz->esq, valor);
    } else {
        return buscarABB(raiz->dir, valor);
    }
}

//O pre-ordem se baseia no conceito de organização da ordenação dos elementos da arvore da seguinte maneira, primeiro a raiz depois os nós da esquerda e então os nós da direita 

void preOrdem(No *raiz) {
    if (raiz != NULL) {
        printf("%d ", raiz->valor);
        preOrdem(raiz->esq);
        preOrdem(raiz->dir);
    }
}

//O in-ordem então ele faz a listagem dos elementos da árvore de maneira sequencial de acordo com o tamanho dos valores dos nós, mostrando os valores dos nós de forma crescente

void emOrdem(No *raiz) {
    if (raiz != NULL) {
        emOrdem(raiz->esq);
        printf("%d ", raiz->valor);
        emOrdem(raiz->dir);
    }
}

//Para o Pos-ordem vira primeiro a listagem dos elementos da ABB ramificados da parte esquerda, depois da parte direita e então a raiz

void posOrdem(No *raiz) {
    if (raiz != NULL) {
        posOrdem(raiz->esq);
        posOrdem(raiz->dir);
        printf("%d ", raiz->valor);
    }
}

int altura(No *raiz) {
    if (raiz == NULL) {
        return 0;
    }

    int alturaEsq = altura(raiz->esq);
    int alturaDir = altura(raiz->dir);

    if (alturaEsq > alturaDir) {
        return alturaEsq + 1;
    } else {
        return alturaDir + 1;
    }
}

void imprimirABB(No *raiz, int nivel) {
    if (raiz == NULL) {
        return;
    }

    imprimirABB(raiz->dir, nivel + 1);

    for (int i = 0; i < nivel; i++) {
        printf("    ");
    }

    printf("%d\n", raiz->valor);

    imprimirABB(raiz->esq, nivel + 1);
}

void liberarABB(No *raiz) {
    if (raiz != NULL) {
        liberarABB(raiz->esq);
        liberarABB(raiz->dir);
        free(raiz);
    }
}

int main() {
    No *raiz = NULL;

    raiz = inserirABB(raiz, 45);
    raiz = inserirABB(raiz, 30);
    raiz = inserirABB(raiz, 60);
    raiz = inserirABB(raiz, 20);
    raiz = inserirABB(raiz, 35);
    raiz = inserirABB(raiz, 50);
    raiz = inserirABB(raiz, 70);
    raiz = inserirABB(raiz, 25);
    raiz = inserirABB(raiz, 55);
    raiz = inserirABB(raiz, 80);
    raiz = inserirABB(raiz, 15);
    raiz = inserirABB(raiz, 40);
    raiz = inserirABB(raiz, 65);
    raiz = inserirABB(raiz, 75);
    raiz = inserirABB(raiz, 10);


    printf("Arvore impressa:\n");
    imprimirABB(raiz, 0);

    printf("\nPre-ordem: ");
    preOrdem(raiz);

    printf("\nEm ordem: ");
    emOrdem(raiz);

    printf("\nPos-ordem: ");
    posOrdem(raiz);

    printf("\n\nAltura da arvore: %d\n", altura(raiz));

    int valorBusca = 40;
    No *resultado = buscarABB(raiz, valorBusca);

    if (resultado != NULL) {
        printf("Valor %d encontrado na ABB.\n", valorBusca);
    } else {
        printf("Valor %d nao encontrado na ABB.\n", valorBusca);
    }

    liberarABB(raiz);

    return 0;
}