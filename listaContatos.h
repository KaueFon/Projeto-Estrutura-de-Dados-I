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
