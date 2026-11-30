# include <stdio.h>
# include <stdlib.h>
#include <string.h>
# include "listaContatos.h"

struct Listacont{
    CLIENTE dados;
    struct Listacont *prox;
}; 
LISTA *criaLista(){
    LISTA *li = (LISTA *) malloc(sizeof(LISTA));
    if(li != NULL){
        *li = NULL;
    }
    return li;
}

void abortaPrograma(){
    printf("Erro de alocação de memória. ");
    printf("Programa sera encerrado...\n\n\n");
    system("pause");
    exit(1);
}

void apagaLista(LISTA *li){
    if(li != NULL){
        struct Listacont *no; 
        while((*li) != NULL){
            no = *li;
            *li = (*li)->prox;
            free(no);
        }
        free(li);
    }
}

int tamanhoLista(LISTA *li){
    if(li == NULL){
        abortaPrograma();
    }
    int acum = 0;
    struct Listacont *no = *li; 
    while(no != NULL){
        acum++;
        no = no->prox;
    }
    return acum;
}

int listaVazia(LISTA *li){
    if(li == NULL){
        abortaPrograma();
    }
    if(*li == NULL){
        return 1;
    }
    return 0;
}

int insereOrdenado(LISTA *li, CLIENTE cli){ //parte importante, insersão ordenada vai ser cobrada
    if(li == NULL){
        abortaPrograma();
    }
      struct Listacont *aux = *li;// esta parte percorre a lista inteira, até encontrar um NULL, caso o id seja repetido, será informado

    while(aux != NULL){
        if(aux->dados.ID == cli.ID){
            printf("ID ja cadastrado, reveja\n\n");
            return 0;
        }
        aux = aux->prox;
    }
    struct Listacont *no = (struct Listacont *) malloc(sizeof(struct Listacont));
    if(no == NULL){
        return 0;
    }
    no->dados = cli;
    if(listaVazia(li)){ // essa parte insere novos dados no início(importante)
        no->prox = *li;
        *li = no;
        return cli.ID;
    }else{
        struct Listacont*ant, *atual = *li;
        while(atual != NULL && atual->dados.ID < cli.ID){
            ant = atual;
            atual = atual->prox;
        }
        // esse é pra caso o novo nó seja inserido no início da lista
        if(atual == *li){
            no->prox = (*li);
            *li = no;
        }else{ // insere em whatever posição,não só no começo
            no->prox = ant->prox;
            ant->prox = no;
        }
        return cli.ID;
    }
}

int removeOrdenado(LISTA *li, int id){
    if(li == NULL){
        abortaPrograma();
    }
    struct Listacont *ant, *atual = *li;
    while(atual != NULL && atual->dados.ID != id){
        ant = atual;
        atual = atual->prox;
    }
    if(atual == NULL){ // não encontrou o ID
        return 0;
    }
    if(atual == *li){ // remove do início
        *li = atual->prox;
    }else{ // remove de qualquer outra posição
        ant->prox = atual->prox;
    }
    free(atual);
    return 1;
}

int consultaID(LISTA *li, int ID, CLIENTE *cli){
    if(li == NULL){
        abortaPrograma();
    }
    struct Listacont *no = *li;
    while(no != NULL && no->dados.ID != ID){
        no = no->prox;
    }
    if(no == NULL){
        return 0;
    }else{
        *cli = no->dados;
        return 1;
    }
}

void listaTodos(LISTA *li){
    if(li == NULL){
        abortaPrograma();
    }
    struct Listacont *no = *li;
    printf("%-6s %-20s %-15s %-15s %-12s %-12s %-25s\n",
           "ID", "Nome", "Empresa", "Departamento", "Telefone", "Celular", "Email");
    while(no != NULL){
        printf("%-6d %-20.20s %-15.15s %-15.15s %-12.12s %-12.12s %-25.25s\n",
               no->dados.ID, no->dados.nome, no->dados.empresa, no->dados.departamento,
               no->dados.telefone, no->dados.celular, no->dados.email);
        no = no->prox;
    }
}

void buscaNome(LISTA *li, char *nome){
    if(li == NULL){                      
        abortaPrograma();
    }
    struct Listacont *no = *li;         
    int encontrado = 0;
    char nomeBusca[100];
    char nomeLista[100];

    strcpy(nomeBusca, nome);             
    strlwr(nomeBusca);                  

    while(no != NULL){                   
        strcpy(nomeLista, no->dados.nome);
        strlwr(nomeLista);

        if(strstr(nomeLista, nomeBusca) != NULL){   
            printf("%-6d %-20.20s %-15.15s %-15.15s %-12.12s %-12.12s %-25.25s\n",
                   no->dados.ID, no->dados.nome, no->dados.empresa, no->dados.departamento,
                   no->dados.telefone, no->dados.celular, no->dados.email);  
            encontrado++;
        }
        no = no->prox;
    }
    if(encontrado == 0){
        printf("O nome buscado nao consta na lista\n");
    }
}

int editaContato(LISTA *li, int id, CLIENTE novo){
    if(li == NULL){                       
        abortaPrograma();
    }
    struct Listacont *no = *li;
    while(no != NULL && no->dados.ID != id){ 
        no = no->prox;
    }
    if(no == NULL){                      
        return 0;
    }else{
        strcpy(no->dados.nome, novo.nome);
        strcpy(no->dados.empresa, novo.empresa);
        strcpy(no->dados.departamento, novo.departamento);
        strcpy(no->dados.telefone, novo.telefone);
        strcpy(no->dados.celular, novo.celular);
        strcpy(no->dados.email, novo.email);
        return 1;
    }
}

int salvaLista(LISTA *li, char *arquivo){
    if(li == NULL){                          
        abortaPrograma();
    }
    FILE *f;                                
    f = fopen(arquivo, "wb");               
    if(f == NULL){
        printf("ERRO ao abrir arquivo!!!\n\n\n\n");
        system("pause");
        exit(1);
    }
    struct Listacont *no = *li;            
    while(no != NULL){
        fwrite(&no->dados, sizeof(CLIENTE), 1, f);  
        no = no->prox;
    }
    fclose(f);
    return 1;
}

int carregaLista(LISTA *li, char *arquivo){
    if(li == NULL){                         
        abortaPrograma();
    }
    FILE *f;                                 
    f = fopen(arquivo, "rb");                
    if(f == NULL){                           
        return 0;
    }
    CLIENTE cli;
    while(fread(&cli, sizeof(CLIENTE), 1, f) == 1){
        insereOrdenado(li, cli);
    }
    fclose(f);
    return 1;
}