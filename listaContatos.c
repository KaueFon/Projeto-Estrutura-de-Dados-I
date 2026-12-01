# include <stdio.h>
# include <stdlib.h>
#include <string.h>
# include "listaContatos.h"

struct Listacont{
    CLIENTE dados;
    struct Listacont *prox;
}; // define a estrutura de cada nó da lista, armaxena e aponta pra prox
LISTA *criaLista(){
    LISTA *li = (LISTA *) malloc(sizeof(LISTA));
    if(li != NULL){
        *li = NULL;
    }
    return li;
}//aloca memoria pra lista e inicia em NULL(lista vazia)

void abortaPrograma(){
    printf("Erro de alocação de memória. ");
    printf("Programa sera encerrado...\n\n\n");
    system("pause");
    exit(1);
}//alerta padrao quando ha erro de alocacao, encerra o programa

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
}//percorre a lista inteira, libera cada no e depois libera *li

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
}//acum conta o total de nos, percorre a lista toda e retorna o num de contatos

int listaVazia(LISTA *li){
    if(li == NULL){
        abortaPrograma();
    }
    if(*li == NULL){
        return 1;
    }
    return 0;
}//verifica se a lista esta vazia, retorna 1 caso esteja vazia e 0 se tiver algum contato

int insereOrdenado(LISTA *li, CLIENTE cli){ //parte importante, insersão ordenada vai ser cobrada
    if(li == NULL){
        abortaPrograma();
    }
      struct Listacont *aux = *li;// esta parte percorre a lista inteira, ate encontrar um NULL, caso o id seja repetido, sera informado

    while(aux != NULL){
        if(aux->dados.ID == cli.ID){
            printf("ID ja cadastrado, reveja\n\n");
            return 0;
        }
        aux = aux->prox;
    }//checa a lista inteira, impede o cadastro de IDS repetidos 
    struct Listacont *no = (struct Listacont *) malloc(sizeof(struct Listacont));
    if(no == NULL){
        return 0;
    }
    no->dados = cli;
    //aloca memoria para um novo no e copia os dados do cliente para ele
    if(listaVazia(li)){ // essa parte insere novos dados no início(importante)
        no->prox = *li;
        *li = no;
        return cli.ID;
    }else{// esse else e pra caso o novo no seja inserido no inicio da lista
        struct Listacont*ant, *atual = *li;
        while(atual != NULL && atual->dados.ID < cli.ID){
            ant = atual;
            atual = atual->prox;
        }//checa a lista inteira ate encontrar o ID, em ordem crescente
        
        if(atual == *li){
            no->prox = (*li);
            *li = no;
        }else{ // insere em whatever posição,nao so no começo
            no->prox = ant->prox;
            ant->prox = no;
        }//faz a coneccao entre o novo no e a lista, mediante ordem dos IDS
        return cli.ID;
    }
}// realiza a insercao ordenada, verifica IDS repetidos e retorna o ID inserido ou 0(falha)

int removeOrdenado(LISTA *li, int id){
    if(li == NULL){
        abortaPrograma();
    }
    struct Listacont *ant, *atual = *li;
    while(atual != NULL && atual->dados.ID != id){
        ant = atual;
        atual = atual->prox;
    }//percorre a lista e busca o ID desejado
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
}//libera memoria do contato removido e retorna 1 para sucesso

int consultaID(LISTA *li, int ID, CLIENTE *cli){
    if(li == NULL){
        abortaPrograma();
    }
    struct Listacont *no = *li;
    while(no != NULL && no->dados.ID != ID){
        no = no->prox;
    }//percorre a lista e busca o ID desejado
    if(no == NULL){
        return 0;//caso haja falha,return 0
    }else{
        *cli = no->dados;
        return 1;
    }
}//se o ID for encontrado, copia os dados para a estrutura e retorna 1

void listaTodos(LISTA *li){
    if(li == NULL){
        abortaPrograma();
    }
    struct Listacont *no = *li;
    printf("%-6s %-20s %-15s %-15s %-12s %-12s %-25s\n",
           "ID", "Nome", "Empresa", "Departamento", "Telefone", "Celular", "Email");//pra imprimir o cabeçalho alinhado
    while(no != NULL){
        printf("%-6d %-20.20s %-15.15s %-15.15s %-12.12s %-12.12s %-25.25s\n",
               no->dados.ID, no->dados.nome, no->dados.empresa, no->dados.departamento,
               no->dados.telefone, no->dados.celular, no->dados.email);
        no = no->prox;
    }
}//percorre lista, exibe dados em forma de tabela

void buscaNome(LISTA *li, char *nome){
    if(li == NULL){                      
        abortaPrograma();
    }
    struct Listacont *no = *li;         
    int encontrado = 0;
    char nomeBusca[100];
    char nomeLista[100];

    strcpy(nomeBusca, nome);             
    strlwr(nomeBusca);   // copia o nome pesquisado, converte para letras minúsculas, facilitando a busca              

    while(no != NULL){                   
        strcpy(nomeLista, no->dados.nome);
        strlwr(nomeLista);

        if(strstr(nomeLista, nomeBusca) != NULL){   
            printf("%-6d %-20.20s %-15.15s %-15.15s %-12.12s %-12.12s %-25.25s\n",
                   no->dados.ID, no->dados.nome, no->dados.empresa, no->dados.departamento,
                   no->dados.telefone, no->dados.celular, no->dados.email);  //pra imprimir o cabeçalho alinhado
            encontrado++;
        }
        no = no->prox;
    } // percorre os contatos procurando o trecho de texto informado e exibe todos os pretendentes
    if(encontrado == 0){
        printf("O nome buscado nao consta na lista\n");
    }
}//a busca por nome ocorre sem distincao de maiusculas e minusculas e lista os possíveis pretendentes

int editaContato(LISTA *li, int id, CLIENTE novo){
    if(li == NULL){                       
        abortaPrograma();
    }
    struct Listacont *no = *li;
    while(no != NULL && no->dados.ID != id){ 
        no = no->prox;
    }// percorre a lista procurando o contato que será editado pelo ID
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
}// se encontrar o contato, substitui com novos dados e retorna 1; caso contrário, retorna 0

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
    }// abre o arquivo em modo binario para gravacao, cria ou substitui conteúdo
    struct Listacont *no = *li;            
    while(no != NULL){
        fwrite(&no->dados, sizeof(CLIENTE), 1, f);  
        no = no->prox;
    }// percorre a lista gravando os dados de cada contato no arquivo
    fclose(f);
    return 1;
}//fecha o arquivo e retorna 1 para sucesso

int carregaLista(LISTA *li, char *arquivo){
    if(li == NULL){                         
        abortaPrograma();
    }
    FILE *f;                                 
    f = fopen(arquivo, "rb");                
    if(f == NULL){                           
        return 0;
    }// abre o arquivo em modo leitura e retorna 0 caso ele  não possa ser aberto
    CLIENTE cli;
    while(fread(&cli, sizeof(CLIENTE), 1, f) == 1){
        insereOrdenado(li, cli);
    }   // le os registros do arquivo individualmente adiciona os na lista
    fclose(f);
    return 1;
}// fecha o arquivo e retorna 1 para indicar que os dados foram carregados