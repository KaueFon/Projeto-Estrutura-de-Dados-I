#define MAX 100

typedef struct cliente{

int ID;
char nome[100];
char empresa[50];
char departamento[50];
char telefone[20];
char celular[20];
char email[100];
struct cliente *prox;
}CLIENTE; //

typedef struct Listacont *LISTA;

LISTA *criaLista();
 
void abortaPrograma();

void apagaLista(LISTA *li);

int tamanhoLista(LISTA *li);

int listaVazia(LISTA *li);

int insereOrdenado(LISTA *li, CLIENTE cli);

int removeOrdenado(LISTA *li, int id);

int consultaID(LISTA *li, int ID, CLIENTE *cli);

void listaTodos(LISTA *li);

void buscaNome(LISTA *li, char *nome); 

int editaContato(LISTA *li, int id, CLIENTE novo);

int salvaLista(LISTA *li, char *arquivo);

int carregaLista(LISTA *li, char *arquivo);

 x = tamanhoLista(li);
    printf("O tamanho da lista é: %d", x);

   if(listaVazia(li)){
    printf("\nLista esta vazia");
   } else {
    printf("\nLista nao esta vazia");
   }

   x = insereOrdenado(li, al13);
   if(x){
    printf("\nliente %d inserido ordenadamenre com sucesso");
   } else{
    printf("\nNao foi possivel inserir de forma ordenada");
   }

   x = removeOrdenado(Lista *li, int mat);
   if(x){
    printf("\ncliente removido com sucesso", x);
   } else{
    printf("\nnao foi possivel remover o cliente");
   }