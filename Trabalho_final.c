#include <stdio.h>
#include <stdlib.h>
#include <time.h>


typedef struct No {
    int chave;
    struct No *esquerda;
    struct No *direita;
    struct No *pai; 
} No;




int altura (No* no) {
    int esquerda = 0, direita = 0;
    if (no == NULL) return 0; 
    if (no->esquerda != NULL) {
        esquerda = altura (no->esquerda) + 1;
    }
    if (no->direita != NULL) {
        direita = altura (no->direita) + 1;
    }
    return esquerda > direita ? esquerda: direita;
}

// Calcula o Fator de Balanceamento 
int fb (No* no) {
    int esquerda = 0, direita = 0;
    if (no == NULL) return 0;
    if (no->esquerda != NULL) {
        esquerda = altura (no->esquerda) + 1;
    }
    if (no->direita != NULL) {
        direita = altura (no->direita) + 1;
    }
    return esquerda - direita; 
}

// Rotação Simples à Esquerda (RSE) 
No* rse (No* no) {
    No* pai = no->pai;
    No* direita = no->direita;
    no->direita = direita->esquerda;
    
    // Ajuste necessário: se houver filho à esquerda da direita, atualizar o pai dele
    if (direita->esquerda != NULL) direita->esquerda->pai = no; 
    
    no->pai = direita;
    direita->esquerda = no;
    direita->pai = pai;

    // Ajuste necessário: conectar o avô ao novo sub-raiz (direita)
    if (pai != NULL) {
        if (pai->esquerda == no) pai->esquerda = direita;
        else pai->direita = direita;
    }

    return direita;
}

// Rotação Simples à Direita (RSD)
No* rsd (No* no) {
    No* pai = no->pai;
    No* esquerda = no->esquerda;
    no->esquerda = esquerda->direita;

    // Ajuste necessário: se houver filho à direita da esquerda, atualizar o pai dele
    if (esquerda->direita != NULL) esquerda->direita->pai = no;

    no->pai = esquerda;
    esquerda->direita = no;
    esquerda->pai = pai;

    // Ajuste necessário: conectar o avô ao novo sub-raiz (esquerda)
    if (pai != NULL) {
        if (pai->esquerda == no) pai->esquerda = esquerda;
        else pai->direita = esquerda;
    }

    return esquerda;
}

// Rotação Dupla à Esquerda (RDE) 
No* rde (No* no) {
    no->direita = rsd (no->direita);
    return rse(no);
}

// Rotação Dupla à Direita (RDD) 
No* rdd (No* no) {
    no->esquerda = rse (no->esquerda);
    return rsd (no);
}

No* novoNo(int chave) {
    No* no = (No*)malloc(sizeof(No));
    no->chave = chave;
    no->esquerda = NULL;
    no->direita = NULL;
    no->pai = NULL;
    return no;
}

No* balancear(No* no, int *complexidadeAVL) {
    if (no == NULL) return no;
    int fator = fb(no);

    // Esquerda pesada
    if (fator > 1) {
        (*complexidadeAVL)++;
        // Verifica se é rotação simples ou dupla olhando o filho
        if (fb(no->esquerda) > 0) {
            (*complexidadeAVL)++;
            return rsd(no);} // Caso LL -> RSD 
        else {
            (*complexidadeAVL)++;
            return rdd(no); }// Caso LR -> RDD 
    }
    // Direita pesada
    else if (fator < -1) {
        if (fb(no->direita) < 0) {
            (*complexidadeAVL)++;
            return rse(no); }// Caso RR -> RSE
        else {
            (*complexidadeAVL)++;
            return rde(no); }// Caso RL -> RDE 
    }
    return no;
}

No* inserirAVL(No* raiz, int chave, int *complexidade_insercaoAVL) {
    // 1. Conta a visita ao nó (passo do algoritmo)
    (*complexidade_insercaoAVL)++;

    // Inserção padrão BST
    if (raiz == NULL) return novoNo(chave);

    if (chave < raiz->chave) {
        // Repassa o contador na recursão
        raiz->esquerda = inserirAVL(raiz->esquerda, chave, complexidade_insercaoAVL);
        raiz->esquerda->pai = raiz; 
    } else if (chave > raiz->chave) {
        // Repassa o contador na recursão
        raiz->direita = inserirAVL(raiz->direita, chave, complexidade_insercaoAVL);
        raiz->direita->pai = raiz; 
    } else {
        return raiz; // Chave duplicada, não insere mas conta a visita
    }

    // Passo de balanceamento AVL
    return balancear(raiz, complexidade_insercaoAVL);
}

