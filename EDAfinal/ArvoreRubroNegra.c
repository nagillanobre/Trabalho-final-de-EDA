#include<stdio.h>
#include<stdlib.h>

#define R 0     // REPRESENTA O VERMELHO (RUBRO)
#define N 1     // REPRESENTA O PRETO (NEGRO)

// ESTRUTURA DO NO DA ARVORE
typedef struct No {
    int chave;
    int cor;    // R OU N
    struct No *filhoEsq;
    struct No *filhoDir;
    struct No *pai;
} NO;

NO *NIL;

void inicializarNIL() {
    NIL = (NO*)malloc(sizeof(NO));
    NIL->chave = -1;
    NIL->cor = N; // EXTERNO SEMPRE PRETOS 
    NIL->filhoEsq = NIL;
    NIL->filhoDir = NIL;
    NIL->pai = NIL;
}

// INICIALIZANDO CADA NO CRIADO
NO* criarNovoNO (int chave) {
    NO* novo = (NO*)malloc(sizeof(NO));
    novo->chave = chave;
    novo->cor = R;
    novo->filhoEsq = NIL;
    novo->filhoDir = NIL;
    novo->pai = NIL;
    return novo;
}


void rotacaoEsquerda (NO** ptraiz, NO* x) {
    NO* aux = x->filhoDir;
    x->filhoDir = aux->filhoEsq;

//        x             aux = x.dir                   x.dir = dir.esq   
//      /   \               x      aux                 x          aux  
//   esq    dir           /   \   /                   / \        /    
//                     esq     dir                 esq   \    dir    
// rascunho           / \       / \                       \  /   \         
//                           d.e   d.d                     d.e   d.d      

    if (aux->filhoEsq != NIL) {
        aux->filhoEsq->pai = x;
    }

    aux->pai = x->pai;

    if (x->pai == NIL) {
        *ptraiz = aux;
    } else if (x == x->pai->filhoEsq) {
        x->pai->filhoEsq = aux;
    } else {
        x->pai->filhoDir = aux;
    }

    aux->filhoEsq = x;
    x->pai = aux;

}


void rotacaoDireita (NO** ptraiz, NO* x) {
    NO* aux = x->filhoEsq;
    x->filhoEsq = aux->filhoDir;

    if (aux->filhoDir != NIL) {
        aux->filhoDir->pai = x;
    }

    aux->pai = x->pai;

    if (x->pai == NIL) {
        *ptraiz = aux;
    } else if (x == x->pai->filhoDir) {
        x->pai->filhoDir = aux;
    } else {
        x->pai->filhoEsq = aux;
    }

    aux->filhoDir = x;
    x->pai = aux;

}


void corrigirInsercao (NO** ptraiz, NO* x) {
    while (x->pai->cor == R) {
        if(x->pai == x->pai->pai->filhoEsq) {
            NO* tio = x->pai->pai->filhoDir;

            // CASO 1: O TIO TAMBEM EH VERMELHO
            if (tio->cor == R) {
                x->pai->cor = N;      // PAI VIRA PRETO
                tio->cor = N;        // TIO VIRA PRETO
                x->pai->pai->cor = R; // AVO VIRA VERMELHO
                x = x->pai->pai;      // SOBE O FOCO PARA O AVO
            } else {    // CASOS 2 E 3: TIO EH PRETO

                // CASO 2 (ZIGUE-ZAGUE): X EH FILHO DA DIREITA
                if (x == x->pai->filhoDir) {
                    x = x->pai;
                    rotacaoEsquerda(ptraiz, x);
                }

                // CASO 3 (LINHA RETA): AJUSTA CORES E ROTACIONA O AVO
                x->pai->cor = N;
                x->pai->pai->cor = R;
                rotacaoDireita(ptraiz, x->pai->pai);

            }
        } else {    // CASO SIMETRICO: PAI EH FILHO DIREITO DO AVO
            NO* tio = x->pai->pai->filhoEsq;
            
            if (tio->cor == R) {
                x->pai->cor = N;
                tio->cor = N;
                x->pai->pai->cor = R;
                x = x->pai->pai;
            } else {
                if (x == x->pai->filhoEsq) {
                    x = x->pai;
                    rotacaoDireita(ptraiz, x);
                }
                x->pai->cor = N;
                x->pai->pai->cor = R;
                rotacaoEsquerda(ptraiz, x->pai->pai);
            }
        }
    }
    (*ptraiz)->cor = N;     // REGRA 1 DA ARN: RAIZ PRETA
}


void inserirARN(NO** ptraiz, int chave) {
    NO* novo = criarNovoNO(chave);
    NO* y = NIL;
    NO* pt = *ptraiz;
    
    while (pt != NIL) {
        y = pt;
        if (novo->chave < pt->chave){
            pt = pt->filhoEsq;
        } else {
            pt = pt->filhoDir;
        }
    }
    
    novo->pai = y;

    if (y == NIL) {
        *ptraiz = novo;
    } else if (novo->chave < y->chave) {
        y->filhoEsq = novo;
    } else {
        y->filhoDir = novo;
    }
    
    corrigirInsercao(ptraiz, novo);
}


void imprimirRN(NO* no, int nivel) {
    int i;

    // SE FOR NIL (EXTERNO), IMPRIME "NIL(P)" E ENCERRA
    if (no == NIL) {
        for (i = 0; i < nivel; i++) {
            printf("       "); // ESPACOS DE INDENTACAO
        }
        printf("NIL(P)\n");
        return;
    }

    // PRIMEIRO PROCESSA A SUBARVORE DIREITA
    imprimirRN(no->filhoDir, nivel + 1);

    // INDENTACAO CORRESPONDENTE AO NIVEL DO NO ATUAL
    for (i = 0; i < nivel; i++) {
        printf("       ");
    }

    // EXIBE O VALOR JUNTO COM SUA COR
    if (no->cor == N) {
        printf("%d(P)\n", no->chave); // PRETO (NEGRO)
    } else {
        printf("%d(V)\n", no->chave); // VERMELHO (RUBRO)
    }

    // PRO FIM, PROCESSA A SUBARVORE ESQUERDA
    imprimirRN(no->filhoEsq, nivel + 1);
}


int main () {

    inicializarNIL();

    NO* ptraiz = NIL;

    inserirARN(&ptraiz, 45);
    inserirARN(&ptraiz, 30);
    inserirARN(&ptraiz, 60);
    inserirARN(&ptraiz, 20);
    inserirARN(&ptraiz, 35);
    inserirARN(&ptraiz, 50);
    inserirARN(&ptraiz, 70);
    inserirARN(&ptraiz, 25);

    printf("\n =========== RUBRO-NEGRA =========== \n");
    printf(" Legenda: P=Preto   V=Vermelho \n");
    imprimirRN(ptraiz, 0);

    inserirARN(&ptraiz, 55);
    inserirARN(&ptraiz, 80);
    inserirARN(&ptraiz, 15);
    inserirARN(&ptraiz, 40);
    inserirARN(&ptraiz, 65);
    inserirARN(&ptraiz, 75);
    inserirARN(&ptraiz, 10);

    printf("\n =========== RUBRO-NEGRA =========== \n");
    printf(" Legenda: P=Preto   V=Vermelho \n\n");
    imprimirRN(ptraiz, 0);

    return 0;
}




