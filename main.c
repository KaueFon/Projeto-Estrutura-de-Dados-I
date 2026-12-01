//Davi Lohan de Souza Gabriel, GU3078876; Kauê Oliveira Fontes, GU3079473
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include "listaContatos.h"
#define ARQUIVO "contatos.bin"
void carregaExemplos(LISTA *li){
    CLIENTE c;                              // variável auxiliar, reaproveitada em cada contato

    c.ID = 30;
    strcpy(c.nome, "Jose Silva");
    strcpy(c.empresa, "Alfa Tech");
    strcpy(c.departamento, "Vendas");
    strcpy(c.telefone, "2400-1030");
    strcpy(c.celular, "91000-1030");
    strcpy(c.email, "jose.silva@alfa.com");
    insereOrdenado(li, c);// li é a lista criada com criaLista()

    c.ID = 10;
    strcpy(c.nome, "Maria Souza");
    strcpy(c.empresa, "Beta Foods");
    strcpy(c.departamento, "Compras");
    strcpy(c.telefone, "2400-1010");
    strcpy(c.celular, "91000-1010");
    strcpy(c.email, "maria.souza@beta.com");
    insereOrdenado(li, c);

    c.ID = 50;
    strcpy(c.nome, "Carlos Pereira");
    strcpy(c.empresa, "Gama Log");
    strcpy(c.departamento, "Logistica");
    strcpy(c.telefone, "2400-1050");
    strcpy(c.celular, "91000-1050");
    strcpy(c.email, "carlos.p@gama.com");
    insereOrdenado(li, c);

    c.ID = 20;
    strcpy(c.nome, "Jose Almeida");
    strcpy(c.empresa, "Delta Bank");
    strcpy(c.departamento, "Financeiro");
    strcpy(c.telefone, "2400-1020");
    strcpy(c.celular, "91000-1020");
    strcpy(c.email, "jose.almeida@delta.com");
    insereOrdenado(li, c);

    c.ID = 40;
    strcpy(c.nome, "MARIA OLIVEIRA");
    strcpy(c.empresa, "Alfa Tech");
    strcpy(c.departamento, "Marketing");
    strcpy(c.telefone, "2400-1040");
    strcpy(c.celular, "91000-1040");
    strcpy(c.email, "maria.o@alfa.com");
    insereOrdenado(li, c);

    c.ID = 5;
    strcpy(c.nome, "Ana Costa");
    strcpy(c.empresa, "Omega SA");
    strcpy(c.departamento, "RH");
    strcpy(c.telefone, "2400-1005");
    strcpy(c.celular, "91000-1005");
    strcpy(c.email, "ana.costa@omega.com");
    insereOrdenado(li, c);

    c.ID = 60;
    strcpy(c.nome, "Paulo Santos");
    strcpy(c.empresa, "Beta Foods");
    strcpy(c.departamento, "TI");
    strcpy(c.telefone, "2400-1060");
    strcpy(c.celular, "91000-1060");
    strcpy(c.email, "paulo.s@beta.com");
    insereOrdenado(li, c);

    c.ID = 15;
    strcpy(c.nome, "Fernanda Lima");
    strcpy(c.empresa, "Sigma Ltda");
    strcpy(c.departamento, "Juridico");
    strcpy(c.telefone, "2400-1015");
    strcpy(c.celular, "91000-1015");
    strcpy(c.email, "fernanda.l@sigma.com");
    insereOrdenado(li, c);

    c.ID = 25;
    strcpy(c.nome, "Ricardo Gomes");
    strcpy(c.empresa, "Gama Log");
    strcpy(c.departamento, "Operacoes");
    strcpy(c.telefone, "2400-1025");
    strcpy(c.celular, "91000-1025");
    strcpy(c.email, "ricardo.g@gama.com");
    insereOrdenado(li, c);

    c.ID = 1;
    strcpy(c.nome, "Patricia Rocha");
    strcpy(c.empresa, "Delta Bank");
    strcpy(c.departamento, "Atendimento");
    strcpy(c.telefone, "2400-1001");
    strcpy(c.celular, "91000-1001");
    strcpy(c.email, "patricia.r@delta.com");
    insereOrdenado(li, c);
}

void menu(){
    printf("-----Agenda de contatos ACME-----\n");
    printf("1 - Inserir um novo contato\n");
    printf("2 - Listar todos os contatos\n");
    printf("3 - Buscar contato por ID\n");
    printf("4 - Buscar contato por nome\n");
    printf("5 - Editar contato por ID\n");
    printf("6 - Remover contato por ID\n");
    printf("0 - Salvar e sair do programa\n");
} //menu com as opções do programa

void lerCampos(char *dest, int tam){
    fgets(dest, tam, stdin);
    dest[strcspn(dest, "\n")] = '\0';
} //para coletar as entradas. descarta o \n deixado pelo fgets no final

void lerCliente(CLIENTE *c, int chamaID){
    char buf[20];
    if(chamaID){
        printf("ID: ");
        lerCampos(buf, sizeof(buf)); //usa a função que criamos anteriormente pra coletar os textos
        c->ID = atoi(buf); //usa esse atoi pra converter a entrada do id que foi lido como texto em um valor inteiro para busca
    }
    printf("Nome: ");         lerCampos(c->nome, sizeof(c->nome));
    printf("Empresa: ");      lerCampos(c->empresa, sizeof(c->empresa));
    printf("Departamento: "); lerCampos(c->departamento, sizeof(c->departamento));
    printf("Telefone: ");     lerCampos(c->telefone, sizeof(c->telefone));
    printf("Celular: ");      lerCampos(c->celular, sizeof(c->celular));
    printf("Email: ");        lerCampos(c->email, sizeof(c->email));
} //preenche a estrutura cliente campo por campo