// Função para imprimir a árvore (Pré-ordem)
void imprimirPreOrdem(No* raiz) {
    if (raiz != NULL) {
        printf("%d(FB=%d) ", raiz->chave, fb(raiz));
        imprimirPreOrdem(raiz->esquerda);
        imprimirPreOrdem(raiz->direita);
    }
}

// Encontra o nó com a menor chave (o mais à esquerda)
No* encontrarMenor(No* no) {
    No* atual = no;
    while (atual->esquerda != NULL)
        atual = atual->esquerda;
    return atual;
}

No* removerAVL(No* raiz, int chave, int *complexidade_remocaoAVL) {
    // 1. REMOÇÃO PADRÃO BST
    // NOTA: não reinicializar o contador aqui, o chamador deve inicializá-lo
    if (raiz == NULL) {
        (*complexidade_remocaoAVL)++;
        return raiz;
    }
    
    // Navega para encontrar o nó
    if (chave < raiz->chave) {
        raiz->esquerda = removerAVL(raiz->esquerda, chave, complexidade_remocaoAVL);
        (*complexidade_remocaoAVL)++;
    } 
    else if (chave > raiz->chave) {
        raiz->direita = removerAVL(raiz->direita, chave, complexidade_remocaoAVL);
        (*complexidade_remocaoAVL)++;
    } 
    else {
        // O nó foi encontrado! Vamos aos casos:
        (*complexidade_remocaoAVL)++;
        // CASO 1 e 2: Nó com apenas um filho ou nenhum
        if ((raiz->esquerda == NULL) || (raiz->direita == NULL)) {
            No *temp = raiz->esquerda ? raiz->esquerda : raiz->direita;
            (*complexidade_remocaoAVL)++;
            // Caso sem filhos (Folha)
            if (temp == NULL) {
                temp = raiz;
                raiz = NULL;
                (*complexidade_remocaoAVL)++;
            } 
            else { // Caso com 1 filho
                // Copia os dados do filho para o nó atual
                // Nota: Em implementações com ponteiro 'pai', é mais seguro
                // fazer o filho substituir o nó na hierarquia.
                
                temp->pai = raiz->pai; // O filho herda o pai do nó removido
                *raiz = *temp; // Copia o conteúdo
                free(temp); // Libera a memória do filho antigo (que foi copiado)
                (*complexidade_remocaoAVL)++;
            }
            
            if (raiz == NULL) { // Se era folha e foi removido, libera memória
                free(temp);
                return NULL;
            }
        } 
        else {
            // CASO 3: Nó com dois filhos
            // Pegamos o sucessor (o menor nó da subárvore direita)
            No* temp = encontrarMenor(raiz->direita);

            // Copia a chave do sucessor para este nó
            raiz->chave = temp->chave;

            // Remove o sucessor original da subárvore direita
            (*complexidade_remocaoAVL)++;
            raiz->direita = removerAVL(raiz->direita, temp->chave, complexidade_remocaoAVL);
            
        }
    }

    // Se a árvore tinha apenas um nó e ele foi removido
    if (raiz == NULL) return raiz;

    // 2. ATUALIZAÇÃO DE ALTURA E BALANCEAMENTO (AVL)
    // A função 'balancear' que fizemos anteriormente já cuida 
    // das chamadas de altura e das rotações necessárias.
    return balancear(raiz, complexidade_remocaoAVL);
}

int arvore_AVL(No* raiz){
    int complexidade_remocaoAVL = 0;
    int complexidade_insercaoAVL = 0;
    srand(time(NULL));
    int num;
    FILE* fp = fopen("numeros.txt", "w");

    for (int i = 0; i < 10000; i++)
    {
        num = rand() % 10000 + 1;
        fprintf(fp, "%d ", num);
        raiz = inserirAVL(raiz, num, &complexidade_insercaoAVL);
    }
    fclose(fp);
    //printf("Arvore AVL (Pre-Ordem):\n");
    //imprimirPreOrdem(raiz);
    printf("\nComplexidade de Inserção AVL (total de visitas): %d\n", complexidade_insercaoAVL);

    fp = fopen("numeros.txt", "r");
    for (int i = 0; i < 10000; i++)
    {
        fscanf(fp, "%d ", &num);
        raiz = removerAVL(raiz, num, &complexidade_remocaoAVL);
    }
    fclose(fp);
    printf("Arvore AVL (Pre-Ordem):\n");
    imprimirPreOrdem(raiz);
    printf("\n\n\n\n\nComplexidade de Remoção AVL: %d\n", complexidade_remocaoAVL);
    return 0;
}

int main() {
    No* raizAVL = NULL;
    /*MAIN da arvore avl -->*/arvore_AVL(raizAVL);
    

    printf("\n\n");
    return 0;
}