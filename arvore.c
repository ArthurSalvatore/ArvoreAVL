#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define tree_AVL 100
#define SIZE_tree_AVL 1000
#define lim_elements 10000

// Código implementado abaixo:

struct no{
    int Key;
    int bal;
    struct no *left;
    struct no *right;
};
typedef struct no No;

int H_arvore_AVL(No *pt){
    if (pt == NULL){
        return 0;
}
    int h_x, h_y;

    if (pt->left != NULL){
        h_x = H_arvore_AVL(pt->left);
}
    else{
        h_x = 0;
}

    if (pt->right != NULL){
        h_y = H_arvore_AVL(pt->right);
}
    else{
        h_y = 0;
}

    if (h_x > h_y)
        return (h_x + 1);
    else
        return (h_y + 1);
}

/*###############################################################################*/

void regular_arvore_AVL(No *pt, bool *h){
    if (pt == NULL){
        return;
}
    int bal = (H_arvore_AVL(pt->right) - H_arvore_AVL(pt->left));
    if (bal > 1 || bal < -1){
        *h = false;
}
    regular_arvore_AVL(pt->left, h);
    regular_arvore_AVL(pt->right, h);
}

/*###############################################################################*/
/*conta o tamanho da arvore*/
void comprimento_arvore_AVL(No *pt, int *size){
    if (pt == NULL){
        *size = 0;
        return;
}
    (*size)++;
    if (pt->left != NULL)
        comprimento_arvore_AVL(pt->left, size);
    if (pt->right != NULL)
        comprimento_arvore_AVL(pt->right, size);
}

/*###############################################################################*/

void pre_Order(No *pt){
    printf("\n%d [%d] |", pt->Key, pt->bal);
    if (pt->left != NULL)
        pre_Order(pt->left);
    if (pt->right != NULL)
        pre_Order(pt->right);
}

/*###############################################################################*/
/*primeiro caso vai realizar a verificação da arvore da esquerda na hr da inserção*/
void primeiroCaso(No **pt, bool *h){
    No *ptu = (*pt)->left;
    if (ptu->bal == -1){
        (*pt)->left = ptu->right;
        ptu->right = (*pt);
        (*pt) = ptu;
        (*pt)->bal = 0;
        (*pt)->right->bal = 0;
}
    else{
        No *ptv = ptu->right;
        ptu->right = ptv->left;
        ptv->left = ptu;
        (*pt)->left = ptv->right;
        ptv->right = (*pt);

        if (ptv->bal == 1){
            (*pt)->bal = 0;
            ptu->bal = -1;
}
        else if (ptv->bal == 0){
            (*pt)->bal = 0;
            ptu->bal = 0;
}
        else{
            (*pt)->bal = 1;
            ptu->bal = 0;
}
        (*pt) = ptv;
}
    (*pt)->bal = 0;
    *h = false;
}

/*###############################################################################*/
/*segundo caso feito para inserção verifica-se a arvore da direita*/
void segundoCaso(No **pt, bool *h){
    No *ptu = (*pt)->right;

    if (ptu->bal == 1){
        (*pt)->right = ptu->left;
        ptu->left = (*pt);
        (*pt) = ptu;
        (*pt)->bal = 0;
        (*pt)->left->bal = 0;
}
    else{
        No *ptv = ptu->left;
        ptu->left = ptv->right;
        ptv->right = ptu;
        (*pt)->right = ptv->left;
        ptv->left = (*pt);

        if (ptv->bal == 1){
            (*pt)->bal = -1;
            ptu->bal = 0;
}
        else if (ptv->bal == 0){
            (*pt)->bal = 0;
            ptu->bal = 0;
}
        else{
            ptu->bal = 1;
            (*pt)->bal = 0;
}
        (*pt) = ptv;
}
    (*pt)->bal = 0;
    *h = false;
}