void carregaDados(LISTA *li){
    if(carregaLista(li, ARQUIVO)){
        printf("Contatos carregados de %s (%d registros)\n", ARQUIVO, tamanhoLista(li));
    }else{
        printf("Nenhum arquivo encontrado. Iniciando com lista vazia\n");
    }
} //carrega os dados do arquivo. se achar, usa os dados já existentes, se não achar, inicia um novo vazio.

void imprimeCliente(CLIENTE c){
    printf("\nID: %d\n", c.ID);
    printf("Nome: %s\n", c.nome);
    printf("Empresa: %s\n", c.empresa);
    printf("Departamento: %s\n", c.departamento);
    printf("Telefone: %s\n", c.telefone);
    printf("Celular: %s\n", c.celular);
    printf("Email: %s\n", c.email);
} //é usado na consulta peloi id, mostra cada linha dos dados do contato


void insercaoLista(LISTA *li){
    CLIENTE cli;
    memset(&cli, 0, sizeof(CLIENTE)); //esse memset zera a struct pra não salvar lixo junto nos campos
    lerCliente(&cli, 1);
    if(insereOrdenado(li, cli)){
        printf("Contato inserido com sucesso\n");
    }else{
        printf("Nao foi possivel inserir o contato\n");
    }
} //le os dados usando o id de referencia e chama o insereOrndenado do listaContatos.c que verifica se é nulo e insere em alguma posição


void buscarNome(LISTA *li){
    char nome[100];

    printf("Nome: ");

    lerCampos(nome, sizeof(nome));

    printf("\n%-6s %-20s %-15s %-15s %-12s %-12s %-25s\n",
    "ID", "Nome", "Empresa", "Departamento", "Telefone", "Celular", "Email"); //pra imprimir o cabeçalho alinhado

    buscaNome(li, nome); //chama ele do ListaContatos.c, faz verificações pra listar informações do contato de nome especificado ou retornar que está vazio
}

void removerId(LISTA *li){
    char buf[20];
    printf("ID a remover: ");
    lerCampos(buf, sizeof(buf));
    if(removeOrdenado(li, atoi(buf))){ //chama a função de remoção que faz as verificações e retorna 1 pra sucesso e 0 pra falha
        printf("Contato removido.\n");
    }else{
        printf("ID nao encontrado\n");
    }
}

void consultarId(LISTA *li){
    CLIENTE cli;

    char buf[20];

    printf("ID a consultar: ");

    lerCampos(buf, sizeof(buf));

    if(consultaID(li, atoi(buf), &cli)){ //o id digitado chega como texto e o atoi converte pra int para realizar a busca
        imprimeCliente(cli);
    }else{
        printf("ID nao encontrado\n");
    }
} //esse consultaID copia os dados do contato e imprime na tela


void editarDados(LISTA *li){
    CLIENTE cli;

    char buf[20];

    printf("ID a editar: ");

    lerCampos(buf, sizeof(buf));

    int id = atoi(buf);

    if(!consultaID(li, id, &cli)){ //chama a função de consultar o id pra garantir se realmente é valido antes da edição
        printf("ID nao encontrado\n");
        return;
    }

    //se for validado pela consulta pede os novos dados
    printf("Dados atuais:");
    imprimeCliente(cli); //imrpime os dados atuais

    printf("\nDigite os novos dados:\n");
    lerCliente(&cli, 0); //chama a função com a estrutura da lista

    if(editaContato(li, id, cli)){
        printf("Contato atualizado!\n");
    } //insere e atualiza o contato com o dado digitado
}

    void listarDados(LISTA *li){
    if(listaVazia(li)){
        printf("A lista esta vazia\n");
    }else{
        listaTodos(li);
    }
}

void salvarSair(LISTA *li){
    if(salvaLista(li, ARQUIVO)){
        printf("Lista salva. Encerrando.\n"); //chama função que detecta se o arquivo conseguiu ser aberto e salva a lista de dados
    }
}

int main(){

    LISTA *li = NULL; //aloca memória o ponteiro pro nó e inicia null

   if((li = criaLista()) == NULL){
        abortaPrograma();
   } //se não conseguir alocar memoria, encerra o programa


   carregaDados(li); //tenta ler o arquivo de contatos

   if(listaVazia(li)){
        carregaExemplos(li); //se nao havia contatos salvos, insere os contatos de exemplo
   }

   char buf[20]; //pega o que o usuariuo digitou no menu
    int op; //guarda em int o que ele digitou

    //laço do while pra manter o menu ativo
   do{
        menu(); //exibe o menu
        printf("Opcao: ");
        lerCampos(buf, sizeof(buf)); //pega o texto digitado no menu
        op = atoi(buf); //converte em int pra usar de referencia para as opções
        printf("\n");

        switch(op){
            case 1: insercaoLista(li);    break;
            case 2: listarDados(li);     break;
            case 3: consultarId(li);  break;
            case 4: buscarNome(li); break;
            case 5: editarDados(li);     break;
            case 6: removerId(li);    break;
            case 0: salvarSair(li); break; //salva a lista
            default: printf("Opcao invalida!\n");
        } //usa um switch pra fazer com que cada valor chame uma função correspondente a opção

        printf("\n");
        system("pause");   //pro usuario conseguir ler o resultado
        system("cls");     // apaga a tela antes de reexibir o menu
    }while(op != 0); //enquanto for diferente de 0, roda o menu em loop. no case 0 depois de salvar, o while é atendido e se encerra


    apagaLista(li); //libera todos nós
}
