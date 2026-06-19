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
//      /   \               x   aux                    x       aux  
//   esq    dir           /   \ ||                    / \       ||      
//                     esq     dir                 esq   \     dir    
// rascunho           / \      / \                        \   /   \         
//                          d.e   d.d                      d.e   d.d      

//  aux AGORA EH O FILHO DIREITO DE x
    if (aux->filhoEsq != NIL) { // SE O FILHO ESQUERDO DE aux (DIREITO DE x) FOR VALIDO
        // VAI RECEBER O x COMO PAI
        aux->filhoEsq->pai = x;
    }

    // O FILHO DIREITO DE x RECEBE O SEU AVO (PAI DE x) COMO SEU PAI
    aux->pai = x->pai;

    if (x->pai == NIL) { // SE O PAI DE x FOR NULO, x EH RAIZ
        // ENTAO aux SE TORNA RAIZ
        *ptraiz = aux;
    } else if (x == x->pai->filhoEsq) { // SE x FOR FILHO ESQUERDO
        // ENTAO aux FICARA NESSA MESMA POSISAO DO x
        x->pai->filhoEsq = aux;
    } else { // SE x FOR FILHO DIREITO
        // aux VIRA FILHO DIREITO DO PAI DE x
        x->pai->filhoDir = aux;
    }

    // O aux (QUE ERA FILHO DIREITO DE x) RECEBE O x COMO FILHO ESQUERDO
    aux->filhoEsq = x;
    // E x (QUE ERA PAI DO aux) RECEBE aux COMO PAI
    x->pai = aux;

}

// ANALOGA A ROTACAO ESQUERDA 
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
        // PAI de x EH FILHO ESQUERDO DO AVO
        if(x->pai == x->pai->pai->filhoEsq) {
            NO* tio = x->pai->pai->filhoDir;

            // CASO 1: O TIO TAMBEM EH VERMELHO
            if (tio->cor == R) {
                x->pai->cor = N;      // PAI VIRA PRETO
                tio->cor = N;        // TIO VIRA PRETO
                x->pai->pai->cor = R; // AVO VIRA VERMELHO
                x = x->pai->pai;      // SOBE O FOCO PARA O AVO
            } else {    // CASOS 2 E 3: TIO EH PRETO

                // CASO 2 (ZIGUE-ZAGUE): X EH FILHO DIREITO
                if (x == x->pai->filhoDir) {
                    x = x->pai;
                    rotacaoEsquerda(ptraiz, x);
                }

                // CASO 3 (LINHA RETA): AJUSTA CORES E ROTACIONA O AVO
                x->pai->cor = N;
                x->pai->pai->cor = R;
                rotacaoDireita(ptraiz, x->pai->pai);

            }
        } else {    // CASO SIMETRICO: PAI de x EH FILHO DIREITO DO AVO
            NO* tio = x->pai->pai->filhoEsq;

            // O TIO TAMBEM EH VERMELHO
            if (tio->cor == R) {
                x->pai->cor = N;
                tio->cor = N;
                x->pai->pai->cor = R;
                x = x->pai->pai;
            } else {
                // ZIGUE-ZAGUE: X EH FILHO ESQUERDO
                if (x == x->pai->filhoEsq) {
                    x = x->pai;
                    rotacaoDireita(ptraiz, x);
                }

                // LINHA RETA: AJUSTA CORES E ROTACIONA O AVO
                x->pai->cor = N;
                x->pai->pai->cor = R;
                rotacaoEsquerda(ptraiz, x->pai->pai);
            }
        }
    }
    // PARA GARANTIR A REGRA 1 DA RN: RAIZ PRETA
    (*ptraiz)->cor = N;
}


void inserirARN(NO** ptraiz, int chave) {
    NO* novo = criarNovoNO(chave);
    NO* aux = NIL;
    NO* pt = *ptraiz;
    
    // PERCORRE A ARVORE ATE UM NO EXTERNO
    while (pt != NIL) {
        // SE A ARVORE NAO FOR VAZIA OU pt AINDA NAO FOR NULO, aux RECEBE O NO DE pt
        aux = pt;
        // E pt VAI PARA O NO SEGUINTE, DE ACORDO COM O VALOR DA CHAVE
        if (novo->chave < pt->chave){
            // VAI PARA O FILHO ESQUERDO DE aux
            pt = pt->filhoEsq;
        } else {
            // VAI PARA O FILHO DIREITO DE aux
            pt = pt->filhoDir;
        }
    }
    
    // aux DEVE PARAR EM UM NO ANTES DO NULO, ENTAO O novo SERA INSERIDO DEPOIS DELE, E O NO DE aux SERA O PAI DO novo
    novo->pai = aux;

    if (aux == NIL) {
        // SE A ARVORE ESTIVER VAZIA, novo SERA A RAIZ
        *ptraiz = novo;
    } else if (novo->chave < aux->chave) {
        // SE EXISTIR OUTROS NOS, novo SERA FILHO ESQUERDO SE FOR MENOR QUE aux
        aux->filhoEsq = novo;
    } else {
        // OU FILHO DIREITO, SE FOR MAIOR
        aux->filhoDir = novo;
    }
    
    // NOVOS SAO INSERIDOS NO FINAL COMO FOLHAS, ENTAO SEMPRE EH NECESSARIA A CORRECAO PARA ATENDER AS REGRAS DA RN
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
    printf(" Legenda: P=Preto   V=Vermelho \n\n");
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