/*###############################################################################*/
/*função inserir, como foi uma função trabalhada em sala anteriormente, nao tive tanta dificuldade na implementação, fiz a criação dos ponteiros
e utilizei o conceito de ponteiro para ponteiro para inserção. a dificuldade foi manter a arvore uma AVL apos a remoção
 entao fiz as proximas duas funções
de primeiro e segundo caso, para realizar a verificação de balanceamento apos a remoção */
void inserir_arvore_AVL(int x, No **pt, bool *h){
    if (*pt == NULL){
        No *new = (No *)malloc(sizeof(No));
        new->Key = x;
        new->bal = 0;
        new->left = NULL;
        new->right = NULL;
        (*pt) = new;
        *h = true;
}
    else{
        if ((*pt)->Key == x){
            *h = false;
            return;
}
        else if (x < (*pt)->Key){
            inserir_arvore_AVL(x, &(*pt)->left, h);
            if (*h){
                switch ((*pt)->bal){
                case 1:
                    (*pt)->bal = 0;
                    *h = false;
                    break;
                case 0:
                    (*pt)->bal = -1;
                    break;
                case -1:
                    primeiroCaso(pt, h);
                    break;
}
}
}
        else{
            inserir_arvore_AVL(x, &(*pt)->right, h);
            if (*h){
                switch ((*pt)->bal){
                case 1:
                    segundoCaso(pt, h);
                    break;
                case 0:
                    (*pt)->bal = 1;
                    break;
                case -1:
                    (*pt)->bal = 0;
                    *h = false;
                    break;
}
}
}
}
}

/*###############################################################################*/
/* essa função ira server para verificar primeiro o caso da esquerda para remoção e balanceamento*/
void primeiroCasoR(No **pt, bool *h){
    No *ptu = (*pt)->left;

    if (ptu->bal <= 0){
        (*pt)->left = ptu->right;
        ptu->right = (*pt);
        (*pt) = ptu;
        if ((*pt)->bal == -1){
            (*pt)->bal = 0;
            (*pt)->right->bal = 0;
            *h = true;
}
        else if ((*pt)->bal == 0){
            (*pt)->bal = 1;
            (*pt)->right->bal = -1;
            *h = false;
}
}
    else{
        No *ptv = ptu->right;
        ptu->right = ptv->left;
        ptv->left = ptu;
        (*pt)->left = ptv->right;
        ptv->right = (*pt);

        switch (ptv->bal){
        case 1:
            (*pt)->bal = 0;
            ptu->bal = -1;
            break;
        case 0:
            (*pt)->bal = 0;
            ptu->bal = 0;
            break;
        case -1:
            (*pt)->bal = 1;
            ptu->bal = 0;
            break;
}
        (*pt) = ptv;
        (*pt)->bal = 0;
        *h = true;
}
}

/*###############################################################################*/
/* essa função de segundo caso vai verificar o caso da direita para remoção e balanceamento*/
void segundoCasoR(No **pt, bool *h){
    No *ptu = (*pt)->right;

    if (ptu->bal >= 0){
        (*pt)->right = ptu->left;
        ptu->left = (*pt);
        (*pt) = ptu;

        if ((*pt)->bal == 1){
            (*pt)->bal = 0;
            (*pt)->left->bal = 0;
            *h = true;
}
        else{
            (*pt)->bal = -1;
            (*pt)->left->bal = 1;
            *h = false;
}
}
    else{
        No *ptv = ptu->left;
        ptu->left = ptv->right;
        ptv->right = ptu;
        (*pt)->right = ptv->left;
        ptv->left = (*pt);

        switch (ptv->bal){
        case 1:
            ptu->bal = 0;
            (*pt)->bal = -1;
            break;
        case 0:
            ptu->bal = 0;
            (*pt)->bal = 0;
            break;
        case -1:
            ptu->bal = 1;
            (*pt)->bal = 0;
            break;
}
        (*pt) = ptv;
        (*pt)->bal = 0;
        *h = true;
}
}

/*###############################################################################*/
/*tive dificuldade em entender o balanceamento da Arvore, apos uma leitura nos livros compreendi , eu estava apenas realizando 
um unico caso, quando o *pt->bal = 0 e =-1 esquecendo que havia o segundo caso quando os valores eram positivos sendo assim criei duas funções anteriormente
a primeiro caso e a segundo caso que irao verificar tanto a esquerda quanto a direita de forma negativa e positiva para balancear arvorre corretametne*/
void balancear_arvore_AVL(No **pt, int R, bool *h){
    if (*h){
        if (R){ 
            switch ((*pt)->bal){
            case 1:
                (*pt)->bal = 0;
                break;
            case 0:
                (*pt)->bal = -1;
                *h = false;
                break;
            case -1:
                primeiroCasoR(pt, h);
                break;
}
}
        else{
            switch ((*pt)->bal){
            case 1:
                segundoCasoR(pt, h);
                break;
            case 0:
                (*pt)->bal = 1;
                *h = false;
                break;
            case -1:
                (*pt)->bal = 0;
                break;
}
}
}
}

