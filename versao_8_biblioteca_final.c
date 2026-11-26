#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define TAM_TEXTO 120
/************************************************************/
/****STRUCTS****/
/****FILA*****/
typedef struct fila {
    int info;
    struct fila *prox;
} No_fila;
typedef struct {
    No_fila *inicio;
    No_fila *fim;
} Fila;
/****LIVRO****/
typedef struct Livro {
    int codigo;
    char descricao[TAM_TEXTO];
    int estoque;
    Fila fila;
    struct Livro *prox;
} Livro;
/****USUÁRIO****/
typedef struct Usuario {
    int codigo;
    char dados[TAM_TEXTO];
    int codigoLivroEmprestado;
    struct Usuario *prox;
} Usuario;
/****PILHA****/
typedef struct Historico {
    char operacao[TAM_TEXTO];
    int codigoLivro;
    int codigoUsuario;
    struct Historico *prox;
} Historico;
/************************************************************/
/****BUSCAR LIVRO PELO CÓDIGO****/
Livro *buscarLivro(Livro *livros, int codigoBuscado)
{
    Livro *aux = livros;
    while (aux != NULL) {
        if (aux->codigo == codigoBuscado) {
            return aux;
        }
        aux = aux->prox;
    }
    return NULL;
}
/************************************************************/
/****BUSCAR USUÁRIO PELO CÓDIGO****/
Usuario *buscarUsuario(Usuario *usuarios, int codigoBuscado)
{
    Usuario *aux = usuarios;
    while (aux != NULL) {
        if (aux->codigo == codigoBuscado) {
            return aux;
        }
        aux = aux->prox;
    }
    return NULL;
}
/************************************************************/
/****CADASTRAR UM LIVRO****/
Livro *cadastrarLivro(Livro *livros)
{
    Livro novoLivro;
    printf("Codigo do livro: ");
    if (scanf("%d", &novoLivro.codigo) != 1) {
        printf("Codigo invalido.\n");
        return livros;
    }
    if (novoLivro.codigo <= 0) {
        printf("O codigo deve ser maior que zero.\n");
        return livros;
    }
    if (buscarLivro(livros, novoLivro.codigo) != NULL) {
        printf("Esse codigo de livro ja esta cadastrado.\n");
        return livros;
    }
    printf("Estoque do livro: ");
    if (scanf("%d", &novoLivro.estoque) != 1) {
        printf("Estoque invalido.\n");
        return livros;
    }
    if (novoLivro.estoque < 0) {
        printf("O estoque nao pode ser negativo.\n");
        return livros;
    }
    getchar();
    printf("Descricao do livro: ");
    if (fgets(novoLivro.descricao, TAM_TEXTO, stdin) == NULL) {
        printf("Nao foi possivel ler os dados.\n");
        return livros;
    }
    novoLivro.fila.inicio = NULL;
    novoLivro.fila.fim = NULL;
    Livro *novo = (Livro*) malloc(sizeof(Livro));
    if (novo == NULL) {
        printf("Nao foi possivel alocar memoria.\n");
        return livros;
    }
    novo->codigo = novoLivro.codigo;
    strcpy(novo->descricao, novoLivro.descricao);
    novo->estoque = novoLivro.estoque;
    novo->fila.inicio = NULL;
    novo->fila.fim = NULL;
    novo->prox = NULL;
    if (livros == NULL) {
        livros = novo;
    } else {
        Livro *aux = livros;
        while (aux->prox != NULL) {
            aux = aux->prox;
        }
        aux->prox = novo;
    }
    printf("Livro cadastrado com sucesso.\n");
    return livros;
}
/************************************************************/
/****FUNÇÃO PARA CADASTRAR USUÁRIO****/
Usuario *cadastrarUsuario(Usuario *usuarios)
{
    Usuario novoUsuario;
    printf("Codigo do usuario: ");
    if (scanf("%d", &novoUsuario.codigo) != 1) {
        printf("Codigo invalido.\n");
        return usuarios;
    }
    if (novoUsuario.codigo <= 0) {
        printf("O codigo deve ser maior que zero.\n");
        return usuarios;
    }
    if (buscarUsuario(usuarios, novoUsuario.codigo) != NULL) {
        printf("Esse codigo de usuario ja esta cadastrado.\n");
        return usuarios;
    }
    getchar();
    printf("Dados do usuario: ");
    if (fgets(novoUsuario.dados, TAM_TEXTO, stdin) == NULL) {
        printf("Nao foi possivel ler os dados.\n");
        return usuarios;
    }
    novoUsuario.codigoLivroEmprestado = -1;
    Usuario *novo = (Usuario*) malloc(sizeof(Usuario));
    if (novo == NULL) {
        printf("Nao foi possivel alocar memoria.\n");
        return usuarios;
    }
    novo->codigo = novoUsuario.codigo;
    strcpy(novo->dados, novoUsuario.dados);
    novo->codigoLivroEmprestado = novoUsuario.codigoLivroEmprestado;
    novo->prox = NULL;
    if (usuarios == NULL) {
        usuarios = novo;
    } else {
        Usuario *aux = usuarios;
        while (aux->prox != NULL) {
            aux = aux->prox;
        }
        aux->prox = novo;
    }
    printf("Usuario cadastrado com sucesso.\n");
    return usuarios;
}
/************************************************************/
/****LISTAR LIVROS****/
void listarLivros(Livro *livros)
{
    if (livros == NULL) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }
    printf("\n--- LIVROS CADASTRADOS ---\n");
    Livro *aux = livros;
    while (aux != NULL) {
        printf("\nCodigo: %d\n", aux->codigo);
        printf("Descricao: %s", aux->descricao);
        printf("Estoque: %d\n", aux->estoque);
        aux = aux->prox;
    }
}
/************************************************************/
/****FUNÇÃO LISTAR USUÁRIOS****/
void listarUsuarios(Usuario *usuarios)
{
    if (usuarios == NULL) {
        printf("Nenhum usuario cadastrado.\n");
        return;
    }
    printf("\n--- USUARIOS CADASTRADOS ---\n");
    Usuario *aux = usuarios;
    while (aux != NULL) {
        printf("\nCodigo: %d\n", aux->codigo);
        printf("Dados: %s", aux->dados);
        printf("Codigo do livro emprestado: %d\n",
               aux->codigoLivroEmprestado);
        aux = aux->prox;
    }
}
/************************************************************/
/****CALCULAR QUANTIDADE DE EXEMPLARES****/
int calcularQtdExemplares(Livro *livros)
{
    int total = 0;
    Livro *aux = livros;
    while (aux != NULL) {
        total = total + aux->estoque;
        aux = aux->prox;
    }
    return total;
}
/************************************************************/
/****DISPONIBILIDADE DO LIVRO****/
int disponibilidadeLivro(int estoque)
{
    if (estoque > 0) {
        return 1;
    }
    return 0;
}
/************************************************************/
/****ALTERAR ESTOQUE****/
void alterarEstoque(Livro *livro, int valor)
{
    livro->estoque = valor;
}
/************************************************************/
/****REGISTRAR EMPRÉSTIMO****/
void registrarEmprestimo(Usuario *usuario, int codigoLivro)
{
    usuario->codigoLivroEmprestado = codigoLivro;
}
/************************************************************/
/****ENCERRAR EMPRÉSTIMO****/
void encerrarEmprestimo(Usuario *usuario)
{
    usuario->codigoLivroEmprestado = -1;
}
/************************************************************/
/****EMPRESTAR LIVRO****/
int emprestarLivro(Livro *livro, Usuario *usuario)
{
    if (disponibilidadeLivro(livro->estoque) == 0) {
        return 0;
    }
    if (usuario->codigoLivroEmprestado != -1) {
        return 0;
    }
    // Verifica se existe outro usuario aguardando o livro
    if (livro->fila.inicio != NULL && livro->fila.inicio->info != usuario->codigo) {
        return 0;
    }
    alterarEstoque(livro, livro->estoque - 1);
    registrarEmprestimo(usuario, livro->codigo);
    return 1;
}
/************************************************************/
/****DEVOLVER LIVRO****/
int devolverLivro(Livro *livro, Usuario *usuario)
{
    if (usuario->codigoLivroEmprestado == -1) {
        return 0;
    }
    if (usuario->codigoLivroEmprestado != livro->codigo) {
        return 0;
    }
    alterarEstoque(livro, livro->estoque + 1);
    encerrarEmprestimo(usuario);
    return 1;
}
/************************************************************/
/****VERIFICAR FILA VAZIA****/
int filaVazia(Fila *fila)
{
    return fila->inicio == NULL;
}
/************************************************************/
/****INSERIR NA FILA****/
int inserirNaFila(Fila *fila, int codigoUsuario)
{
    No_fila *aux = fila->inicio;
    while (aux != NULL) {
        if (aux->info == codigoUsuario) {
            printf("Usuario ja esta na fila.\n");
            return 0;
        }
        aux = aux->prox;
    }
    No_fila *novo = (No_fila*) malloc(sizeof(No_fila));
    if (novo == NULL) {
        printf("Nao foi possivel alocar memoria.\n");
        return 0;
    }
    novo->info = codigoUsuario;
    novo->prox = NULL;
    // Insere o usuario no final da fila
    if (filaVazia(fila)) {
        fila->inicio = novo;
    } else {
        fila->fim->prox = novo;
    }
    fila->fim = novo;
    return 1;
}
/************************************************************/
/****REMOVER DA FILA****/
void removerDaFila(Fila *fila)
{
    if (filaVazia(fila)) {
        return;
    }
    No_fila *aux = fila->inicio;
    fila->inicio = aux->prox;
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }
    free(aux);
}
/************************************************************/
/****CONSULTAR FILA DE ESPERA****/
void consultarFila(Fila *fila)
{
    if (filaVazia(fila)) {
        printf("Fila vazia.\n");
        return;
    }
    No_fila *aux = fila->inicio;
    printf("\n--- FILA DE ESPERA ---\n");
    while (aux != NULL) {
        printf("Codigo do usuario: %d\n", aux->info);
        aux = aux->prox;
    }
}
/************************************************************/
/****PRÓXIMO USUÁRIO DA FILA****/
void proximoDaFila(Livro *livro)
{
    if (!filaVazia(&livro->fila)) {
        printf("Proximo usuario da fila: %d\n", livro->fila.inicio->info);
    }
}
/************************************************************/
/****CONSULTAR EMPRÉSTIMOS****/
void consultarEmprestimos(Usuario *usuarios)
{
    int encontrou = 0;
    Usuario *aux = usuarios;
    while (aux != NULL) {
        if (aux->codigoLivroEmprestado != -1) {
            printf("Usuario: %d - Livro emprestado: %d\n",
                   aux->codigo, aux->codigoLivroEmprestado);
            encontrou = 1;
        }
        aux = aux->prox;
    }
    if (encontrou == 0) {
        printf("Nenhum emprestimo registrado.\n");
    }
}
/************************************************************/
/****EMPILHAR HISTÓRICO****/
Historico *empilharHistorico(Historico *historico, char operacao[], int codigoLivro, int codigoUsuario)
{
    Historico *aux = (Historico*) malloc(sizeof(Historico));
    if (aux == NULL) {
        printf("Nao foi possivel registrar o historico.\n");
        return historico;
    }
    strcpy(aux->operacao, operacao);
    aux->codigoLivro = codigoLivro;
    aux->codigoUsuario = codigoUsuario;
    aux->prox = historico;
    return aux;
}
/************************************************************/
/****MOSTRAR HISTÓRICO****/
void mostrarHistorico(Historico *historico)
{
    Historico *aux = historico;
    if (aux == NULL) {
        printf("Historico vazio.\n");
    }
    while (aux != NULL) {
        printf("%s", aux->operacao);
        if (aux->codigoLivro != -1) {
            printf(" - Livro: %d", aux->codigoLivro);
        }
        if (aux->codigoUsuario != -1) {
            printf(" - Usuario: %d", aux->codigoUsuario);
        }
        printf("\n");
        aux = aux->prox;
    }
}
/************************************************************/
/****LIBERAR MEMÓRIA****/
void liberarMemoria(Livro *livros, Usuario *usuarios, Historico *historico)
{
    while (livros != NULL) {
        Livro *aux = livros;
        while (!filaVazia(&aux->fila)) {
            removerDaFila(&aux->fila);
        }
        livros = livros->prox;
        free(aux);
    }
    while (usuarios != NULL) {
        Usuario *aux = usuarios;
        usuarios = usuarios->prox;
        free(aux);
    }
    while (historico != NULL) {
        Historico *aux = historico;
        historico = historico->prox;
        free(aux);
    }
}
/************************************************************/
/****FUNÇÃO MAIN****/
int main()
{
    Livro *livros = NULL; // Struct Livros
    Usuario *usuarios = NULL; // Struct Usuários
    Historico *historico = NULL; // Struct Historico
    int opcao = -1;
    int codigoLivro;
    int codigoUsuario;
    Livro *livro;
    Usuario *usuario;
    int novoEstoque;
    int reserva;
    while (opcao != 0) {
        printf("\n--- SISTEMA DA BIBLIOTECA ---\n");
        printf("1 - Cadastrar livro\n");
        printf("2 - Cadastrar usuario\n");
        printf("3 - Listar livros\n");
        printf("4 - Buscar livro\n");
        printf("5 - Emprestar livro\n");
        printf("6 - Devolver livro\n");
        printf("7 - Listar usuarios\n");
        printf("8 - Buscar usuario\n");
        printf("9 - Alterar estoque\n");
        printf("10 - Consultar fila de espera\n");
        printf("11 - Consultar emprestimos\n");
        printf("12 - Exibir historico\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        if (scanf("%d", &opcao) != 1) {
            while (getchar() != '\n') {
            }
            opcao = -1;
        }
        if (opcao == 1) {
            Livro *ultimo = livros;
            while (ultimo != NULL && ultimo->prox != NULL) {
                ultimo = ultimo->prox;
            }
            livros = cadastrarLivro(livros);
            Livro *novo;
            if (ultimo == NULL) {
                novo = livros;
            } else {
                novo = ultimo->prox;
            }
            if (novo != NULL) {
                historico = empilharHistorico(historico, "Cadastro de livro", novo->codigo, -1);
            }
        } else if (opcao == 2) {
            Usuario *ultimo = usuarios;
            while (ultimo != NULL && ultimo->prox != NULL) {
                ultimo = ultimo->prox;
            }
            usuarios = cadastrarUsuario(usuarios);
            Usuario *novo;
            if (ultimo == NULL) {
                novo = usuarios;
            } else {
                novo = ultimo->prox;
            }
            if (novo != NULL) {
                historico = empilharHistorico(historico, "Cadastro de usuario", -1, novo->codigo);
            }
        } else if (opcao == 3) {
            listarLivros(livros);
            printf("Total de exemplares disponiveis: %d\n",
                   calcularQtdExemplares(livros));
        } else if (opcao == 4) {
            printf("Codigo do livro: ");
            if (scanf("%d", &codigoLivro) != 1) {
                printf("Codigo invalido.\n");
            } else {
                livro = buscarLivro(livros, codigoLivro);
                if (livro == NULL) {
                    printf("Livro nao encontrado.\n");
                } else {
                    printf("Codigo: %d\n", livro->codigo);
                    printf("Descricao: %s", livro->descricao);
                    printf("Estoque: %d\n", livro->estoque);
                }
            }
        } else if (opcao == 5) {
            printf("Codigo do livro: ");
            if (scanf("%d", &codigoLivro) != 1) {
                printf("Codigo invalido.\n");
            } else {
                printf("Codigo do usuario: ");
                if (scanf("%d", &codigoUsuario) != 1) {
                    printf("Codigo invalido.\n");
                } else {
                    livro = buscarLivro(livros, codigoLivro);
                    usuario = buscarUsuario(usuarios, codigoUsuario);
                    if (livro == NULL || usuario == NULL) {
                        printf("Livro ou usuario nao encontrado.\n");
                    } else if (emprestarLivro(livro, usuario) == 1) {
                        if (!filaVazia(&livro->fila)) {
                            removerDaFila(&livro->fila);
                        }
                        printf("Emprestimo realizado.\n");
                        historico = empilharHistorico(historico, "Emprestimo", codigoLivro, codigoUsuario);
                    } else if (livro->estoque == 0 || !filaVazia(&livro->fila)) {
                        printf("Livro indisponivel para este usuario. Entrar na fila? (1 - Sim / 0 - Nao): ");
                        reserva = -1;
                        if (scanf("%d", &reserva) == 1 && reserva == 1) {
                            if (inserirNaFila(&livro->fila, codigoUsuario)) {
                                printf("Usuario inserido na fila.\n");
                            }
                        } else if (reserva != 0) {
                            printf("Opcao invalida.\n");
                        }
                    } else {
                        printf("Nao foi possivel realizar o emprestimo.\n");
                    }
                }
            }
        } else if (opcao == 6) {
            printf("Codigo do livro: ");
            if (scanf("%d", &codigoLivro) != 1) {
                printf("Codigo invalido.\n");
            } else {
                printf("Codigo do usuario: ");
                if (scanf("%d", &codigoUsuario) != 1) {
                    printf("Codigo invalido.\n");
                } else {
                    livro = buscarLivro(livros, codigoLivro);
                    usuario = buscarUsuario(usuarios, codigoUsuario);
                    if (livro == NULL || usuario == NULL) {
                        printf("Livro ou usuario nao encontrado.\n");
                    } else if (devolverLivro(livro, usuario) == 1) {
                        printf("Devolucao realizada.\n");
                        proximoDaFila(livro);
                        historico = empilharHistorico(historico, "Devolucao", codigoLivro, codigoUsuario);
                    } else {
                        printf("Nao foi possivel realizar a devolucao.\n");
                    }
                }
            }
        } else if (opcao == 7) {
            listarUsuarios(usuarios);
        } else if (opcao == 8) {
            printf("Codigo do usuario: ");
            if (scanf("%d", &codigoUsuario) != 1) {
                printf("Codigo invalido.\n");
            } else {
                usuario = buscarUsuario(usuarios, codigoUsuario);
                if (usuario == NULL) {
                    printf("Usuario nao encontrado.\n");
                } else {
                    printf("Codigo: %d\n", usuario->codigo);
                    printf("Dados: %s", usuario->dados);
                    printf("Codigo do livro emprestado: %d\n", usuario->codigoLivroEmprestado);
                }
            }
        } else if (opcao == 9) {
            printf("Codigo do livro: ");
            if (scanf("%d", &codigoLivro) != 1) {
                printf("Codigo invalido.\n");
            } else {
                livro = buscarLivro(livros, codigoLivro);
                if (livro == NULL) {
                    printf("Livro nao encontrado.\n");
                } else {
                    printf("Novo estoque: ");
                    if (scanf("%d", &novoEstoque) != 1 || novoEstoque < 0) {
                        printf("Estoque invalido.\n");
                    } else {
                        alterarEstoque(livro, novoEstoque);
                        printf("Estoque atualizado para %d.\n", livro->estoque);
                        if (novoEstoque > 0) {
                            proximoDaFila(livro);
                        }
                    }
                }
            }
        } else if (opcao == 10) {
            printf("Codigo do livro: ");
            if (scanf("%d", &codigoLivro) != 1) {
                printf("Codigo invalido.\n");
            } else {
                livro = buscarLivro(livros, codigoLivro);
                if (livro == NULL) {
                    printf("Livro nao encontrado.\n");
                } else {
                    consultarFila(&livro->fila);
                }
            }
        } else if (opcao == 11) {
            consultarEmprestimos(usuarios);
        } else if (opcao == 12) {
            mostrarHistorico(historico);
        } else if (opcao == 0) {
            printf("Programa encerrado.\n");
        } else {
            printf("Opcao invalida.\n");
        }
    }
    liberarMemoria(livros, usuarios, historico);
    return 0;
}
