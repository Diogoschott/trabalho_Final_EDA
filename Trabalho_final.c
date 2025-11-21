#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ===================================
// ESTRUTURAS E FUNÇÕES ÁRVORE AVL
// ===================================

typedef struct No {
    int chave;
    struct No *esquerda;
    struct No *direita;
    struct No *pai;
} NoAVL;

int altura (NoAVL* no) {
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

int fb (NoAVL* no) {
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

NoAVL* rse (NoAVL* no) {
    NoAVL* pai = no->pai;
    NoAVL* direita = no->direita;
    no->direita = direita->esquerda;
    
    if (direita->esquerda != NULL) direita->esquerda->pai = no;
    
    no->pai = direita;
    direita->esquerda = no;
    direita->pai = pai;

    if (pai != NULL) {
        if (pai->esquerda == no) pai->esquerda = direita;
        else pai->direita = direita;
    }

    return direita;
}

NoAVL* rsd (NoAVL* no) {
    NoAVL* pai = no->pai;
    NoAVL* esquerda = no->esquerda;
    no->esquerda = esquerda->direita;

    if (esquerda->direita != NULL) esquerda->direita->pai = no;

    no->pai = esquerda;
    esquerda->direita = no;
    esquerda->pai = pai;

    if (pai != NULL) {
        if (pai->esquerda == no) pai->esquerda = esquerda;
        else pai->direita = esquerda;
    }

    return esquerda;
}

NoAVL* rde (NoAVL* no) {
    no->direita = rsd (no->direita);
    return rse(no);
}

NoAVL* rdd (NoAVL* no) {
    no->esquerda = rse (no->esquerda);
    return rsd (no);
}

NoAVL* novoNo(int chave) {
    NoAVL* no = (NoAVL*)malloc(sizeof(NoAVL));
    no->chave = chave;
    no->esquerda = NULL;
    no->direita = NULL;
    no->pai = NULL;
    return no;
}

NoAVL* balancear(NoAVL* no, int *complexidadeAVL) {
    if (no == NULL) return no;
    int fator = fb(no);

    if (fator > 1) { // Esquerda pesada
        (*complexidadeAVL)++;
        if (fb(no->esquerda) > 0) {
            (*complexidadeAVL)++;
            return rsd(no);} 
        else {
            (*complexidadeAVL)++;
            return rdd(no); }
    }
    else if (fator < -1) { // Direita pesada
        if (fb(no->direita) < 0) {
            (*complexidadeAVL)++;
            return rse(no); }
        else {
            (*complexidadeAVL)++;
            return rde(no); }
    }
    return no;
}

NoAVL* inserirAVL(NoAVL* raiz, int chave, int *complexidade_insercaoAVL) {
    (*complexidade_insercaoAVL)++;

    if (raiz == NULL) return novoNo(chave);

    if (chave < raiz->chave) {
        raiz->esquerda = inserirAVL(raiz->esquerda, chave, complexidade_insercaoAVL);
        if (raiz->esquerda != NULL) raiz->esquerda->pai = raiz;
    } else if (chave > raiz->chave) {
        raiz->direita = inserirAVL(raiz->direita, chave, complexidade_insercaoAVL);
        if (raiz->direita != NULL) raiz->direita->pai = raiz;
    } else {
        return raiz;
    }

    return balancear(raiz, complexidade_insercaoAVL);
}

NoAVL* encontrarMenor(NoAVL* no) {
    NoAVL* atual = no;
    while (atual->esquerda != NULL)
        atual = atual->esquerda;
    return atual;
}

NoAVL* removerAVL(NoAVL* raiz, int chave, int *complexidade_remocaoAVL) {
    if (raiz == NULL) {
        (*complexidade_remocaoAVL)++;
        return raiz;
    }
    
    if (chave < raiz->chave) {
        raiz->esquerda = removerAVL(raiz->esquerda, chave, complexidade_remocaoAVL);
        (*complexidade_remocaoAVL)++;
    }
    else if (chave > raiz->chave) {
        raiz->direita = removerAVL(raiz->direita, chave, complexidade_remocaoAVL);
        (*complexidade_remocaoAVL)++;
    }
    else {
        (*complexidade_remocaoAVL)++;

        if ((raiz->esquerda == NULL) || (raiz->direita == NULL)) {
            NoAVL *temp = raiz->esquerda ? raiz->esquerda : raiz->direita;
            (*complexidade_remocaoAVL)++;

            if (temp == NULL) {
                temp = raiz;
                raiz = NULL;
                (*complexidade_remocaoAVL)++;
            }
            else {
                if (raiz->pai != NULL) {
                    if (raiz->pai->esquerda == raiz) raiz->pai->esquerda = temp;
                    else raiz->pai->direita = temp;
                }
                temp->pai = raiz->pai;
                free(raiz);
                return temp;
            }
            
            if (raiz == NULL) {
                free(temp);
                return NULL;
            }
        }
        else {
            NoAVL* temp = encontrarMenor(raiz->direita);

            raiz->chave = temp->chave;

            (*complexidade_remocaoAVL)++;
            raiz->direita = removerAVL(raiz->direita, temp->chave, complexidade_remocaoAVL);
        }
    }

    if (raiz == NULL) return raiz;

    return balancear(raiz, complexidade_remocaoAVL);
}

void liberaArvoreAVL(NoAVL* no) {
    if (no != NULL) {
        liberaArvoreAVL(no->esquerda);
        liberaArvoreAVL(no->direita);
        free(no);
    }
}

// ===================================
// FUNÇÃO DE EXECUÇÃO AVL
// ===================================

int arvore_AVL(NoAVL* raiz){
    int complexidade_remocaoAVL = 0;
    int complexidade_insercaoAVL = 0;
    int N = 10000;

    // 1. Geração de dados e Inserção
    srand(time(NULL));
    int num;
    FILE* fp = fopen("chaves_teste.txt", "w");
    if (fp == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo para escrita.\n");
        return 1;
    }

    for (int i = 0; i < N; i++)
    {
        num = rand() % (N * 10) + 1; 
        fprintf(fp, "%d ", num);
        raiz = inserirAVL(raiz, num, &complexidade_insercaoAVL);
    }
    fclose(fp);
    
    printf("--- Experimento Árvore AVL ---\n");
    printf("Complexidade de Inserção AVL (total de visitas): %d\n", complexidade_insercaoAVL);

    // 2. Leitura de dados e Remoção
    complexidade_remocaoAVL = 0;
    fp = fopen("chaves_teste.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo para leitura.\n");
        return 1;
    }

    for (int i = 0; i < N; i++)
    {
        if (fscanf(fp, "%d ", &num) != 1) {
             fprintf(stderr, "Erro ao ler a chave do arquivo.\n");
             break;
        }
        raiz = removerAVL(raiz, num, &complexidade_remocaoAVL);
    }
    fclose(fp);

    printf("Complexidade de Remoção AVL (total de visitas): %d\n", complexidade_remocaoAVL);
    liberaArvoreAVL(raiz);
    
    return 0;
}


// ===================================
// ESTRUTURAS E FUNÇÕES ÁRVORE B
// ===================================

typedef struct no {
    int total;
    int* chaves;
    struct no** filhos;
    struct no* pai;
} NoB;

typedef struct arvoreB {
    NoB* raiz;
    int ordem;
} ArvoreB;

ArvoreB* criaArvore(int ordem);
NoB* criaNo(ArvoreB* arvore);
// Funções de Busca
int pesquisaBinaria(NoB* no, int chave);
int pesquisaBinariaRemocao(NoB* no, int chave);
NoB* localizaNo(ArvoreB* arvore, int chave);
// Funções de Adição
void adicionaChave(ArvoreB* arvore, int chave);
void adicionaChaveNo(NoB* no, NoB* direita, int chave);
int transbordo(ArvoreB *arvore, NoB *no);
NoB* divideNo(ArvoreB* arvore, NoB* no);
void adicionaChaveRecursivo(ArvoreB* arvore, NoB* no, NoB* novo, int chave);
// Funções de Remoção e Balanço
void removeChave(ArvoreB* arvore, int chave);
int sublotacao(ArvoreB *arvore, NoB *no);
int encontraAntecessor(NoB* no);
void redistribuir(ArvoreB* arvore, NoB* no, NoB* vizinho, int indice_pai, int da_direita);
void fundir(ArvoreB* arvore, NoB* no_esq, NoB* no_dir, int indice_pai, int da_direita);
void rebalancear(ArvoreB* arvore, NoB* no);
// Funções de Liberação
void liberaNoB(NoB* no);
void liberaArvoreB(ArvoreB* arvore);


// Variáveis Globais de Complexidade para B-Tree
long complexidade_insercaoB = 0; 
long complexidade_remocaoB = 0;
long comparacoes_insercaoB = 0;
long comparacoes_remocaoB = 0;


ArvoreB* criaArvore(int ordem) {
    ArvoreB* a = malloc(sizeof(ArvoreB));
    a->ordem = ordem;
    a->raiz = criaNo(a);
    return a;
}

NoB* criaNo(ArvoreB* arvore) {
    int max = arvore->ordem * 2;
    NoB* no = malloc(sizeof(NoB));
    no->pai = NULL;
    no->chaves = malloc(sizeof(int) * (max + 1));
    no->filhos = malloc(sizeof(NoB*) * (max + 2));
    no->total = 0;
    for (int i = 0; i < max + 2; i++)
        no->filhos[i] = NULL;
    return no;
}

int pesquisaBinaria(NoB* no, int chave) {
    comparacoes_insercaoB++; 
    int inicio = 0, fim = no->total - 1, meio;
    while (inicio <= fim) {
        meio = (inicio + fim) / 2;
        comparacoes_insercaoB++; 
        if (no->chaves[meio] == chave) {
            return meio;
        } else if (no->chaves[meio] > chave) {
            fim = meio - 1;
        } else {
            inicio = meio + 1;
        }
    }
    return inicio;
}

int pesquisaBinariaRemocao(NoB* no, int chave) {
    comparacoes_remocaoB++;
    int inicio = 0, fim = no->total - 1, meio;
    while (inicio <= fim) {
        meio = (inicio + fim) / 2;
        comparacoes_remocaoB++;
        if (no->chaves[meio] == chave) {
            return meio;
        } else if (no->chaves[meio] > chave) {
            fim = meio - 1;
        } else {
            inicio = meio + 1;
        }
    }
    return inicio;
}

NoB* localizaNo(ArvoreB* arvore, int chave) {
    NoB *no = arvore->raiz;
    while (no != NULL) {
        complexidade_insercaoB++; 
        int i = pesquisaBinaria(no, chave);
    if (no->filhos[i] == NULL)
        return no;
    else
        no = no->filhos[i];
    }
    return NULL;
}

void adicionaChaveNo(NoB* no, NoB* direita, int chave) {
    int i = pesquisaBinaria(no, chave);
    
    complexidade_insercaoB += (no->total - i) * 2; // Movimentação de chaves e filhos

    for (int j = no->total - 1; j >= i; j--) {
        no->chaves[j + 1] = no->chaves[j];
        no->filhos[j + 2] = no->filhos[j + 1];
    }
    no->chaves[i] = chave;
    no->filhos[i + 1] = direita;
    no->total++;
}

int transbordo(ArvoreB *arvore, NoB *no) {
return no->total > arvore->ordem * 2;
}

NoB* divideNo(ArvoreB* arvore, NoB* no) {
    int meio = no->total / 2;
    NoB* novo = criaNo(arvore);
    novo->pai = no->pai;
    for (int i = meio + 1; i < no->total; i++) {
        novo->filhos[novo->total] = no->filhos[i];
        novo->chaves[novo->total] = no->chaves[i];
        if (novo->filhos[novo->total] != NULL) novo->filhos[novo->total]->pai = novo;
            novo->total++;
    }
    novo->filhos[novo->total] = no->filhos[no->total];
    if (novo->filhos[novo->total] != NULL) novo->filhos[novo->total]->pai = novo;
        no->total = meio;
    return novo;
}

void adicionaChave(ArvoreB* arvore, int chave) {
    NoB* no = localizaNo(arvore, chave);
    if (no != NULL && pesquisaBinaria(no, chave) < no->total && no->chaves[pesquisaBinaria(no, chave)] == chave) {
        return; 
    }
    adicionaChaveRecursivo(arvore, no, NULL, chave);
}

void adicionaChaveRecursivo(ArvoreB* arvore, NoB* no, NoB* novo, int chave) {
    complexidade_insercaoB++; 
    adicionaChaveNo(no, novo, chave);
    if (transbordo(arvore, no)) {
        complexidade_insercaoB++; 
        int promovido = no->chaves[arvore->ordem];
        NoB* novo_no = divideNo(arvore, no); 
        if (no->pai == NULL) {
            complexidade_insercaoB++; 
            NoB* raiz = criaNo(arvore);
            raiz->filhos[0] = no;
            adicionaChaveNo(raiz, novo_no, promovido); 
            no->pai = raiz;
            novo_no->pai = raiz;
            arvore->raiz = raiz;
        } else
        adicionaChaveRecursivo(arvore, no->pai, novo_no, promovido);
    }
}

int sublotacao(ArvoreB *arvore, NoB *no) {
    if (no == arvore->raiz) {
        return no->total == 0;
    }
    return no->total < arvore->ordem; 
}

NoB* encontraAntecessorNo(NoB* no) {
    while (no->filhos[no->total] != NULL) {
        comparacoes_remocaoB++; 
        no = no->filhos[no->total];
    }
    return no;
}

int encontraAntecessor(NoB* no) {
    NoB* folha = encontraAntecessorNo(no);
    return folha->chaves[folha->total - 1];
}

void redistribuir(ArvoreB* arvore, NoB* no, NoB* vizinho, int indice_pai, int da_direita) {
    if (da_direita == 0) { // Vizinho da ESQUERDA
        
        // Custo: Movimentação interna
        comparacoes_remocaoB += (no->total * 2) + 2; 
        
        for (int i = no->total - 1; i >= 0; i--) {
            no->chaves[i + 1] = no->chaves[i];
        }
        for (int i = no->total; i >= 0; i--) {
            no->filhos[i + 1] = no->filhos[i];
        }
        
        no->chaves[0] = no->pai->chaves[indice_pai];
        no->total++;
        no->pai->chaves[indice_pai] = vizinho->chaves[vizinho->total - 1];

        NoB* filho_a_mover = vizinho->filhos[vizinho->total];
        no->filhos[0] = filho_a_mover;
        if (filho_a_mover != NULL) filho_a_mover->pai = no;

        vizinho->filhos[vizinho->total] = NULL;
        vizinho->total--;
    
    } else { // Vizinho da DIREITA
        
        // Custo: Movimentação interna
        comparacoes_remocaoB += (vizinho->total * 2) + 2;
        
        no->chaves[no->total] = no->pai->chaves[indice_pai];
        no->total++;

        no->pai->chaves[indice_pai] = vizinho->chaves[0];
        NoB* filho_a_mover = vizinho->filhos[0];
        no->filhos[no->total] = filho_a_mover;
        if (filho_a_mover != NULL) filho_a_mover->pai = no;

        for (int i = 0; i < vizinho->total - 1; i++) {
            vizinho->chaves[i] = vizinho->chaves[i + 1];
        }
        for (int i = 0; i < vizinho->total; i++) {
            vizinho->filhos[i] = vizinho->filhos[i + 1];
        }
        vizinho->filhos[vizinho->total] = NULL;
        vizinho->total--;
    }
}

void fundir(ArvoreB* arvore, NoB* no_esq, NoB* no_dir, int indice_pai, int da_direita) {
    NoB* pai = no_esq->pai;
    
    // Custo: Movimentação e fusão
    comparacoes_remocaoB += (no_dir->total * 2) + (pai->total * 2);

    no_esq->chaves[no_esq->total] = pai->chaves[indice_pai];
    no_esq->total++;
    for (int i = 0; i < no_dir->total; i++) {
        no_esq->chaves[no_esq->total + i] = no_dir->chaves[i];
        no_esq->filhos[no_esq->total + i] = no_dir->filhos[i];
        if (no_dir->filhos[i] != NULL) no_dir->filhos[i]->pai = no_esq;
    }
    no_esq->filhos[no_esq->total + no_dir->total] = no_dir->filhos[no_dir->total];
    if (no_dir->filhos[no_dir->total] != NULL) no_dir->filhos[no_dir->total]->pai = no_esq;

    no_esq->total += no_dir->total;

    for (int i = indice_pai; i < pai->total - 1; i++) {
        pai->chaves[i] = pai->chaves[i + 1];
        pai->filhos[i + 1] = pai->filhos[i + 2];
    }
    pai->total--;
    pai->filhos[pai->total + 1] = NULL;
    
    free(no_dir->chaves);
    free(no_dir->filhos);
    free(no_dir);
}

void rebalancear(ArvoreB* arvore, NoB* no) {
    if (sublotacao(arvore, no)) {
        complexidade_remocaoB++; // Contando passo de rebalanceamento
        if (no == arvore->raiz) {
            if (no->total == 0 && no->filhos[0] != NULL) {
                arvore->raiz = no->filhos[0];
                arvore->raiz->pai = NULL;
                free(no->chaves);
                free(no->filhos);
                free(no);
            }
            return;
        }

        NoB* pai = no->pai;
        int i = 0;
        while (i <= pai->total && pai->filhos[i] != no) {
            i++;
        }

        NoB* vizinho_esq = (i > 0) ? pai->filhos[i - 1] : NULL;
        NoB* vizinho_dir = (i < pai->total) ? pai->filhos[i + 1] : NULL;
        
        if (vizinho_esq != NULL && vizinho_esq->total > arvore->ordem) {
            redistribuir(arvore, no, vizinho_esq, i - 1, 0);
        } else if (vizinho_dir != NULL && vizinho_dir->total > arvore->ordem) {
            redistribuir(arvore, no, vizinho_dir, i, 1);
        } else {
            if (vizinho_esq != NULL) {
                fundir(arvore, vizinho_esq, no, i - 1, 0);
                rebalancear(arvore, pai);
            } else if (vizinho_dir != NULL) {
                fundir(arvore, no, vizinho_dir, i, 1);
                rebalancear(arvore, pai);
            }
        }
    }
}

void removeChave(ArvoreB* arvore, int chave) {
    NoB *no = arvore->raiz;
    int i;

    while (no != NULL) {
        complexidade_remocaoB++; 
        i = pesquisaBinariaRemocao(no, chave);

        if (i < no->total && no->chaves[i] == chave) {

            if (no->filhos[0] == NULL) {
                comparacoes_remocaoB += (no->total - 1 - i); 
                for (int j = i; j < no->total - 1; j++) {
                    no->chaves[j] = no->chaves[j + 1];
                }
                no->total--;
            } else {
                comparacoes_remocaoB++;
                int antecessor = encontraAntecessor(no->filhos[i]);
                no->chaves[i] = antecessor;
                removeChave(arvore, antecessor);
                return; 
            }
            
            rebalancear(arvore, no);
            return;
        } else {
            no = no->filhos[i];
        }
    }
}

void liberaNoB(NoB* no) {
    if (no != NULL) {
        for (int i = 0; i <= no->total; i++) {
            liberaNoB(no->filhos[i]);
        }
        free(no->chaves);
        free(no->filhos);
        free(no);
    }
}

void liberaArvoreB(ArvoreB* arvore) {
    if (arvore != NULL) {
        liberaNoB(arvore->raiz);
        free(arvore);
    }
}

// ===================================
// FUNÇÃO DE EXECUÇÃO B-TREE
// ===================================

void arvore_B(int ordem, int N) {
    ArvoreB* arvore = criaArvore(ordem);
    
    // Zera os contadores
    complexidade_insercaoB = 0;
    comparacoes_insercaoB = 0;
    complexidade_remocaoB = 0;
    comparacoes_remocaoB = 0;

    // 1. Inserção
    int num;
    FILE* fp = fopen("chaves_teste.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo para leitura na Árvore B.\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        if (fscanf(fp, "%d ", &num) != 1) break;
        adicionaChave(arvore, num);
    }
    fclose(fp);

    printf("\n--- Experimento Árvore B (Ordem %d) ---\n", ordem);
    printf("Complexidade de Inserção B (total de visitas): %ld\n", complexidade_insercaoB);
    printf("Comparações de Chaves na Inserção B (total): %ld\n", comparacoes_insercaoB);

    // 2. Remoção
    fp = fopen("chaves_teste.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo para leitura na Árvore B para remoção.\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        if (fscanf(fp, "%d ", &num) != 1) break;
        removeChave(arvore, num);
    }
    fclose(fp);
    
    printf("Complexidade de Remoção B (total de visitas): %ld\n", complexidade_remocaoB);
    printf("Comparações de Chaves na Remoção B (total): %ld\n", comparacoes_remocaoB);

    liberaArvoreB(arvore); 
}

// ===================================
// MAIN
// ===================================

int main() {
    NoAVL* raizAVL = NULL;
    int N_TESTE = 10000;

    // Executa a AVL (que também gera o arquivo de chaves)
    arvore_AVL(raizAVL);

    printf("\n-------------------------------------\n");

    // Executa as variações da Árvore B usando o mesmo arquivo de chaves
    arvore_B(1, N_TESTE);
    arvore_B(5, N_TESTE);
    arvore_B(10, N_TESTE);

    return 0;
}