/*###############################################################################*/

void alternar_arvore_AVL(No **pt, No **pai_S){
    int value = (*pt)->Key;
    (*pt)->Key = (*pai_S)->Key;
    (*pai_S)->Key = value;
}

/*###############################################################################*/
/*codigo do remover, duvidas foram sanadas utilizando o codigo apresentado em sala pelo professor. o que o codigo faz? vai procurar o no a ser remover 
e depois vai balancear a arvore utilizando a função remover e a balancear_arvore, se remover da arvore da esquerda ela ira balancear a da direita 
e se remover o da direita ele vai balancear o da esquerda utilizando a função alterar arvore.. verificação por meio da altura da arvore. */
void remover_arvore_AVL(int x, No **pt, bool *h, No **pt_source){
    if ((*pt) == NULL){
        *h = false;
}
    else{
        if (x < (*pt)->Key){
            remover_arvore_AVL(x, &(*pt)->left, h, pt_source);
            balancear_arvore_AVL(pt, 0, h);
}
        else if (x > (*pt)->Key){
           remover_arvore_AVL(x, &(*pt)->right, h, pt_source);
           balancear_arvore_AVL(pt, 1, h);
}
        else{
            No *aux = (*pt);
            if ((*pt)->right == NULL){
                if((*pt) == (*pt_source)){
                    (*pt) = (*pt)->left;
                    (*pt_source) = (*pt);
                } else {
                    (*pt) = (*pt)->left;
}
                *h = true;
                free(aux);
            } else if ((*pt)->left == NULL){
                if((*pt) == (*pt_source)){
                    (*pt) = (*pt)->right;
                    (*pt_source) = (*pt);
                } else {
                    (*pt) = (*pt)->right;
}
                *h = true;
                free(aux);
            } else if ((*pt)->left != NULL && (*pt)->right != NULL){
                No *s = (*pt)->right;
                if(s->left == NULL){
                    s->left = (*pt)->left;
                    s->bal = (*pt)->bal;
                    (*pt) = s;
                    *h = true;
                } else {
                    No *pai_S;
                    while (s->left != NULL){
                        pai_S = s;
                        s = s->left;
}
                   alternar_arvore_AVL(pt, &pai_S->left);
                    remover_arvore_AVL(x, &(*pt)->right, h, pt_source);
}
                balancear_arvore_AVL(pt, 1, h);
            } else {
                if((*pt) == (*pt_source)){
                    (*pt_source) = NULL;
}
                free((*pt));
                *h = true;
}
}
}
}

/*###############################################################################*/

int main(){
    for (int i = 0; i < tree_AVL; i++){
        No *pt_source = NULL;
        bool h = false;
        srand(time(NULL));

        int array[SIZE_tree_AVL];

        for (int j = 0; j < SIZE_tree_AVL; j++){
            bool checkValue = true;
            do{
                checkValue = true;
                int value = (rand() % (lim_elements - 1)) + 1;
                for (int i = 0; i < j; i++){
                    if (array[i] == value){
                        checkValue = false;
}
}
                if (checkValue){
                    array[j] = value;
                   inserir_arvore_AVL(value, &pt_source, &h);
}
            } while (!checkValue);
}
        printf("\nA arvore abaixo foi Criada - %d.", i + 1);

        int size = 0;
        No *size_tree_AVL = pt_source;
       comprimento_arvore_AVL(size_tree_AVL, &size);
        printf("\n%d Nos", size);

        bool bal = true;
        regular_arvore_AVL(pt_source, &bal);
        if (bal)
            printf("\nA arvore abaixo é tree_AVL: ");

        printf("\n\nRemovendo os Nos abaixo: ");
        for (int i = 0; i < 1000; i++){
            remover_arvore_AVL(array[i], &pt_source, &h, &pt_source);
}

        size = 0;
        size_tree_AVL = pt_source;
       comprimento_arvore_AVL(size_tree_AVL, &size);
        printf("\n%d Nos", size);

        bal = true;
        regular_arvore_AVL(pt_source, &bal);
        if (bal)
            printf("\nA arvore abaixo é tree_AVL: ");

        printf("\n");
}
    
    return 0;
}
