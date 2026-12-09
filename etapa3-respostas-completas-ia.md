# Anexo – Respostas completas da IA (Etapa 3)

Respostas copiadas sem cortes. Em cada módulo: primeiro a resposta ao prompt v1, depois a resposta ao prompt v2.


---

## Módulo 1 – Estrutura base e menu principal

### Resposta ao prompt v1

Aqui está o menu principal em C, com a estrutura de produtos e alguns produtos de exemplo já cadastrados. Os submenus ainda são só "esqueletos" (mensagem de "em desenvolvimento"), menos Produtos, que já lista o estoque.

```c
#include <stdio.h>
#include <string.h>

#define MAX_PRODUTOS 100
#define TAM_NOME     50
#define TAM_CATEG    30

/* Estrutura de um produto */
typedef struct {
    int   codigo;
    char  nome[TAM_NOME];
    char  categoria[TAM_CATEG];
    float preco_compra;   /* custo */
    float preco_venda;
    int   estoque;
} Produto;

/* "Banco de dados" em memória */
Produto produtos[MAX_PRODUTOS];
int total_produtos = 0;

/* Cadastra um produto no vetor. Retorna 1 se deu certo, 0 se estiver cheio. */
int adicionar_produto(int codigo, const char *nome, const char *categoria,
                      float preco_compra, float preco_venda, int estoque) {
    if (total_produtos >= MAX_PRODUTOS) return 0;

    Produto *p = &produtos[total_produtos++];
    p->codigo = codigo;
    strncpy(p->nome, nome, TAM_NOME - 1);
    p->nome[TAM_NOME - 1] = '\0';
    strncpy(p->categoria, categoria, TAM_CATEG - 1);
    p->categoria[TAM_CATEG - 1] = '\0';
    p->preco_compra = preco_compra;
    p->preco_venda  = preco_venda;
    p->estoque      = estoque;
    return 1;
}

/* Produtos de exemplo */
void carregar_produtos_exemplo(void) {
    adicionar_produto(1, "Whey Protein 900g",   "Proteina",     90.00f, 149.90f, 25);
    adicionar_produto(2, "Creatina 300g",       "Creatina",     55.00f,  99.90f, 40);
    adicionar_produto(3, "BCAA 120 caps",       "Aminoacidos",  30.00f,  59.90f, 30);
    adicionar_produto(4, "Pre-Treino 300g",     "Pre-Treino",   60.00f, 109.90f, 18);
    adicionar_produto(5, "Hipercalorico 3kg",   "Massa",        70.00f, 119.90f, 12);
    adicionar_produto(6, "Multivitaminico 60c", "Vitaminas",    20.00f,  44.90f, 50);
    adicionar_produto(7, "Coqueteleira 600ml",  "Acessorios",    8.00f,  24.90f, 60);
}

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausar(void) {
    printf("\nPressione ENTER para voltar ao menu...");
    getchar();
}

void listar_produtos(void) {
    printf("\n=== PRODUTOS ===\n");
    printf("%-4s %-22s %-14s %10s %10s %8s\n",
           "Cod", "Nome", "Categoria", "Compra", "Venda", "Estoque");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < total_produtos; i++) {
        Produto *p = &produtos[i];
        printf("%-4d %-22s %-14s %10.2f %10.2f %8d\n",
               p->codigo, p->nome, p->categoria,
               p->preco_compra, p->preco_venda, p->estoque);
    }
}

/* Telas ainda por implementar */
void menu_produtos(void)   { listar_produtos(); pausar(); }
void menu_clientes(void)   { printf("\n[Clientes] em desenvolvimento...\n");   pausar(); }
void menu_compra(void)     { printf("\n[Compra] em desenvolvimento...\n");     pausar(); }
void menu_venda(void)      { printf("\n[Venda] em desenvolvimento...\n");      pausar(); }
void menu_brinde(void)     { printf("\n[Brinde] em desenvolvimento...\n");     pausar(); }
void menu_despesas(void)   { printf("\n[Despesas] em desenvolvimento...\n");   pausar(); }
void menu_relatorios(void) { printf("\n[Relatorios] em desenvolvimento...\n"); pausar(); }

void exibir_menu(void) {
    printf("\n==============================\n");
    printf("   LOJA DE SUPLEMENTOS\n");
    printf("==============================\n");
    printf(" 1 - Produtos\n");
    printf(" 2 - Clientes\n");
    printf(" 3 - Compra\n");
    printf(" 4 - Venda\n");
    printf(" 5 - Brinde\n");
    printf(" 6 - Despesas\n");
    printf(" 7 - Relatorios\n");
    printf(" 0 - Sair\n");
    printf("------------------------------\n");
    printf("Escolha uma opcao: ");
}

int main(void) {
    int opcao;

    carregar_produtos_exemplo();

    do {
        exibir_menu();

        if (scanf("%d", &opcao) != 1) {   /* entrada invalida (letras etc.) */
            limpar_buffer();
            opcao = -1;
        } else {
            limpar_buffer();
        }

        switch (opcao) {
            case 1: menu_produtos();   break;
            case 2: menu_clientes();   break;
            case 3: menu_compra();     break;
            case 4: menu_venda();      break;
            case 5: menu_brinde();     break;
            case 6: menu_despesas();   break;
            case 7: menu_relatorios(); break;
            case 0: printf("\nEncerrando o sistema. Ate logo!\n"); break;
            default: printf("\nOpcao invalida! Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}
```

**Como compilar e rodar:**
```
gcc loja.c -o loja
./loja
```

**Pontos principais:**
- `Produto` é a struct com código, nome, categoria, preço de compra, preço de venda e estoque. Os produtos ficam no vetor global `produtos[]`, com `total_produtos` controlando quantos existem.
- `adicionar_produto()` serve tanto para os exemplos quanto para o cadastro real depois. Ela usa `strncpy` para não estourar o tamanho dos textos e avisa quando o vetor está cheio.
- `carregar_produtos_exemplo()` cadastra 7 itens ao iniciar.
- O menu usa `do...while` com `switch`, e a leitura trata entrada inválida (como digitar uma letra) sem travar.
- Cada opção chama uma função própria, então dá para ir implementando uma por vez. Por enquanto só "Produtos" faz algo, listando o estoque em tabela.

Quando quiser, posso seguir com o cadastro/edição de produtos, ou com Clientes, Compra e Venda (que mexem no estoque), ou ainda com salvar os dados em arquivo para não perder tudo ao fechar o programa.

### Resposta ao prompt v2

## 1. Resumo do módulo

Este módulo monta a base do "PAL Simplificado". Ele define as constantes, os vetores globais paralelos e os acumuladores. Cria três produtos de demonstração e mostra o menu principal num laço do-while com switch. As opções 1 a 7 chamam funções vazias (stubs) que mostram "Em construção". A opção 8 pede confirmação (S/N) e avisa que os dados serão perdidos. Letras ou números fora da faixa mostram "Opção inválida" sem travar o programa.

## 2. Código completo (arquivo pal.c)

```c
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/* ===================== CONSTANTES ===================== */
#define MAX_PRODUTOS   50
#define MAX_CLIENTES   50
#define MAX_DESPESAS   100
#define MAX_MOV        200
#define TAXA_CARTAO    0.05
#define MARGEM_PADRAO  40

/* ============ VETORES GLOBAIS: PRODUTOS ============ */
/* Todos os vetores usam o MESMO índice: o produto 0 está em codigo[0], nome[0], marca[0]... */
int   codigo[MAX_PRODUTOS];
char  nome[MAX_PRODUTOS][50];
char  marca[MAX_PRODUTOS][30];
float preco[MAX_PRODUTOS];
float custoMedio[MAX_PRODUTOS];
int   estoque[MAX_PRODUTOS];
int   estoqueMinimo[MAX_PRODUTOS];
int   ativo[MAX_PRODUTOS];            /* 1 = ativo, 0 = inativo */
int   totalProdutos = 0;              /* quantos produtos já foram cadastrados */
int   proximoCodigoProduto = 1;       /* código que o próximo produto receberá */

/* ============ VETORES GLOBAIS: CLIENTES ============ */
int   codigoCliente[MAX_CLIENTES];
char  nomeCliente[MAX_CLIENTES][50];
char  telefoneCliente[MAX_CLIENTES][12];   /* 11 dígitos + '\0' */
int   totalClientes = 0;

/* ============ VETORES GLOBAIS: DESPESAS ============ */
char  descricaoDespesa[MAX_DESPESAS][50];
float valorDespesa[MAX_DESPESAS];
int   categoriaDespesa[MAX_DESPESAS];
int   totalDespesas = 0;

/* ========== VETORES GLOBAIS: MOVIMENTAÇÕES ========== */
int   notaMov[MAX_MOV];
int   tipoMov[MAX_MOV];               /* 1 = COMPRA, 2 = VENDA, 3 = BRINDE */
int   indiceProdutoMov[MAX_MOV];      /* posição do produto nos vetores de produtos */
int   quantidadeMov[MAX_MOV];
float valorMov[MAX_MOV];
int   totalMov = 0;

/* ================= ACUMULADORES ================= */
float faturamento = 0;
float cmv = 0;                        /* custo da mercadoria vendida */
float totalCompras = 0;
float totalDespesasValor = 0;
float saldoCaixa = 0;
int   proximaNotaEntrada = 1;
int   proximaNotaSaida = 1;

/* ============ VARIÁVEIS DE CONTROLE ============ */
int saidaConfirmada = 0;              /* vira 1 quando o usuário confirma a saída */
int indiceEncontrado = -1;            /* resultado de buscas (usado nos próximos módulos) */

/* Limpa o que sobrou no buffer do teclado (até o ENTER) */
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* não faz nada: só descarta os caracteres */
    }
}

/* ======= STUBS: serão preenchidos nos próximos módulos ======= */
void menuProdutos(void) {
    printf("\n[Produtos] Em construção.\n");
}

void menuClientes(void) {
    printf("\n[Clientes] Em construção.\n");
}

void registrarCompra(void) {
    printf("\n[Compra] Em construção.\n");
}

void registrarVenda(void) {
    printf("\n[Venda] Em construção.\n");
}

void registrarBrinde(void) {
    printf("\n[Brinde] Em construção.\n");
}

void menuDespesas(void) {
    printf("\n[Despesas] Em construção.\n");
}

void menuRelatorios(void) {
    printf("\n[Relatórios] Em construção.\n");
}

/* Cadastra 3 produtos de exemplo, já ativos */
void carregarDemonstracao(void) {
    /* Produto 1: Whey Protein */
    codigo[totalProdutos] = proximoCodigoProduto;
    strcpy(nome[totalProdutos], "Whey Protein");
    strcpy(marca[totalProdutos], "Max Titanium");
    preco[totalProdutos] = 129.90;
    custoMedio[totalProdutos] = 80.00;
    estoque[totalProdutos] = 20;
    estoqueMinimo[totalProdutos] = 5;
    ativo[totalProdutos] = 1;
    proximoCodigoProduto++;
    totalProdutos++;

    /* Produto 2: Creatina */
    codigo[totalProdutos] = proximoCodigoProduto;
    strcpy(nome[totalProdutos], "Creatina");
    strcpy(marca[totalProdutos], "Growth");
    preco[totalProdutos] = 79.90;
    custoMedio[totalProdutos] = 45.00;
    estoque[totalProdutos] = 15;
    estoqueMinimo[totalProdutos] = 4;
    ativo[totalProdutos] = 1;
    proximoCodigoProduto++;
    totalProdutos++;

    /* Produto 3: Pré-treino */
    codigo[totalProdutos] = proximoCodigoProduto;
    strcpy(nome[totalProdutos], "Pré-treino");
    strcpy(marca[totalProdutos], "Integralmedica");
    preco[totalProdutos] = 99.90;
    custoMedio[totalProdutos] = 60.00;
    estoque[totalProdutos] = 10;
    estoqueMinimo[totalProdutos] = 3;
    ativo[totalProdutos] = 1;
    proximoCodigoProduto++;
    totalProdutos++;
}

/* Mostra o menu principal */
void mostrarMenu(void) {
    printf("\n========== PAL SIMPLIFICADO ==========\n");
    printf("1 - Produtos\n");
    printf("2 - Clientes\n");
    printf("3 - Compra\n");
    printf("4 - Venda\n");
    printf("5 - Brinde\n");
    printf("6 - Despesas\n");
    printf("7 - Relatórios\n");
    printf("8 - Sair\n");
    printf("======================================\n");
    printf("Escolha uma opção: ");
}

/* Pede confirmação para sair; só marca saidaConfirmada = 1 com S ou s */
void confirmarSaida(void) {
    char resposta;

    printf("\nATENÇÃO: o sistema não grava arquivos. Todos os dados serão perdidos!\n");
    printf("Deseja realmente sair? (S/N): ");
    if (scanf(" %c", &resposta) != 1) {
        /* entrada encerrada (EOF): evita laço infinito */
        saidaConfirmada = 1;
        return;
    }
    limparBuffer();

    if (resposta == 'S' || resposta == 's') {
        saidaConfirmada = 1;
        printf("Encerrando o sistema. Até logo!\n");
    } else {
        printf("Saída cancelada. Voltando ao menu.\n");
    }
}

int main(void) {
    int opcao = 0;
    int retorno;

    /* Os acumuladores já foram zerados na declaração (variáveis globais).
       Aqui só carregamos os dados de exemplo. */
    carregarDemonstracao();
    printf("%d produtos de demonstração carregados.\n", totalProdutos);

    do {
        mostrarMenu();
        retorno = scanf("%d", &opcao);

        if (retorno == EOF) {
            /* entrada encerrada: sai sem travar */
            printf("\nEntrada encerrada. Saindo...\n");
            return 0;
        }
        if (retorno != 1) {
            /* o usuário digitou letra/símbolo: scanf não leu nenhum número */
            opcao = 0;
        }
        limparBuffer();   /* descarta o que sobrou na linha */

        switch (opcao) {
            case 1: menuProdutos();    break;
            case 2: menuClientes();    break;
            case 3: registrarCompra(); break;
            case 4: registrarVenda();  break;
            case 5: registrarBrinde(); break;
            case 6: menuDespesas();    break;
            case 7: menuRelatorios();  break;
            case 8: confirmarSaida();  break;
            default:
                printf("\nOpção inválida! Digite um número de 1 a 8.\n");
        }
    } while (!(opcao == 8 && saidaConfirmada == 1));

    return 0;
}
```

Para compilar: `gcc -Wall pal.c -o pal`

Observação: se os acentos saírem estranhos no seu terminal (comum no Windows), use `system("chcp 65001")` só se a sua turma já tiver visto `stdlib.h`. Caso contrário, troque por texto sem acento nos printf.

## 3. Explicação das partes principais

- **#define**: cria constantes antes da compilação. Se o limite mudar, você altera em um só lugar. Os vetores usam esses nomes no tamanho.
- **Vetores paralelos**: o produto "i" tem seus dados em `codigo[i]`, `nome[i]`, `marca[i]`, `preco[i]` e assim por diante. O índice é o que liga tudo. Por isso `nome` é uma matriz de char: cada linha é um texto de até 49 caracteres mais o `'\0'`.
- **telefoneCliente com 12 posições**: 11 dígitos mais o `'\0'` final.
- **Acumuladores**: variáveis globais já nascem com zero. Eu escrevi `= 0` mesmo assim, para ficar claro no fluxograma ("zerar acumuladores"). As notas começam em 1.
- **carregarDemonstracao**: usa `totalProdutos` como a próxima posição livre. Ela grava os dados, incrementa o código e depois o total. `strcpy` é necessário porque não se atribui texto a vetor de char com `=`.
- **limparBuffer**: o `scanf` deixa o ENTER no buffer. A função lê e descarta caracteres até o `'\n'`. Isso evita que sobras atrapalhem a próxima leitura.
- **Validação da opção**: `scanf` devolve quantos valores conseguiu ler. Se não devolveu 1 (o usuário digitou letra), colocamos `opcao = 0`, que cai no `default` do switch. Assim o programa não trava num laço infinito.
- **Condição do do-while**: `!(opcao == 8 && saidaConfirmada == 1)` repete o menu enquanto NÃO for (opção 8 E saída confirmada). É exatamente o "ATÉ" do fluxograma. Se o usuário responder N, `saidaConfirmada` continua 0 e o menu volta.
- **confirmarSaida**: como a função não tem parâmetros nem retorno, ela avisa o resultado pela variável global `saidaConfirmada`. O `" %c"` (com espaço antes) ignora ENTER e espaços sobrando.
- **Caso EOF**: se o teclado for fechado (Ctrl+D, ou arquivo redirecionado acabando), o `scanf` devolve EOF. Tratamos isso para o programa não ficar repetindo "Opção inválida" para sempre.
- **Limitação conhecida**: digitar "3abc" é lido como 3. O restante é descartado pelo `limparBuffer`. Se o professor exigir rejeitar isso, dá para ler com `fgets` e validar com `isdigit`. Me avise e eu mostro essa versão.

## 4. Testes que você deve fazer

1. Ao abrir, deve aparecer "3 produtos de demonstração carregados." e o menu.
2. Digite 1, 2, 3, 4, 5, 6 e 7, um de cada vez. Cada um deve mostrar a mensagem "Em construção" correspondente e voltar ao menu.
3. Digite 0, 9 e -1. Deve aparecer "Opção inválida".
4. Digite `abc` e depois `x`. Deve mostrar "Opção inválida" uma vez por entrada, sem repetir sozinho nem travar (caso de borda: letras no lugar de número).
5. Pressione só ENTER. O scanf espera o próximo valor; digite um número e confira que o menu segue normal.
6. Digite `3 4` (dois números na mesma linha). Deve executar só a opção 3, e o 4 é descartado.
7. Digite 8 e responda `N`. Deve voltar ao menu com "Saída cancelada".
8. Digite 8 e responda `x` ou `2`. Qualquer resposta que não seja S ou s cancela a saída.
9. Digite 8 e responda `s` (minúsculo). Deve sair. Repita com `S` maiúsculo.
10. Compile com `gcc -Wall pal.c -o pal` e confirme que não aparece nenhum aviso.
11. Rode com `./pal < /dev/null` (entrada vazia) e confirme que o programa encerra sem laço infinito.

Quando estiver tudo validado, me envie o próximo módulo que quer desenvolver, junto com este código.


---

## Módulo 2 – Produtos

### Resposta ao prompt v1

Segue a parte de produtos em C (C99, sem dependências além da biblioteca padrão), em um único arquivo `produtos.c` com um menu simples para testar.

```c
/* produtos.c - Módulo de produtos de um sistema de estoque
 * Compilar: gcc -std=c99 -Wall -Wextra -o produtos produtos.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TAM_NOME  60
#define TAM_MARCA 40
#define ARQUIVO   "produtos.dat"

typedef struct {
    int    id;
    char   nome[TAM_NOME];
    char   marca[TAM_MARCA];
    double preco;          /* preço de venda */
    double custo;          /* custo de compra */
    int    estoque;
    int    estoque_minimo;
    int    ativo;          /* 1 = ativo, 0 = inativo */
} Produto;

typedef struct {
    Produto *itens;
    size_t   qtd;
    size_t   cap;
    int      prox_id;
} Cadastro;

/* ---------- Utilitários de entrada ---------- */

static void ler_linha(const char *prompt, char *dest, size_t tam) {
    printf("%s", prompt);
    if (!fgets(dest, (int)tam, stdin)) { dest[0] = '\0'; return; }
    size_t n = strlen(dest);
    if (n > 0 && dest[n - 1] == '\n') dest[n - 1] = '\0';
    else { int c; while ((c = getchar()) != '\n' && c != EOF); } /* descarta excesso */
}

static double ler_double(const char *prompt, double minimo) {
    char buf[64], *fim;
    for (;;) {
        ler_linha(prompt, buf, sizeof buf);
        for (char *p = buf; *p; p++) if (*p == ',') *p = '.'; /* aceita vírgula */
        double v = strtod(buf, &fim);
        if (fim != buf && *fim == '\0' && v >= minimo) return v;
        printf("Valor invalido (minimo %.2f). Tente de novo.\n", minimo);
    }
}

static int ler_int(const char *prompt, int minimo) {
    char buf[32], *fim;
    for (;;) {
        ler_linha(prompt, buf, sizeof buf);
        long v = strtol(buf, &fim, 10);
        if (fim != buf && *fim == '\0' && v >= minimo && v <= 1000000000L)
            return (int)v;
        printf("Valor invalido (inteiro >= %d). Tente de novo.\n", minimo);
    }
}

static int contem_ignorando_caso(const char *texto, const char *trecho) {
    size_t lt = strlen(trecho);
    if (lt == 0) return 1;
    for (; *texto; texto++) {
        size_t i = 0;
        while (i < lt && texto[i] &&
               tolower((unsigned char)texto[i]) == tolower((unsigned char)trecho[i]))
            i++;
        if (i == lt) return 1;
    }
    return 0;
}

/* ---------- Ciclo de vida ---------- */

static void cadastro_iniciar(Cadastro *c) {
    c->itens = NULL; c->qtd = 0; c->cap = 0; c->prox_id = 1;
}

static void cadastro_liberar(Cadastro *c) {
    free(c->itens);
    cadastro_iniciar(c);
}

/* ---------- Persistência ---------- */

static int cadastro_salvar(const Cadastro *c) {
    FILE *f = fopen(ARQUIVO, "wb");
    if (!f) return 0;
    int ok = fwrite(&c->prox_id, sizeof c->prox_id, 1, f) == 1 &&
             fwrite(&c->qtd, sizeof c->qtd, 1, f) == 1 &&
             (c->qtd == 0 || fwrite(c->itens, sizeof(Produto), c->qtd, f) == c->qtd);
    fclose(f);
    return ok;
}

static int cadastro_carregar(Cadastro *c) {
    FILE *f = fopen(ARQUIVO, "rb");
    if (!f) return 1; /* primeira execução: sem arquivo, tudo bem */
    size_t qtd;
    if (fread(&c->prox_id, sizeof c->prox_id, 1, f) != 1 ||
        fread(&qtd, sizeof qtd, 1, f) != 1) { fclose(f); return 0; }
    if (qtd > 0) {
        Produto *p = malloc(qtd * sizeof(Produto));
        if (!p || fread(p, sizeof(Produto), qtd, f) != qtd) {
            free(p); fclose(f); return 0;
        }
        c->itens = p; c->qtd = c->cap = qtd;
    }
    fclose(f);
    return 1;
}

/* ---------- Operações ---------- */

/* Retorna o id do novo produto, ou -1 em caso de erro. */
static int produto_cadastrar(Cadastro *c, const char *nome, const char *marca,
                             double preco, double custo,
                             int estoque, int estoque_minimo) {
    if (c->qtd == c->cap) {
        size_t nova = c->cap ? c->cap * 2 : 8;
        Produto *tmp = realloc(c->itens, nova * sizeof(Produto));
        if (!tmp) return -1;
        c->itens = tmp; c->cap = nova;
    }
    Produto *p = &c->itens[c->qtd++];
    memset(p, 0, sizeof *p);
    p->id = c->prox_id++;
    strncpy(p->nome, nome, TAM_NOME - 1);
    strncpy(p->marca, marca, TAM_MARCA - 1);
    p->preco = preco;
    p->custo = custo;
    p->estoque = estoque;
    p->estoque_minimo = estoque_minimo;
    p->ativo = 1;
    return p->id;
}

static Produto *produto_buscar_id(Cadastro *c, int id) {
    for (size_t i = 0; i < c->qtd; i++)
        if (c->itens[i].id == id) return &c->itens[i];
    return NULL;
}

static void imprimir_cabecalho(void) {
    printf("%-5s %-24s %-14s %10s %10s %7s %6s %-8s\n",
           "ID", "Nome", "Marca", "Preco", "Custo", "Estoq.", "Min.", "Situacao");
    printf("---------------------------------------------------------------------------------------\n");
}

static void imprimir_produto(const Produto *p) {
    const char *sit = !p->ativo ? "Inativo"
                    : (p->estoque <= p->estoque_minimo ? "REPOR" : "Ativo");
    printf("%-5d %-24.24s %-14.14s %10.2f %10.2f %7d %6d %-8s\n",
           p->id, p->nome, p->marca, p->preco, p->custo,
           p->estoque, p->estoque_minimo, sit);
}

static void produtos_listar(const Cadastro *c, int incluir_inativos) {
    int n = 0;
    imprimir_cabecalho();
    for (size_t i = 0; i < c->qtd; i++) {
        if (!incluir_inativos && !c->itens[i].ativo) continue;
        imprimir_produto(&c->itens[i]);
        n++;
    }
    if (n == 0) printf("(nenhum produto)\n");
    else printf("Total: %d\n", n);
}

/* Busca por trecho do nome ou da marca, sem diferenciar maiúsculas. */
static int produtos_buscar_texto(const Cadastro *c, const char *termo, int incluir_inativos) {
    int n = 0;
    for (size_t i = 0; i < c->qtd; i++) {
        const Produto *p = &c->itens[i];
        if (!incluir_inativos && !p->ativo) continue;
        if (contem_ignorando_caso(p->nome, termo) ||
            contem_ignorando_caso(p->marca, termo)) {
            if (n == 0) imprimir_cabecalho();
            imprimir_produto(p);
            n++;
        }
    }
    if (n == 0) printf("Nenhum produto encontrado.\n");
    return n;
}

static int produto_alterar_preco(Cadastro *c, int id, double novo_preco) {
    Produto *p = produto_buscar_id(c, id);
    if (!p || !p->ativo || novo_preco < 0) return 0;
    p->preco = novo_preco;
    return 1;
}

/* Inativação lógica: o produto continua no cadastro (preserva histórico). */
static int produto_inativar(Cadastro *c, int id) {
    Produto *p = produto_buscar_id(c, id);
    if (!p || !p->ativo) return 0;
    p->ativo = 0;
    return 1;
}

/* ---------- Interface de menu ---------- */

static void ui_cadastrar(Cadastro *c) {
    char nome[TAM_NOME], marca[TAM_MARCA];
    do { ler_linha("Nome: ", nome, sizeof nome); } while (nome[0] == '\0');
    ler_linha("Marca: ", marca, sizeof marca);
    double preco = ler_double("Preco de venda: ", 0.0);
    double custo = ler_double("Custo: ", 0.0);
    if (preco < custo)
        printf("Aviso: preco menor que o custo (prejuizo por unidade).\n");
    int est = ler_int("Estoque atual: ", 0);
    int min = ler_int("Estoque minimo: ", 0);
    int id = produto_cadastrar(c, nome, marca, preco, custo, est, min);
    if (id < 0) printf("Erro de memoria ao cadastrar.\n");
    else printf("Produto cadastrado com ID %d.\n", id);
}

static void ui_buscar(Cadastro *c) {
    char termo[TAM_NOME];
    ler_linha("Buscar por nome/marca: ", termo, sizeof termo);
    produtos_buscar_texto(c, termo, 0);
}

static void ui_alterar_preco(Cadastro *c) {
    int id = ler_int("ID do produto: ", 1);
    Produto *p = produto_buscar_id(c, id);
    if (!p || !p->ativo) { printf("Produto nao encontrado ou inativo.\n"); return; }
    printf("%s - preco atual: %.2f (custo: %.2f)\n", p->nome, p->preco, p->custo);
    double novo = ler_double("Novo preco: ", 0.0);
    if (novo < p->custo)
        printf("Aviso: novo preco abaixo do custo.\n");
    produto_alterar_preco(c, id, novo);
    printf("Preco atualizado.\n");
}

static void ui_inativar(Cadastro *c) {
    int id = ler_int("ID do produto a inativar: ", 1);
    if (produto_inativar(c, id)) printf("Produto inativado.\n");
    else printf("Produto nao encontrado ou ja inativo.\n");
}

int main(void) {
    Cadastro c;
    cadastro_iniciar(&c);
    if (!cadastro_carregar(&c)) {
        fprintf(stderr, "Aviso: nao foi possivel ler %s; iniciando vazio.\n", ARQUIVO);
        cadastro_liberar(&c);
    }

    int op;
    do {
        printf("\n=== PRODUTOS ===\n"
               "1) Cadastrar\n2) Listar ativos\n3) Listar todos (inclui inativos)\n"
               "4) Buscar\n5) Alterar preco\n6) Inativar\n0) Salvar e sair\n");
        op = ler_int("Opcao: ", 0);
        switch (op) {
            case 1: ui_cadastrar(&c); break;
            case 2: produtos_listar(&c, 0); break;
            case 3: produtos_listar(&c, 1); break;
            case 4: ui_buscar(&c); break;
            case 5: ui_alterar_preco(&c); break;
            case 6: ui_inativar(&c); break;
            case 0: break;
            default: printf("Opcao invalida.\n");
        }
    } while (op != 0);

    if (!cadastro_salvar(&c)) fprintf(stderr, "Erro ao salvar %s.\n", ARQUIVO);
    cadastro_liberar(&c);
    return 0;
}
```

**Decisões de projeto**

- **Cadastro:** vetor dinâmico (`realloc`), com `id` autoincremental. O id nunca é reaproveitado, então ele continua válido mesmo depois de inativar.
- **Inativar:** é uma inativação lógica (`ativo = 0`), não uma remoção. Assim, vendas e movimentações antigas continuam apontando para um produto que existe. Alterar o preço de um produto inativo é bloqueado.
- **Listar:** mostra só os ativos por padrão, com a opção de incluir os inativos. Produtos com `estoque <= estoque_minimo` aparecem marcados como `REPOR`.
- **Buscar:** procura por trecho do nome ou da marca, sem diferenciar maiúsculas de minúsculas. A busca por id está em `produto_buscar_id`.
- **Validação:** números inválidos e valores negativos são recusados, e a vírgula decimal é aceita. Há um aviso (sem bloqueio) quando o preço fica abaixo do custo.
- **Persistência:** salva em arquivo binário (`produtos.dat`) ao sair e carrega ao iniciar. O formato binário não é portável entre arquiteturas diferentes. Se precisar disso, troque por CSV ou SQLite.
- **Dinheiro:** usei `double` por simplicidade. Num sistema real, o mais seguro é guardar valores em centavos (`long long`) para evitar erros de arredondamento.

Para integrar com o resto do sistema (vendas, entrada de mercadoria), as funções `produto_*` já funcionam sem interface. Você pode separar em `produtos.h` e `produtos.c` e deixar o menu num `main.c` à parte. Se quiser, eu faço essa divisão ou adiciono as funções de entrada e saída de estoque.

### Resposta ao prompt v2

## 1. Resumo

O módulo troca o stub `menuProdutos()` por um submenu em laço (Cadastrar, Listar, Buscar por código, Alterar preço, Inativar, Voltar).
O cadastro valida nome, marca, valores numéricos, produto duplicado (sem diferenciar maiúsculas) e o limite `MAX_PRODUTOS`.
A função `buscarProdutoPorCodigo()` lê `codigoBuscado` e devolve o resultado em `indiceEncontrado`, para os módulos de compra, venda e brinde reaproveitarem.
Alterar preço avisa quando o preço fica abaixo do custo médio. Inativar só faz `ativo = 0`, depois de pedir confirmação.
Todas as leituras são protegidas contra letras, números negativos, zero e texto vazio.

## 2. Código do módulo

**Como encaixar:**
- Apague o stub antigo `void menuProdutos(void) {...}`.
- Cole o bloco abaixo logo depois da função `limparBuffer()` e antes dos outros stubs.
- Não redeclare `indiceEncontrado`, que já existe no módulo 1.

```c
/* ================================================================
   MÓDULO 2 – PRODUTOS
   ================================================================ */

/* ---------- nova constante ---------- */
#define TAM_LINHA 100            /* tamanho do vetor que recebe uma linha digitada */

/* ---------- novas variáveis globais (auxiliares) ---------- */
int   codigoBuscado = 0;         /* código que queremos procurar */
int   codigoDigitadoOk = 0;      /* 1 = o usuário digitou um código numérico */
int   fimEntrada = 0;            /* vira 1 se o teclado for encerrado (Ctrl+D / EOF) */

int   leuNumero = 0;             /* 1 = a última leitura numérica foi válida */
int   inteiroLido = 0;           /* último inteiro lido */
float realLido = 0;              /* último número real lido */

char  textoLido[TAM_LINHA];      /* última linha de texto lida */
char  rotuloCampo[30];           /* nome do campo mostrado na pergunta */
int   maxCaracteresTexto = 0;    /* tamanho máximo permitido para o texto lido */

char  textoOrigem[50];           /* texto que será convertido para minúsculas */
char  textoMinusculo[50];        /* resultado da conversão */
char  nomeNovoMin[50];           /* nome novo em minúsculas */
char  marcaNovaMin[30];          /* marca nova em minúsculas */
int   produtoDuplicado = 0;      /* 1 = já existe produto com mesmo nome + marca */

char  nomeTemp[50];              /* dados do produto em cadastro (ainda não gravados) */
char  marcaTemp[30];
float precoTemp = 0;
float custoTemp = 0;
int   estoqueTemp = 0;
int   estoqueMinTemp = 0;

/* ---------- leituras seguras ---------- */

/* Depois que o scanf leu um número, confere se a linha termina ali.
   Se sobrou lixo (ex.: "12abc" ou "12,50"), a leitura é considerada inválida. */
void conferirFimDaLinha(void) {
    int c = getchar();
    while (c == ' ' || c == '\t') {      /* ignora espaços no fim da linha */
        c = getchar();
    }
    if (c == '\n' || c == EOF) {
        leuNumero = 1;                   /* linha terminou: leitura boa */
    } else {
        leuNumero = 0;                   /* sobrou lixo: leitura inválida */
        limparBuffer();                  /* descarta o resto da linha */
    }
}

/* Lê um inteiro em inteiroLido; leuNumero diz se deu certo */
void lerInteiro(void) {
    int retorno;

    leuNumero = 0;
    retorno = scanf("%d", &inteiroLido);
    if (retorno == EOF) {
        fimEntrada = 1;                  /* teclado encerrado */
        return;
    }
    if (retorno == 1) {
        conferirFimDaLinha();
    } else {
        limparBuffer();                  /* digitou letra: descarta a linha */
    }
}

/* Repete a pergunta (rotuloCampo) até o usuário digitar um real > 0. Resultado em realLido */
void lerRealMaiorQueZero(void) {
    int retorno;
    int valido = 0;

    while (valido == 0) {
        printf("%s: ", rotuloCampo);
        leuNumero = 0;
        retorno = scanf("%f", &realLido);
        if (retorno == EOF) {
            fimEntrada = 1;
            return;
        }
        if (retorno == 1) {
            conferirFimDaLinha();
        } else {
            limparBuffer();
        }

        if (leuNumero == 0) {
            printf("Valor inválido. Digite apenas números (use ponto, ex.: 12.50).\n");
        } else if (realLido <= 0) {
            printf("O valor deve ser maior que zero.\n");
        } else {
            valido = 1;
        }
    }
}

/* Repete a pergunta (rotuloCampo) até o usuário digitar um inteiro >= 0. Resultado em inteiroLido */
void lerInteiroNaoNegativo(void) {
    int valido = 0;

    while (valido == 0) {
        printf("%s: ", rotuloCampo);
        lerInteiro();
        if (fimEntrada == 1) {
            return;
        }
        if (leuNumero == 0) {
            printf("Valor inválido. Digite apenas números inteiros.\n");
        } else if (inteiroLido < 0) {
            printf("O valor não pode ser negativo.\n");
        } else {
            valido = 1;
        }
    }
}

/* Lê um texto obrigatório (com espaços) em textoLido.
   Repete até não estar vazio e caber em maxCaracteresTexto caracteres. */
void lerTextoObrigatorio(void) {
    int posicao;
    int tamanho;
    int i;
    int soEspacos;
    int valido = 0;

    while (valido == 0) {
        printf("%s: ", rotuloCampo);
        if (fgets(textoLido, TAM_LINHA, stdin) == NULL) {
            fimEntrada = 1;              /* teclado encerrado */
            return;
        }

        posicao = strcspn(textoLido, "\n");      /* posição do '\n' (ou do fim do texto) */
        if (textoLido[posicao] == '\0') {
            limparBuffer();                      /* não havia '\n': linha maior que o vetor */
        }
        textoLido[posicao] = '\0';               /* retira o '\n' */
        tamanho = posicao;

        soEspacos = 1;                           /* vazio ou só espaços não vale */
        for (i = 0; textoLido[i] != '\0'; i++) {
            if (textoLido[i] != ' ') {
                soEspacos = 0;
            }
        }

        if (soEspacos == 1) {
            printf("Este campo é obrigatório e não pode ficar vazio.\n");
        } else if (tamanho > maxCaracteresTexto) {
            printf("Texto muito longo (máximo %d caracteres).\n", maxCaracteresTexto);
        } else {
            valido = 1;
        }
    }
}

/* ---------- comparação sem diferenciar maiúsculas ---------- */

/* Copia textoOrigem para textoMinusculo, letra por letra, em minúsculas */
void paraMinusculo(void) {
    int i;

    for (i = 0; textoOrigem[i] != '\0'; i++) {
        textoMinusculo[i] = tolower((unsigned char)textoOrigem[i]);
    }
    textoMinusculo[i] = '\0';                    /* fecha o texto */
}

/* Compara nomeTemp + marcaTemp com todos os produtos cadastrados.
   Resultado em produtoDuplicado (1 = já existe, 0 = não existe). */
void verificarProdutoDuplicado(void) {
    int i;

    produtoDuplicado = 0;

    strcpy(textoOrigem, nomeTemp);
    paraMinusculo();
    strcpy(nomeNovoMin, textoMinusculo);

    strcpy(textoOrigem, marcaTemp);
    paraMinusculo();
    strcpy(marcaNovaMin, textoMinusculo);

    for (i = 0; i < totalProdutos && produtoDuplicado == 0; i++) {
        strcpy(textoOrigem, nome[i]);
        paraMinusculo();
        if (strcmp(textoMinusculo, nomeNovoMin) == 0) {      /* nomes iguais? */
            strcpy(textoOrigem, marca[i]);
            paraMinusculo();
            if (strcmp(textoMinusculo, marcaNovaMin) == 0) { /* marcas iguais também? */
                produtoDuplicado = 1;
            }
        }
    }
}

/* ---------- busca por código (reaproveitada nos próximos módulos) ---------- */

/* Entrada: codigoBuscado. Saída: indiceEncontrado (índice no vetor, ou -1 se não existir) */
void buscarProdutoPorCodigo(void) {
    int i;

    indiceEncontrado = -1;
    for (i = 0; i < totalProdutos && indiceEncontrado == -1; i++) {
        if (codigo[i] == codigoBuscado) {
            indiceEncontrado = i;
        }
    }
}

/* Pede um código ao usuário e já faz a busca.
   Se não for número, codigoDigitadoOk fica 0 e a busca não é feita. */
void pedirCodigoEBuscar(void) {
    codigoDigitadoOk = 0;
    indiceEncontrado = -1;

    printf("Código do produto: ");
    lerInteiro();
    if (fimEntrada == 1) {
        return;
    }
    if (leuNumero == 0) {
        printf("Código inválido. Digite apenas números.\n");
        return;
    }
    codigoDigitadoOk = 1;
    codigoBuscado = inteiroLido;
    buscarProdutoPorCodigo();
}

/* Mostra os dados do produto que está em indiceEncontrado */
void mostrarProdutoEncontrado(void) {
    printf("\nCódigo ........: %d\n", codigo[indiceEncontrado]);
    printf("Nome ..........: %s\n", nome[indiceEncontrado]);
    printf("Marca .........: %s\n", marca[indiceEncontrado]);
    printf("Preço .........: R$ %.2f\n", preco[indiceEncontrado]);
    printf("Custo médio ...: R$ %.2f\n", custoMedio[indiceEncontrado]);
    printf("Estoque .......: %d\n", estoque[indiceEncontrado]);
    printf("Estoque mínimo : %d\n", estoqueMinimo[indiceEncontrado]);
    if (ativo[indiceEncontrado] == 1) {
        printf("Situação ......: ATIVO\n");
    } else {
        printf("Situação ......: INATIVO\n");
    }
}

/* ---------- opções do submenu ---------- */

/* 1 - Cadastrar */
void cadastrarProduto(void) {
    printf("\n--- Cadastro de Produto ---\n");

    if (totalProdutos >= MAX_PRODUTOS) {
        printf("Erro: limite de %d produtos atingido. Não é possível cadastrar.\n", MAX_PRODUTOS);
        return;
    }

    strcpy(rotuloCampo, "Nome do produto");
    maxCaracteresTexto = 49;                     /* nome[] tem 50 posições (49 + '\0') */
    lerTextoObrigatorio();
    if (fimEntrada == 1) {
        return;
    }
    strcpy(nomeTemp, textoLido);

    strcpy(rotuloCampo, "Marca");
    maxCaracteresTexto = 29;                     /* marca[] tem 30 posições (29 + '\0') */
    lerTextoObrigatorio();
    if (fimEntrada == 1) {
        return;
    }
    strcpy(marcaTemp, textoLido);

    verificarProdutoDuplicado();
    if (produtoDuplicado == 1) {
        printf("Erro: já existe um produto com esse nome e essa marca.\n");
        return;
    }

    strcpy(rotuloCampo, "Preço de venda (R$)");
    lerRealMaiorQueZero();
    if (fimEntrada == 1) {
        return;
    }
    precoTemp = realLido;

    strcpy(rotuloCampo, "Custo (R$)");
    lerRealMaiorQueZero();
    if (fimEntrada == 1) {
        return;
    }
    custoTemp = realLido;

    strcpy(rotuloCampo, "Estoque inicial");
    lerInteiroNaoNegativo();
    if (fimEntrada == 1) {
        return;
    }
    estoqueTemp = inteiroLido;

    strcpy(rotuloCampo, "Estoque mínimo");
    lerInteiroNaoNegativo();
    if (fimEntrada == 1) {
        return;
    }
    estoqueMinTemp = inteiroLido;

    /* tudo validado: agora sim grava nos vetores paralelos */
    codigo[totalProdutos] = proximoCodigoProduto;
    strcpy(nome[totalProdutos], nomeTemp);
    strcpy(marca[totalProdutos], marcaTemp);
    preco[totalProdutos] = precoTemp;
    custoMedio[totalProdutos] = custoTemp;       /* o custo informado vira o custo médio inicial */
    estoque[totalProdutos] = estoqueTemp;
    estoqueMinimo[totalProdutos] = estoqueMinTemp;
    ativo[totalProdutos] = 1;                    /* nasce ativo */

    printf("Produto cadastrado com sucesso! Código: %d\n", proximoCodigoProduto);
    proximoCodigoProduto++;
    totalProdutos++;
}

/* 2 - Listar */
void listarProdutos(void) {
    int i;

    printf("\n--- Lista de Produtos ---\n");
    if (totalProdutos == 0) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    printf("%-6s %-22s %-14s %10s %10s %8s %8s %-8s\n",
           "Cod", "Nome", "Marca", "Preco", "Custo Med", "Estoque", "Est.Min", "Situacao");
    for (i = 0; i < totalProdutos; i++) {
        printf("%-6d %-22.22s %-14.14s %10.2f %10.2f %8d %8d ",
               codigo[i], nome[i], marca[i], preco[i], custoMedio[i],
               estoque[i], estoqueMinimo[i]);
        if (ativo[i] == 1) {
            printf("ATIVO\n");
        } else {
            printf("INATIVO\n");
        }
    }
}

/* 3 - Buscar por código */
void consultarProduto(void) {
    printf("\n--- Buscar Produto ---\n");
    pedirCodigoEBuscar();
    if (fimEntrada == 1 || codigoDigitadoOk == 0) {
        return;
    }
    if (indiceEncontrado == -1) {
        printf("Produto não encontrado.\n");
    } else {
        mostrarProdutoEncontrado();
    }
}

/* 4 - Alterar preço */
void alterarPreco(void) {
    printf("\n--- Alterar Preço ---\n");
    pedirCodigoEBuscar();
    if (fimEntrada == 1 || codigoDigitadoOk == 0) {
        return;
    }
    if (indiceEncontrado == -1) {
        printf("Produto não encontrado.\n");
        return;
    }
    if (ativo[indiceEncontrado] == 0) {
        printf("Produto inativo: não é possível alterar o preço.\n");
        return;
    }

    printf("Produto: %s - %s\n", nome[indiceEncontrado], marca[indiceEncontrado]);
    printf("Preço atual: R$ %.2f | Custo médio: R$ %.2f\n",
           preco[indiceEncontrado], custoMedio[indiceEncontrado]);

    strcpy(rotuloCampo, "Novo preço (R$)");
    lerRealMaiorQueZero();
    if (fimEntrada == 1) {
        return;
    }

    if (realLido < custoMedio[indiceEncontrado]) {
        printf("ATENÇÃO: preço abaixo do custo médio, venda com prejuízo\n");
    }
    preco[indiceEncontrado] = realLido;          /* o aviso não impede a alteração */
    printf("Preço alterado com sucesso! Novo preço: R$ %.2f\n", preco[indiceEncontrado]);
}

/* 5 - Inativar (não exclui: só ativo = 0) */
void inativarProduto(void) {
    char confirmacao = ' ';
    int retorno;
    int respostaValida = 0;

    printf("\n--- Inativar Produto ---\n");
    pedirCodigoEBuscar();
    if (fimEntrada == 1 || codigoDigitadoOk == 0) {
        return;
    }
    if (indiceEncontrado == -1) {
        printf("Produto não encontrado.\n");
        return;
    }
    if (ativo[indiceEncontrado] == 0) {
        printf("Aviso: este produto já está inativo.\n");
        return;
    }

    printf("Produto: %s - %s\n", nome[indiceEncontrado], marca[indiceEncontrado]);
    while (respostaValida == 0) {
        printf("Deseja realmente inativar? (S/N): ");
        retorno = scanf(" %c", &confirmacao);
        if (retorno == EOF) {
            fimEntrada = 1;
            return;
        }
        limparBuffer();
        if (confirmacao == 'S' || confirmacao == 's' ||
            confirmacao == 'N' || confirmacao == 'n') {
            respostaValida = 1;
        } else {
            printf("Digite apenas S ou N.\n");
        }
    }

    if (confirmacao == 'S' || confirmacao == 's') {
        ativo[indiceEncontrado] = 0;
        printf("Produto inativado com sucesso.\n");
    } else {
        printf("Operação cancelada. O produto continua ativo.\n");
    }
}

/* ---------- submenu (substitui o stub) ---------- */
void menuProdutos(void) {
    int opcaoProduto = 0;

    do {
        printf("\n========== PRODUTOS ==========\n");
        printf("1 - Cadastrar\n");
        printf("2 - Listar\n");
        printf("3 - Buscar por código\n");
        printf("4 - Alterar preço\n");
        printf("5 - Inativar\n");
        printf("0 - Voltar\n");
        printf("==============================\n");
        printf("Escolha uma opção: ");

        lerInteiro();
        if (fimEntrada == 1) {
            return;                              /* teclado encerrado: o main também vai encerrar */
        }
        if (leuNumero == 0) {
            opcaoProduto = -1;                   /* letra ou lixo: cai no default */
        } else {
            opcaoProduto = inteiroLido;
        }

        switch (opcaoProduto) {
            case 1: cadastrarProduto(); break;
            case 2: listarProdutos();   break;
            case 3: consultarProduto(); break;
            case 4: alterarPreco();     break;
            case 5: inativarProduto();  break;
            case 0: printf("Voltando ao menu principal...\n"); break;
            default: printf("Opção inválida\n");
        }

        if (fimEntrada == 1) {
            opcaoProduto = 0;                    /* se o teclado acabou dentro de uma opção, sai do laço */
        }
    } while (opcaoProduto != 0);
}
```

## 3. Explicação das partes principais

**Por que tantas variáveis globais auxiliares?** As funções não têm parâmetros nem retorno. Por isso cada função "deixa" o resultado numa variável global, e a próxima função lê dali.
- `lerInteiro()` deixa o número em `inteiroLido` e avisa em `leuNumero` se deu certo.
- `buscarProdutoPorCodigo()` lê `codigoBuscado` e deixa o resultado em `indiceEncontrado`.

**Leitura numérica sem travar** (`lerInteiro`, `lerRealMaiorQueZero`, `conferirFimDaLinha`)
- O `scanf` devolve 1 se leu o número, 0 se encontrou letra e `EOF` se o teclado acabou.
- Se devolveu 0, o `limparBuffer()` joga fora a linha inteira. Sem isso, a letra ficaria no buffer e o laço repetiria para sempre.
- `conferirFimDaLinha()` olha o caractere seguinte ao número. Se não for ENTER, a entrada é recusada. Assim `12abc` e `12,50` (vírgula) não passam como `12`.
- `fimEntrada` é uma bandeira (0 ou 1) que marca que o teclado acabou (Ctrl+D). Todas as funções a testam e voltam, evitando laço infinito, como o módulo 1 já fazia.

**Leitura de texto** (`lerTextoObrigatorio`)
- O `fgets` lê até `TAM_LINHA - 1` caracteres. O `strcspn(textoLido, "\n")` devolve a posição do `'\n'`, e gravar `'\0'` ali retira a quebra de linha.
- Se não havia `'\n'`, a linha era maior que o vetor. Então o `limparBuffer()` descarta o excesso, para não contaminar a próxima leitura.
- Um laço `for` testa se o texto é vazio ou só espaços. O limite (49 para nome, 29 para marca) vem de `maxCaracteresTexto`, que cada chamador define antes.
- Os textos vão primeiro para `nomeTemp` e `marcaTemp`. Nada é gravado nos vetores oficiais até tudo estar validado, então um erro no meio nunca deixa produto pela metade.

**Duplicado sem diferenciar maiúsculas** (`paraMinusculo`, `verificarProdutoDuplicado`)
- `paraMinusculo()` copia `textoOrigem` para `textoMinusculo` usando `tolower` letra por letra. O `(unsigned char)` evita problema com caracteres acentuados.
- A verificação põe nome e marca novos em minúsculas e faz o mesmo com cada produto cadastrado, um por vez. Só depois compara com `strcmp`, que devolve 0 quando os textos são iguais.
- Produtos inativos também contam como duplicados, porque continuam existindo.
- Desvio pequeno do fluxograma: a duplicidade é testada logo depois de nome e marca, e não depois de todos os campos. O resultado é o mesmo (erro e nada gravado), mas o usuário não digita preço e estoque à toa.

**`buscarProdutoPorCodigo`**
- Começa com `indiceEncontrado = -1`. O laço para assim que acha o código (`indiceEncontrado == -1` na condição do `for`). Se não achar, o -1 permanece.
- `pedirCodigoEBuscar()` só junta "perguntar o código + chamar a busca". As opções 3, 4 e 5 a reaproveitam.

**Cadastrar**
- Primeiro verifica `totalProdutos >= MAX_PRODUTOS`.
- Na gravação, o índice é `totalProdutos` (a primeira posição livre). O custo informado vira `custoMedio` e `ativo = 1`.
- A mensagem de sucesso é impressa antes dos `++`, para mostrar o código certo.

**Listar**
- O formato `%-22.22s` significa largura 22, alinhado à esquerda, cortando em 22 caracteres. Isso só afeta a tela, e o dado guardado continua inteiro.
- O `ATIVO`/`INATIVO` usa `if/else`. Não usei operador `?:` porque ele não está na lista permitida.

**Alterar preço**
- A ordem das verificações é: código numérico, existe, está ativo, novo preço maior que zero. O aviso de prejuízo é só um `printf`, e a gravação acontece de qualquer jeito.
- Preço igual ao custo médio não gera aviso, porque o teste é `<` estrito.

**Inativar**
- Faz as mesmas verificações e pede S/N num laço. Só `S` ou `s` muda `ativo[...] = 0`. O produto nunca é apagado, então os códigos continuam únicos.

**`menuProdutos`**
- É um `do-while` que só termina com `opcaoProduto == 0`. Letra vira `-1` e cai no `default`, mostrando "Opção inválida".

**Limites conhecidos (para você saber explicar)**
- O `tolower` só converte letras sem acento. "PRÉ-TREINO" e "Pré-treino" não são vistos como iguais.
- Nomes com acento podem desalinhar uma coluna na tabela. O terminal conta bytes, e o acento ocupa 2.
- Números decimais devem usar ponto (`12.50`).

## 4. Testes que você deve fazer

Compile com `gcc -Wall -Wextra` e confira se não há avisos.

**Submenu**
1. Digite `9`, `-1`, `abc` e `1.5` no submenu. Cada um deve mostrar "Opção inválida", sem travar. Digite `0` para voltar.

**Listar**
2. Liste com os 3 produtos de demonstração. A tabela deve ficar alinhada, todos como ATIVO.

**Cadastrar**
3. Cadastre "Barra de Proteina" / "Probiotica", preço 9.90, custo 5.50, estoque 10, mínimo 2. Deve receber o código 4, aparecer na listagem com custo médio 5.50 e estar ATIVO.
4. Duplicado: cadastre "whey protein" + "MAX TITANIUM". Deve dar erro e a lista não pode mudar. Teste também só o nome igual com marca diferente, que deve ser aceito.
5. Nome vazio (só ENTER) e nome só com espaços. Devem pedir de novo. Faça o mesmo com a marca.
6. Preço: teste `abc`, `0`, `-5`, `12,50` e `10x`. Todos devem pedir de novo, sem travar. Depois `12.50` deve ser aceito.
7. Caso de borda: estoque inicial `0` e estoque mínimo `0` devem ser aceitos. `-1` deve ser recusado.
8. Texto muito longo: digite um nome com mais de 49 caracteres. Deve avisar, pedir de novo e não vazar o resto para o campo seguinte.
9. Caso de borda, limite do vetor: mude temporariamente `MAX_PRODUTOS` para 5. Cadastre 2 produtos. A 3ª tentativa deve mostrar "limite atingido". Depois volte o valor para 50.

**Buscar por código**
10. Busque `1`, que deve mostrar os dados do Whey Protein.
11. Busque `999`, `0` e `-3`. Devem mostrar "Produto não encontrado."
12. Busque `abc`. Deve mostrar "Código inválido" e não travar.

**Alterar preço**
13. No produto 1 (custo 80.00), altere para `70`. Deve aparecer o aviso de prejuízo e o preço mudar mesmo assim.
14. Altere para `80.00` (igual ao custo). Não deve aparecer o aviso.
15. Altere para `0`, `-2` e `xyz`. Devem ser recusados, e o preço antigo deve permanecer.
16. Altere o preço de um produto inativo. Deve ser recusado.

**Inativar**
17. Inative o produto 2 respondendo `N`. Ele deve continuar ATIVO.
18. Inative o produto 2 respondendo `s`. Deve virar INATIVO na lista e continuar aparecendo (não foi excluído).
19. Tente inativar o produto 2 de novo. Deve mostrar "já está inativo".
20. Na confirmação, digite `x` ou `talvez`. Deve repetir a pergunta.

**Teclado encerrado**
21. Pressione Ctrl+D (Ctrl+Z no Windows) dentro de qualquer opção. O programa deve encerrar sem laço infinito.

Quando esse módulo estiver validado, me diga qual é o próximo.


---

## Módulo 3 – Clientes

### Resposta ao prompt v1

Aqui está um cadastro de clientes em C, com nome e telefone, opção de listar e gravação em arquivo para os dados não se perderem ao fechar o programa.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_NOME 100
#define TAM_TEL  20
#define ARQUIVO  "clientes.txt"

typedef struct {
    char nome[TAM_NOME];
    char telefone[TAM_TEL];
} Cliente;

static Cliente *clientes = NULL;
static size_t total = 0;
static size_t capacidade = 0;

/* Lê uma linha com segurança (sem estourar o buffer) */
static void ler_linha(const char *msg, char *dest, size_t tam) {
    printf("%s", msg);
    if (!fgets(dest, (int)tam, stdin)) {
        dest[0] = '\0';
        return;
    }
    size_t len = strlen(dest);
    if (len > 0 && dest[len - 1] == '\n') {
        dest[len - 1] = '\0';
    } else {
        int c;                       /* descarta o excesso digitado */
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

/* Garante espaço no vetor (cresce dinamicamente) */
static int garantir_espaco(void) {
    if (total < capacidade) return 1;
    size_t nova = capacidade ? capacidade * 2 : 8;
    Cliente *tmp = realloc(clientes, nova * sizeof(Cliente));
    if (!tmp) return 0;
    clientes = tmp;
    capacidade = nova;
    return 1;
}

static void salvar(void) {
    FILE *f = fopen(ARQUIVO, "w");
    if (!f) {
        printf("Aviso: não foi possível salvar o arquivo.\n");
        return;
    }
    for (size_t i = 0; i < total; i++)
        fprintf(f, "%s;%s\n", clientes[i].nome, clientes[i].telefone);
    fclose(f);
}

static void carregar(void) {
    FILE *f = fopen(ARQUIVO, "r");
    if (!f) return;                  /* primeira execução: sem arquivo */
    char linha[TAM_NOME + TAM_TEL + 4];
    while (fgets(linha, sizeof linha, f)) {
        linha[strcspn(linha, "\n")] = '\0';
        char *sep = strchr(linha, ';');
        if (!sep) continue;
        *sep = '\0';
        if (!garantir_espaco()) break;
        strncpy(clientes[total].nome, linha, TAM_NOME - 1);
        clientes[total].nome[TAM_NOME - 1] = '\0';
        strncpy(clientes[total].telefone, sep + 1, TAM_TEL - 1);
        clientes[total].telefone[TAM_TEL - 1] = '\0';
        total++;
    }
    fclose(f);
}

static void cadastrar(void) {
    char nome[TAM_NOME], tel[TAM_TEL];

    ler_linha("Nome: ", nome, sizeof nome);
    if (nome[0] == '\0') {
        printf("Nome não pode ser vazio.\n");
        return;
    }
    ler_linha("Telefone: ", tel, sizeof tel);
    if (tel[0] == '\0') {
        printf("Telefone não pode ser vazio.\n");
        return;
    }

    /* ';' é o separador do arquivo, então troca por espaço */
    for (char *p = nome; *p; p++) if (*p == ';') *p = ' ';
    for (char *p = tel;  *p; p++) if (*p == ';') *p = ' ';

    if (!garantir_espaco()) {
        printf("Erro: sem memória.\n");
        return;
    }
    strcpy(clientes[total].nome, nome);
    strcpy(clientes[total].telefone, tel);
    total++;
    salvar();
    printf("Cliente cadastrado com sucesso!\n");
}

static void listar(void) {
    if (total == 0) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }
    printf("\n%-4s %-40s %s\n", "#", "Nome", "Telefone");
    printf("--------------------------------------------------------------\n");
    for (size_t i = 0; i < total; i++)
        printf("%-4zu %-40s %s\n", i + 1, clientes[i].nome, clientes[i].telefone);
    printf("\nTotal: %zu cliente(s)\n", total);
}

int main(void) {
    char entrada[16];
    int opcao;

    carregar();

    do {
        printf("\n===== CADASTRO DE CLIENTES =====\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Listar clientes\n");
        printf("0 - Sair\n");
        ler_linha("Escolha: ", entrada, sizeof entrada);
        opcao = atoi(entrada);

        switch (opcao) {
            case 1: cadastrar(); break;
            case 2: listar();    break;
            case 0: printf("Até mais!\n"); break;
            default: printf("Opção inválida.\n");
        }
    } while (opcao != 0);

    free(clientes);
    return 0;
}
```

**Como compilar e rodar:**

```bash
gcc -Wall -Wextra -o cadastro cadastro.c
./cadastro
```

**O que ele faz:**
- **Cadastrar:** pede nome e telefone e rejeita campos vazios.
- **Listar:** mostra todos os clientes numerados, em formato de tabela, com o total no final.
- **Persistência:** salva automaticamente em `clientes.txt` (formato `nome;telefone`) a cada cadastro e carrega o arquivo ao iniciar.
- **Memória:** usa um vetor dinâmico, então não há limite fixo de clientes.
- **Entrada:** usa `fgets` em vez de `scanf`, para aceitar nomes com espaço e evitar estouro de buffer.

Se quiser, posso acrescentar buscar por nome, editar e remover clientes, ou validação do formato do telefone.

### Resposta ao prompt v2

# MÓDULO 3 – CLIENTES

## 1. Resumo

- Substitui o stub `menuClientes()` por um submenu em laço: 1-Cadastrar, 2-Listar, 0-Voltar.
- O cadastro bloqueia quando `totalClientes` chega a `MAX_CLIENTES` e gera o código em sequência a partir de 1. O código 0 fica reservado ao "consumidor final" do módulo 5.
- O nome é obrigatório e aceita espaços. O telefone só é aceito com 10 ou 11 dígitos e sem repetição. O excesso digitado é descartado do buffer.
- A listagem mostra uma tabela com código, nome e telefone, ou um aviso se não houver clientes.
- Os dados ficam só nos vetores globais, sem arquivos.

## 2. Código

Cole este bloco no lugar do stub `menuClientes()`, antes da seção "STUBS". Depois apague o stub antigo:

```c
void menuClientes(void) {
    printf("\n[Clientes] Em construção.\n");
}
```

O resto do programa não muda, porque o `main` já chama `menuClientes()`.

```c
/* ================================================================
   MÓDULO 3 – CLIENTES
   (usa os vetores codigoCliente, nomeCliente, telefoneCliente e
    totalClientes, que já existem no código atual)
   ================================================================ */

/* ---------- novas variáveis globais ---------- */
int   proximoCodigoCliente = 1;      /* código que o próximo cliente receberá (0 é do consumidor final) */
char  nomeClienteTemp[50];           /* nome em cadastro (ainda não gravado) */
char  telefoneTemp[TAM_LINHA];       /* telefone digitado; vetor GRANDE de propósito (veja a explicação) */
int   telefoneValido = 0;            /* 1 = só dígitos e com 10 ou 11 números */
int   telefoneDuplicado = 0;         /* 1 = já existe cliente com esse telefone */

/* ---------- leitura e validação do telefone ---------- */

/* Lê o telefone como texto em telefoneTemp e descarta o excesso do buffer */
void lerTelefone(void) {
    int posicao;

    printf("Telefone (só números, com DDD): ");
    if (fgets(telefoneTemp, TAM_LINHA, stdin) == NULL) {
        fimEntrada = 1;                          /* teclado encerrado */
        return;
    }

    posicao = strcspn(telefoneTemp, "\n");       /* posição do '\n' (ou do fim do texto) */
    if (telefoneTemp[posicao] == '\0') {
        limparBuffer();                          /* não havia '\n': sobrou lixo no buffer */
    }
    telefoneTemp[posicao] = '\0';                /* retira o '\n' */
}

/* Confere telefoneTemp: só dígitos e tamanho 10 ou 11. Resultado em telefoneValido */
void validarTelefone(void) {
    int i;
    int tamanho;

    telefoneValido = 1;                          /* começa achando que está certo */
    tamanho = strlen(telefoneTemp);

    if (tamanho != 10 && tamanho != 11) {
        telefoneValido = 0;                      /* tamanho errado (inclui texto vazio) */
    }

    for (i = 0; telefoneTemp[i] != '\0'; i++) {
        if (!isdigit((unsigned char)telefoneTemp[i])) {
            telefoneValido = 0;                  /* achou um caractere que não é dígito */
        }
    }
}

/* Compara telefoneTemp com os telefones já cadastrados. Resultado em telefoneDuplicado */
void verificarTelefoneDuplicado(void) {
    int i;

    telefoneDuplicado = 0;
    for (i = 0; i < totalClientes && telefoneDuplicado == 0; i++) {
        if (strcmp(telefoneCliente[i], telefoneTemp) == 0) {
            telefoneDuplicado = 1;
        }
    }
}

/* ---------- opções do submenu ---------- */

/* 1 - Cadastrar */
void cadastrarCliente(void) {
    printf("\n--- Cadastro de Cliente ---\n");

    if (totalClientes >= MAX_CLIENTES) {
        printf("Erro: limite de %d clientes atingido. Não é possível cadastrar.\n", MAX_CLIENTES);
        return;
    }

    strcpy(rotuloCampo, "Nome do cliente");
    maxCaracteresTexto = 49;                     /* nomeCliente[] tem 50 posições (49 + '\0') */
    lerTextoObrigatorio();                       /* repete se vazio ou longo demais */
    if (fimEntrada == 1) {
        return;
    }
    strcpy(nomeClienteTemp, textoLido);

    lerTelefone();
    if (fimEntrada == 1) {
        return;
    }

    validarTelefone();
    if (telefoneValido == 0) {
        printf("Erro: o telefone deve ter somente dígitos e 10 ou 11 números.\n");
        return;
    }

    verificarTelefoneDuplicado();
    if (telefoneDuplicado == 1) {
        printf("Erro: já existe um cliente com esse telefone.\n");
        return;
    }

    /* tudo validado: agora sim grava nos vetores paralelos */
    codigoCliente[totalClientes] = proximoCodigoCliente;
    strcpy(nomeCliente[totalClientes], nomeClienteTemp);
    strcpy(telefoneCliente[totalClientes], telefoneTemp);

    printf("Cliente cadastrado com sucesso! Código: %d\n", proximoCodigoCliente);
    proximoCodigoCliente++;
    totalClientes++;
}

/* 2 - Listar */
void listarClientes(void) {
    int i;

    printf("\n--- Lista de Clientes ---\n");
    if (totalClientes == 0) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    printf("%-6s %-30s %-12s\n", "Cod", "Nome", "Telefone");
    for (i = 0; i < totalClientes; i++) {
        printf("%-6d %-30.30s %-12s\n",
               codigoCliente[i], nomeCliente[i], telefoneCliente[i]);
    }
}

/* ---------- submenu (substitui o stub) ---------- */
void menuClientes(void) {
    int opcaoCliente = 0;

    do {
        printf("\n========== CLIENTES ==========\n");
        printf("1 - Cadastrar\n");
        printf("2 - Listar\n");
        printf("0 - Voltar\n");
        printf("==============================\n");
        printf("Escolha uma opção: ");

        lerInteiro();
        if (fimEntrada == 1) {
            return;                              /* teclado encerrado: o main também vai encerrar */
        }
        if (leuNumero == 0) {
            opcaoCliente = -1;                   /* letra ou lixo: cai no default */
        } else {
            opcaoCliente = inteiroLido;
        }

        switch (opcaoCliente) {
            case 1: cadastrarCliente(); break;
            case 2: listarClientes();   break;
            case 0: printf("Voltando ao menu principal...\n"); break;
            default: printf("Opção inválida\n");
        }

        if (fimEntrada == 1) {
            opcaoCliente = 0;                    /* se o teclado acabou dentro de uma opção, sai do laço */
        }
    } while (opcaoCliente != 0);
}
```

## 3. Explicação das partes principais

**Reaproveitamento do módulo 2.** Não criei leituras novas onde já existia uma pronta:
- `lerInteiro()` lê a opção do menu, igual ao `menuProdutos`. Letra, "1abc" ou "12,5" viram `-1`, que cai no `default` e mostra "Opção inválida".
- `lerTextoObrigatorio()` lê o nome com `fgets`. Ela aceita espaços, recusa texto vazio ou só com espaços e descarta o excesso do buffer. O limite é 49, porque `nomeCliente[]` tem 50 posições.
- Como `lerTextoObrigatorio()` reutiliza `textoLido`, copio o nome para `nomeClienteTemp` antes de ler o telefone.
- Esta função repete a pergunta do nome até ele ser válido, como no cadastro de produtos. O fluxograma diz "vazio? → erro", e a mensagem de erro aparece. Se a sua professora quiser voltar direto ao submenu, é só trocar essa chamada por uma leitura única.

**Por que o telefone é lido num vetor grande (`telefoneTemp[TAM_LINHA]`).** `telefoneCliente` só tem 12 posições. Se eu lesse direto nele com `fgets(..., 12, ...)`, um usuário que digitasse 15 dígitos teria o texto cortado em 11 dígitos, e o sistema aceitaria como válido um número que ele nunca digitou. Lendo num vetor de 100 posições, o tamanho real aparece. Qualquer coisa fora de 10 ou 11 é recusada. Só depois de validar é que o telefone é copiado para `telefoneCliente[]`, onde sempre cabe (11 dígitos + `'\0'`).

**Descarte do excesso (`lerTelefone`).** O `strcspn` procura o `'\n'`. Se ele não está na linha lida (`telefoneTemp[posicao] == '\0'`), o `fgets` parou porque o vetor encheu. Sobrou lixo no buffer, e o `limparBuffer()` o descarta para que não vaze para a próxima leitura (por exemplo, o menu).

**`validarTelefone`.**
- `strlen` confere o tamanho: 10 ou 11. O texto vazio também cai aqui, porque o tamanho 0 é recusado.
- O `for` percorre o texto com `isdigit((unsigned char)...)`. Um único caractere que não seja dígito (espaço, hífen, parênteses, letra) já deixa `telefoneValido = 0`.

**`verificarTelefoneDuplicado`.** O `for` compara com `strcmp` o telefone novo com cada telefone cadastrado, de 0 até `totalClientes - 1`. A busca para assim que acha um igual.

**Ordem do `cadastrarCliente`.** Segue o fluxograma:
1. Vetor cheio? Mostra erro e sai.
2. Lê o nome.
3. Lê o telefone.
4. Telefone válido? Senão, erro.
5. Telefone repetido? Senão, erro.
6. Grava nos vetores paralelos e incrementa `proximoCodigoCliente` e `totalClientes`.

Nada é gravado antes de tudo estar validado, então um cadastro com erro não deixa lixo nos vetores.

**Código sequencial.** `proximoCodigoCliente` começa em 1 e só cresce, como `proximoCodigoProduto`. O código 0 nunca é gerado, e fica livre para o "consumidor final" na venda.

**`listarClientes`.** Se `totalClientes == 0`, mostra o aviso e sai com `return`. Senão, imprime o cabeçalho e uma linha por cliente. O `%-30.30s` alinha o nome à esquerda e corta a exibição em 30 caracteres, sem alterar o dado guardado.

## 4. Testes que você deve fazer

1. Menu: digite `5`, `-1`, `abc` e `1x`. Todos devem mostrar "Opção inválida" e voltar ao submenu.
2. Listar sem clientes: deve mostrar "Nenhum cliente cadastrado."
3. Cadastro normal: nome `Maria da Silva` e telefone `11987654321`. Deve mostrar "Código: 1". Cadastre outro e confira que o código é 2.
4. Telefone de 10 dígitos (`1133334444`): deve ser aceito.
5. Nome vazio (só ENTER) e nome só com espaços: deve mostrar o erro de campo obrigatório e perguntar de novo.
6. Telefone com letra (`1198765432a`), com hífen (`11-98765432`) e com espaço no meio: deve mostrar o erro, sem cadastrar.
7. Telefone curto (`123456789`, 9 dígitos) e longo (`119876543210`, 12 dígitos): deve mostrar o erro. Confira que nenhum foi gravado, listando depois.
8. Borda de overflow: digite um telefone com 30 ou mais dígitos. Deve dar erro, e o menu seguinte não pode ser afetado. O lixo não pode virar uma opção sozinho, então o submenu deve aparecer normalmente e esperar a sua digitação.
9. Borda de overflow no nome: digite um nome com mais de 49 caracteres. Deve mostrar "Texto muito longo (máximo 49 caracteres)." e perguntar de novo, sem o excesso vazar para a pergunta do telefone.
10. Telefone repetido: cadastre `11987654321` duas vezes. A segunda deve dar "já existe um cliente com esse telefone", e o total não deve aumentar.
11. Borda de limite: cadastre 50 clientes. Para facilitar, use telefones como `1100000001`, `1100000002` e assim por diante. Na tentativa 51, deve aparecer "limite de 50 clientes atingido".
12. Listar depois de vários cadastros: confira o alinhamento das colunas e um nome com espaços. Depois use `0` para voltar ao menu principal e entre de novo em Clientes. Os dados devem continuar lá, porque estão em variáveis globais.
13. Ctrl+D (EOF) no meio de um cadastro: o programa deve encerrar sem travar em laço infinito.


---

## Módulo 4 – Compra e custo médio ponderado

### Resposta ao prompt v1

Segue uma função em C que registra a compra, aumenta o estoque e recalcula o custo médio ponderado.

```c
#include <stdio.h>

typedef struct {
    int    codigo;
    char   nome[50];
    int    estoque;      /* quantidade atual em estoque */
    double custo_medio;  /* custo médio unitário atual */
} Produto;

/* Códigos de retorno */
#define COMPRA_OK            0
#define COMPRA_ERRO_PARAM   -1   /* ponteiro nulo */
#define COMPRA_ERRO_QTD     -2   /* quantidade <= 0 */
#define COMPRA_ERRO_CUSTO   -3   /* custo unitário < 0 */

/*
 * Registra a compra de um produto:
 *  - soma a quantidade comprada ao estoque
 *  - recalcula o custo médio ponderado:
 *
 *    novo_custo = (estoque_atual * custo_atual + qtd * custo_compra)
 *                 / (estoque_atual + qtd)
 */
int registrar_compra(Produto *p, int quantidade, double custo_unitario)
{
    if (p == NULL)
        return COMPRA_ERRO_PARAM;
    if (quantidade <= 0)
        return COMPRA_ERRO_QTD;
    if (custo_unitario < 0.0)
        return COMPRA_ERRO_CUSTO;

    double valor_atual  = p->estoque * p->custo_medio;
    double valor_compra = quantidade * custo_unitario;
    int    novo_estoque = p->estoque + quantidade;

    p->custo_medio = (valor_atual + valor_compra) / novo_estoque;
    p->estoque     = novo_estoque;

    return COMPRA_OK;
}

int main(void)
{
    Produto caneta = {1, "Caneta azul", 100, 2.00};

    if (registrar_compra(&caneta, 50, 2.60) == COMPRA_OK) {
        printf("Estoque: %d\n", caneta.estoque);            /* 150 */
        printf("Custo médio: R$ %.2f\n", caneta.custo_medio); /* 2.20 */
    }
    return 0;
}
```

**Como funciona**

- Exemplo: 100 unidades a R$ 2,00 (total R$ 200) mais 50 unidades a R$ 2,60 (total R$ 130). Isso dá R$ 330 para 150 unidades, ou seja, custo médio de R$ 2,20.
- Se o estoque atual for 0, o custo médio passa a ser o custo da compra, porque `valor_atual` é 0.
- Como `quantidade` precisa ser maior que 0, o divisor `novo_estoque` nunca é zero. Isso evita divisão por zero.
- A função só altera o produto depois de validar tudo, então um erro não deixa o registro pela metade.

**Observações**

- Em sistemas reais, evite `double` para dinheiro por causa de erros de arredondamento. Uma alternativa é guardar os valores em centavos (`long long`) e arredondar só na divisão final.
- Se o estoque puder ficar negativo (venda sem estoque), o cálculo precisa de um tratamento específico. Aqui assumi `estoque >= 0`.
- Se quiser, posso adaptar a função para uma lista ou vetor de produtos, buscando pelo código, ou para gravar um histórico das compras.

### Resposta ao prompt v2

**Módulo 4 – Compra e Custo Médio Ponderado**

**1. Resumo**

O módulo substitui o stub `registrarCompra()`. Ele lê o código do produto, que precisa existir e estar ativo. Depois lê a quantidade (inteiro > 0) e o custo unitário (> 0) e confere se o histórico tem espaço. Mostra um resumo com o novo custo médio e pede S/N. Só se você confirmar é que ele atualiza custo médio, estoque, histórico, `totalCompras` e `saldoCaixa`, e informa o número da nota de entrada.

**2. Código do módulo**

Coloque este bloco depois do Módulo 3. Ele deve ficar antes dos STUBS, e o stub antigo de `registrarCompra()` deve ser apagado.

```c
/* ================================================================
   MÓDULO 4 – COMPRA E CUSTO MÉDIO PONDERADO
   ================================================================ */

/* ---------- nova constante ---------- */
#define LIMITE_ESTOQUE 1000000   /* estoque máximo por produto (evita estouro do int) */

/* ---------- novas variáveis globais ---------- */
int   quantidadeCompra = 0;      /* quantidade digitada na compra */
float custoCompra = 0;           /* custo unitário digitado */
float totalCompra = 0;           /* quantidade x custo unitário */
float novoCustoMedio = 0;        /* custo médio calculado (só é gravado após confirmar) */
int   respostaConfirmada = 0;    /* 1 = o usuário respondeu S, 0 = respondeu N */

/* ---------- leituras do módulo ---------- */

/* Lê a quantidade da compra: inteiro > 0 e que não faça o estoque passar do limite.
   Resultado em inteiroLido. Usa o produto que está em indiceEncontrado. */
void lerQuantidadeCompra(void) {
    int valido = 0;

    while (valido == 0) {
        printf("Quantidade comprada: ");
        lerInteiro();
        if (fimEntrada == 1) {
            return;
        }
        if (leuNumero == 0) {
            printf("Valor inválido. Digite apenas números inteiros.\n");
        } else if (inteiroLido <= 0) {
            printf("A quantidade deve ser maior que zero.\n");
        } else if (inteiroLido > LIMITE_ESTOQUE - estoque[indiceEncontrado]) {
            printf("Quantidade grande demais: o estoque não pode passar de %d unidades.\n",
                   LIMITE_ESTOQUE);
        } else {
            valido = 1;
        }
    }
}

/* Pergunta S/N até receber uma resposta válida. Resultado em respostaConfirmada */
void lerConfirmacaoCompra(void) {
    char resposta = ' ';
    int retorno;
    int valido = 0;

    while (valido == 0) {
        printf("Confirmar compra? (S/N): ");
        retorno = scanf(" %c", &resposta);
        if (retorno == EOF) {
            fimEntrada = 1;                      /* teclado encerrado */
            return;
        }
        conferirFimDaLinha();                    /* rejeita "SIM", "sn" etc. (leuNumero = 0) */

        if (leuNumero == 0) {
            printf("Digite apenas S ou N.\n");
        } else if (resposta == 'S' || resposta == 's') {
            respostaConfirmada = 1;
            valido = 1;
        } else if (resposta == 'N' || resposta == 'n') {
            respostaConfirmada = 0;
            valido = 1;
        } else {
            printf("Digite apenas S ou N.\n");
        }
    }
}

/* ---------- opção do menu principal: 3 - Compra (substitui o stub) ---------- */
void registrarCompra(void) {
    printf("\n--- Registrar Compra ---\n");

    /* 1) código do produto: precisa existir e estar ativo */
    pedirCodigoEBuscar();
    if (fimEntrada == 1 || codigoDigitadoOk == 0) {
        return;
    }
    if (indiceEncontrado == -1) {
        printf("Erro: produto não encontrado.\n");
        return;
    }
    if (ativo[indiceEncontrado] == 0) {
        printf("Erro: produto inativo. Não é possível registrar compra.\n");
        return;
    }
    if (estoque[indiceEncontrado] >= LIMITE_ESTOQUE) {
        printf("Erro: o estoque deste produto já está no limite de %d unidades.\n", LIMITE_ESTOQUE);
        return;
    }

    /* 2) quantidade (> 0) */
    lerQuantidadeCompra();
    if (fimEntrada == 1) {
        return;
    }
    quantidadeCompra = inteiroLido;

    /* 3) custo unitário (> 0) */
    strcpy(rotuloCampo, "Custo unitário (R$)");
    lerRealMaiorQueZero();
    if (fimEntrada == 1) {
        return;
    }
    custoCompra = realLido;

    /* 4) o histórico tem espaço? */
    if (totalMov >= MAX_MOV) {
        printf("Erro: histórico de movimentações cheio (%d). Compra não registrada.\n", MAX_MOV);
        return;
    }

    /* 5) calcula o total e o NOVO custo médio (ainda sem gravar nada).
          O divisor (estoque + quantidadeCompra) nunca é zero, porque
          quantidadeCompra > 0 e o estoque nunca é negativo. */
    totalCompra = quantidadeCompra * custoCompra;
    novoCustoMedio = (estoque[indiceEncontrado] * custoMedio[indiceEncontrado]
                      + quantidadeCompra * custoCompra)
                     / (estoque[indiceEncontrado] + quantidadeCompra);

    /* 6) resumo + confirmação */
    printf("\n----- Resumo da compra -----\n");
    printf("Produto .........: %s - %s\n", nome[indiceEncontrado], marca[indiceEncontrado]);
    printf("Quantidade ......: %d\n", quantidadeCompra);
    printf("Custo unitário ..: R$ %.2f\n", custoCompra);
    printf("Total da compra .: R$ %.2f\n", totalCompra);
    printf("Custo médio atual: R$ %.2f\n", custoMedio[indiceEncontrado]);
    printf("Novo custo médio : R$ %.2f\n", novoCustoMedio);

    lerConfirmacaoCompra();
    if (fimEntrada == 1) {
        return;
    }
    if (respostaConfirmada == 0) {
        printf("Compra cancelada.\n");
        return;
    }

    /* 7) confirmou: agora sim altera os dados (a ordem importa!) */
    custoMedio[indiceEncontrado] = novoCustoMedio;               /* primeiro o custo médio... */
    estoque[indiceEncontrado] = estoque[indiceEncontrado] + quantidadeCompra;   /* ...depois o estoque */

    /* 8) grava no histórico de movimentações */
    notaMov[totalMov] = proximaNotaEntrada;
    tipoMov[totalMov] = 1;                                       /* 1 = COMPRA */
    indiceProdutoMov[totalMov] = indiceEncontrado;
    quantidadeMov[totalMov] = quantidadeCompra;
    valorMov[totalMov] = totalCompra;

    /* 9) acumuladores: a compra é paga pelo caixa da loja */
    totalCompras = totalCompras + totalCompra;
    saldoCaixa = saldoCaixa - totalCompra;

    printf("Compra registrada, nota de entrada nº %d\n", proximaNotaEntrada);

    /* 10) só agora avança os contadores */
    proximaNotaEntrada++;
    totalMov++;
}
```

**3. Explicação das partes principais**

- **Reaproveitamento.** Usei `pedirCodigoEBuscar()`, `lerInteiro()`, `lerRealMaiorQueZero()` e `conferirFimDaLinha()`, que já existem. Letras e lixo como "12abc" são rejeitados sem travar, e o EOF é tratado com `fimEntrada`.
- **Por que `lerQuantidadeCompra()` é nova.** A `lerInteiroNaoNegativo()` aceita zero, e aqui a quantidade precisa ser maior que zero. Escrevi uma leitura própria, com a mesma estrutura de laço e mensagens das anteriores.
- **Limite de estoque (`LIMITE_ESTOQUE`).** Isso é uma validação extra que você não pediu. Sem ela, uma quantidade como 2000000000 faria `estoque + quantidade` estourar o `int`. O teste antes do laço evita também um laço sem saída, caso o produto já esteja no limite.
- **Ordem do fluxograma.** Segui a Figura 4: o histórico cheio só é verificado depois de ler quantidade e custo. Se você preferir avisar logo no começo, basta mover esse `if` para antes do `pedirCodigoEBuscar()`.
- **Custo médio ponderado.** A fórmula é (estoque × custoMedio + qtd × custo) ÷ (estoque + qtd). Ela é calculada antes do resumo, porque o resumo precisa mostrar o novo valor, mas fica na variável `novoCustoMedio`. O vetor `custoMedio` só é alterado depois do "S".
- **Ordem na hora de gravar.** O custo médio é atualizado antes do estoque, porque a fórmula usa o estoque antigo. Se o estoque fosse somado primeiro, o resultado sairia errado.
- **Divisão por zero.** O divisor `estoque + quantidadeCompra` nunca é zero, porque a quantidade é maior que zero e o estoque nunca é negativo. Deixei esse comentário no código, como você pediu.
- **Confirmação S/N.** Usei `scanf(" %c")` seguido de `conferirFimDaLinha()`. Assim "SIM" ou "sn" são recusados, e só `S`, `s`, `N` ou `n` valem.
- **Nota e histórico.** A nota usa `proximaNotaEntrada`, que só é incrementada depois de mostrada. O mesmo vale para `totalMov`, que é o índice onde o movimento foi gravado. Os cinco vetores de movimentação usam o mesmo índice, como nos outros vetores paralelos.
- **Caixa.** `saldoCaixa` pode ficar negativo, porque o saldo inicial é 0 e você pediu apenas para descontar. Não bloqueei a compra nesse caso. Se quiser um aviso ou um bloqueio, é só pedir.

**4. Testes que você deve fazer**

Use o produto 1 (Whey Protein), que começa com estoque 20 e custo médio R$ 80,00.

1. **Compra normal.** Código 1, quantidade 10, custo 95. O total deve ser R$ 950,00 e o novo custo médio R$ 85,00, que é (20×80 + 10×95) ÷ 30. Confirme com S. A nota deve ser nº 1, o estoque 30 e o `saldoCaixa` -950. Confira em "Produtos > Listar".
2. **Cancelamento.** Repita a compra e responda N. Deve aparecer "Compra cancelada." e nada pode mudar na listagem, nem a nota (a próxima compra ainda será a nº 1).
3. **Segunda compra.** Registre outra compra e confira se a nota é a nº 2 e se o custo médio parte do valor já atualizado.
4. **Código inexistente.** Digite 99 e deve aparecer "produto não encontrado".
5. **Código com letras.** Digite `abc` e deve aparecer "Código inválido", voltando ao menu sem travar.
6. **Produto inativo.** Inative um produto no menu Produtos e tente comprar. Deve aparecer o erro de produto inativo.
7. **Quantidade inválida.** Teste `0`, `-5`, `abc` e `3,5`. Todas devem ser recusadas, e a pergunta deve se repetir.
8. **Custo inválido.** Teste `0`, `-1`, `abc` e `12,50` (com vírgula). Todos devem ser recusados.
9. **Resposta inválida na confirmação.** Digite `x`, `SIM` e uma linha vazia. As duas primeiras devem pedir "Digite apenas S ou N."
10. **Caso de borda: estoque zero.** Cadastre um produto com estoque inicial 0 e compre 5 unidades a R$ 10,00. O novo custo médio deve ser R$ 10,00, ou seja, o custo da compra.
11. **Caso de borda: histórico cheio.** Faça 200 compras (MAX_MOV). Dá para automatizar com um arquivo de entrada redirecionado, por exemplo `./programa < entrada.txt`. Na compra 201, depois de digitar quantidade e custo, deve aparecer o erro de histórico cheio e nada pode ser alterado.
12. **Caso de borda: quantidade enorme.** Digite `2000000000` como quantidade. Deve ser recusada pelo limite de estoque.
13. **Fim da entrada.** Pressione Ctrl+D no meio da compra. O programa deve encerrar sem laço infinito.

Quando validar este módulo, me avise e me envie o código atualizado para eu continuar com o próximo.


---

## Módulo 5 – Venda e brinde

### Resposta ao prompt v1

Aqui está um módulo de vendas completo em C (um único arquivo, `vendas.c`). Os valores são guardados em centavos (`long`) para evitar erros de arredondamento de `float`.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUTOS 50
#define MAX_ITENS    50

typedef struct {
    int  codigo;
    char nome[40];
    long preco;      /* em centavos */
    int  estoque;
} Produto;

typedef struct {
    int idx;         /* posição no vetor de produtos */
    int qtd;
    int brinde;      /* 1 = brinde (não cobra, mas baixa estoque) */
} Item;

typedef enum { PIX = 1, DEBITO, CREDITO, DINHEIRO } Pagamento;

/* ---------- "banco de dados" em memória ---------- */
static Produto produtos[MAX_PRODUTOS] = {
    {1, "Camiseta",        4990, 20},
    {2, "Calca Jeans",    12990, 10},
    {3, "Tenis",          25990,  5},
    {4, "Bone",            3990, 15},
    {5, "Meia (par)",      1990, 40},
};
static int n_produtos = 5;

static Item carrinho[MAX_ITENS];
static int  n_itens = 0;
static double desconto_pct = 0.0;   /* desconto percentual */
static long   desconto_val = 0;     /* desconto em valor fixo (centavos) */

/* ---------- utilitários de entrada ---------- */
static void ler_linha(char *buf, size_t n) {
    if (!fgets(buf, (int)n, stdin)) { buf[0] = '\0'; return; }
    buf[strcspn(buf, "\n")] = '\0';
}

static int ler_int(const char *msg) {
    char buf[64], *fim;
    for (;;) {
        printf("%s", msg);
        ler_linha(buf, sizeof buf);
        long v = strtol(buf, &fim, 10);
        if (fim != buf && *fim == '\0') return (int)v;
        printf("Entrada invalida.\n");
    }
}

/* aceita "12,50" ou "12.50"; devolve centavos */
static long ler_dinheiro(const char *msg) {
    char buf[64], *fim;
    for (;;) {
        printf("%s", msg);
        ler_linha(buf, sizeof buf);
        for (char *p = buf; *p; p++) if (*p == ',') *p = '.';
        double v = strtod(buf, &fim);
        if (fim != buf && *fim == '\0' && v >= 0) return (long)(v * 100 + 0.5);
        printf("Valor invalido.\n");
    }
}

static double ler_double(const char *msg) {
    char buf[64], *fim;
    for (;;) {
        printf("%s", msg);
        ler_linha(buf, sizeof buf);
        for (char *p = buf; *p; p++) if (*p == ',') *p = '.';
        double v = strtod(buf, &fim);
        if (fim != buf && *fim == '\0' && v >= 0) return v;
        printf("Valor invalido.\n");
    }
}

static void imprime_reais(long c) {
    printf("R$ %ld,%02ld", c / 100, c % 100);
}

/* ---------- lógica de produtos / carrinho ---------- */
static int buscar_produto(int codigo) {
    for (int i = 0; i < n_produtos; i++)
        if (produtos[i].codigo == codigo) return i;
    return -1;
}

static int qtd_reservada(int idx) {
    int total = 0;
    for (int i = 0; i < n_itens; i++)
        if (carrinho[i].idx == idx) total += carrinho[i].qtd;
    return total;
}

static long calcular_subtotal(void) {
    long s = 0;
    for (int i = 0; i < n_itens; i++)
        if (!carrinho[i].brinde)
            s += produtos[carrinho[i].idx].preco * carrinho[i].qtd;
    return s;
}

static long calcular_desconto(long subtotal) {
    long d = desconto_val + (long)(subtotal * desconto_pct / 100.0 + 0.5);
    return d > subtotal ? subtotal : d;
}

static void listar_produtos(void) {
    printf("\n%-6s %-20s %-12s %s\n", "Cod", "Produto", "Preco", "Estoque");
    for (int i = 0; i < n_produtos; i++) {
        printf("%-6d %-20s ", produtos[i].codigo, produtos[i].nome);
        imprime_reais(produtos[i].preco);
        printf("    %d (livre: %d)\n", produtos[i].estoque,
               produtos[i].estoque - qtd_reservada(i));
    }
}

static void adicionar_item(int brinde) {
    if (n_itens >= MAX_ITENS) { printf("Carrinho cheio.\n"); return; }
    listar_produtos();
    int idx = buscar_produto(ler_int("Codigo do produto (0 cancela): "));
    if (idx < 0) { printf("Produto nao encontrado ou cancelado.\n"); return; }

    int livre = produtos[idx].estoque - qtd_reservada(idx);
    int qtd = ler_int("Quantidade: ");
    if (qtd <= 0)    { printf("Quantidade invalida.\n"); return; }
    if (qtd > livre) { printf("Estoque insuficiente (disponivel: %d).\n", livre); return; }

    carrinho[n_itens++] = (Item){ idx, qtd, brinde };
    printf("%s: %d x %s adicionado.\n", brinde ? "Brinde" : "Item",
           qtd, produtos[idx].nome);
}

static void mostrar_carrinho(void) {
    if (n_itens == 0) { printf("\nCarrinho vazio.\n"); return; }
    printf("\n--- Carrinho ---\n");
    for (int i = 0; i < n_itens; i++) {
        Produto *p = &produtos[carrinho[i].idx];
        printf("%2d) %-20s x%-3d ", i + 1, p->nome, carrinho[i].qtd);
        if (carrinho[i].brinde) printf("BRINDE");
        else imprime_reais(p->preco * carrinho[i].qtd);
        printf("\n");
    }
    long sub = calcular_subtotal(), d = calcular_desconto(sub);
    printf("Subtotal: "); imprime_reais(sub);
    printf("\nDesconto: "); imprime_reais(d);
    printf("\nTotal:    "); imprime_reais(sub - d);
    printf("\n");
}

static void remover_item(void) {
    mostrar_carrinho();
    if (n_itens == 0) return;
    int pos = ler_int("Numero do item a remover (0 cancela): ");
    if (pos < 1 || pos > n_itens) return;
    for (int i = pos - 1; i < n_itens - 1; i++) carrinho[i] = carrinho[i + 1];
    n_itens--;
    printf("Item removido.\n");
}

static void aplicar_desconto(void) {
    long sub = calcular_subtotal();
    if (sub == 0) { printf("Nada a descontar.\n"); return; }
    printf("1) Percentual   2) Valor fixo   3) Remover desconto\n");
    int op = ler_int("Opcao: ");
    desconto_pct = 0; desconto_val = 0;
    if (op == 1) {
        double p = ler_double("Percentual (0-100): ");
        if (p > 100) { printf("Percentual invalido.\n"); return; }
        desconto_pct = p;
    } else if (op == 2) {
        long v = ler_dinheiro("Valor do desconto (R$): ");
        if (v > sub) { printf("Desconto maior que o subtotal.\n"); return; }
        desconto_val = v;
    } else if (op != 3) {
        printf("Opcao invalida.\n"); return;
    }
    printf("Desconto atualizado.\n");
}

static void limpar_venda(void) {
    n_itens = 0; desconto_pct = 0; desconto_val = 0;
}

/* ---------- finalização ---------- */
static int finalizar_venda(void) {
    if (n_itens == 0) { printf("Carrinho vazio.\n"); return 0; }

    long sub = calcular_subtotal();
    long total = sub - calcular_desconto(sub);
    mostrar_carrinho();

    printf("\nForma de pagamento:\n1) Pix  2) Debito  3) Credito  4) Dinheiro\n");
    int forma = ler_int("Opcao (0 cancela): ");
    int parcelas = 1;
    long recebido = 0, troco = 0;

    switch (forma) {
    case PIX: case DEBITO:
        break;
    case CREDITO:
        do parcelas = ler_int("Parcelas (1-12): ");
        while (parcelas < 1 || parcelas > 12);
        break;
    case DINHEIRO:
        if (total > 0) {
            do {
                recebido = ler_dinheiro("Valor recebido (R$): ");
                if (recebido < total) printf("Valor insuficiente.\n");
            } while (recebido < total);
            troco = recebido - total;
        }
        break;
    default:
        printf("Pagamento cancelado.\n");
        return 0;
    }

    /* baixa no estoque (inclui brindes) */
    for (int i = 0; i < n_itens; i++)
        produtos[carrinho[i].idx].estoque -= carrinho[i].qtd;

    static const char *nomes[] = {"", "Pix", "Debito", "Credito", "Dinheiro"};
    printf("\n====== VENDA CONCLUIDA ======\n");
    mostrar_carrinho();
    printf("Pagamento: %s", nomes[forma]);
    if (forma == CREDITO) {
        printf(" em %dx de ", parcelas);
        imprime_reais(total / parcelas);
    }
    if (forma == DINHEIRO) {
        printf("\nRecebido: "); imprime_reais(recebido);
        printf("  Troco: ");   imprime_reais(troco);
    }
    printf("\n=============================\n");
    limpar_venda();
    return 1;
}

/* ---------- menu ---------- */
int main(void) {
    for (;;) {
        printf("\n===== VENDAS =====\n"
               "1) Listar produtos\n"
               "2) Adicionar item\n"
               "3) Adicionar BRINDE (sem cobrar)\n"
               "4) Remover item\n"
               "5) Ver carrinho\n"
               "6) Aplicar desconto\n"
               "7) Finalizar venda\n"
               "8) Cancelar venda\n"
               "0) Sair\n");
        switch (ler_int("Opcao: ")) {
        case 1: listar_produtos();      break;
        case 2: adicionar_item(0);      break;
        case 3: adicionar_item(1);      break;
        case 4: remover_item();         break;
        case 5: mostrar_carrinho();     break;
        case 6: aplicar_desconto();     break;
        case 7: finalizar_venda();      break;
        case 8: limpar_venda(); printf("Venda cancelada.\n"); break;
        case 0: return 0;
        default: printf("Opcao invalida.\n");
        }
    }
}
```

Compile e rode com:

```
gcc -Wall -Wextra -o vendas vendas.c && ./vendas
```

Como funciona:

- **Produtos e quantidade:** o vendedor escolhe o código e a quantidade. O programa considera o que já está no carrinho, então não deixa vender mais do que existe em estoque.
- **Desconto:** pode ser percentual ou em valor fixo, e nunca passa do subtotal. O desconto vale para a venda toda.
- **Pagamento:**
  - Pix e débito: pagamento direto.
  - Crédito: pede o número de parcelas, de 1 a 12, sem juros.
  - Dinheiro: pede o valor recebido, valida se cobre o total e calcula o troco.
- **Brinde:** a opção 3 adiciona o item ao carrinho com preço zero, fora do subtotal. Ao finalizar, ele sai do estoque como qualquer outro item, e no recibo aparece como "BRINDE".
- **Baixa de estoque:** só acontece ao finalizar a venda. Cancelar a venda ou remover itens não mexe no estoque.

Não compilei nem executei o código aqui. Limitações e melhorias possíveis:

- Os dados ficam só em memória e se perdem ao fechar o programa. Dá para gravar produtos e vendas em arquivo.
- O desconto não é limitado por perfil de usuário, então qualquer vendedor pode dar qualquer percentual. Vale colocar um teto ou exigir senha de gerente.
- O crédito não tem juros por parcela.

Posso adaptar para cadastro de produtos, persistência em arquivo ou relatório de vendas do dia, se quiser.

### Resposta ao prompt v2

# Módulo 5: Venda e Brinde

## 1. Resumo
- **Venda** lê o cliente (0 = consumidor final) e monta um carrinho de até 20 itens, com preço sugerido, desconto de 0 a 100 e forma de pagamento. Mostra o resumo da nota e só grava depois do S.
- **Brinde** usa o mesmo carrinho, mas sem cliente, preço, desconto ou pagamento. O valor gravado é quantidade × custoMedio.
- As duas operações usam a mesma numeração `proximaNotaSaida`. Ao final, as duas chamam `avisarEstoqueBaixo()`.
- As partes comuns ficam em funções auxiliares, e a global `modoBrinde` (0 ou 1) decide o que muda entre as duas.

## 2. Código

Cole este bloco depois do Módulo 4 e **apague os dois stubs** `registrarVenda()` e `registrarBrinde()`. Os outros stubs continuam como estão.

```c
/* ================================================================
   MÓDULO 5 – VENDA E BRINDE
   ================================================================ */

/* ---------- novas constantes ---------- */
#define MAX_ITENS_NOTA     20         /* máximo de itens por nota */
#define LIMITE_PRECO_VENDA 100000.0   /* preço unitário máximo aceito (evita valores absurdos) */

/* ---------- novas variáveis globais: carrinho (vetores paralelos) ---------- */
int   carrinhoIndice[MAX_ITENS_NOTA];   /* índice do produto nos vetores de produtos */
int   carrinhoQtd[MAX_ITENS_NOTA];      /* quantidade de cada item */
float carrinhoPreco[MAX_ITENS_NOTA];    /* preço unitário de cada item (0 no brinde) */
int   totalItensCarrinho = 0;           /* quantos itens já estão no carrinho */

/* ---------- novas variáveis globais: controle da nota ---------- */
int   modoBrinde = 0;                   /* 0 = venda, 1 = brinde */
int   clienteVendaOk = 0;               /* 1 = cliente válido */
int   codigoClienteVenda = 0;           /* código do cliente digitado (0 = consumidor final) */
int   indiceClienteVenda = -1;          /* posição do cliente nos vetores de clientes */
int   formaPagamento = 0;               /* 1-Pix, 2-Débito, 3-Crédito, 4-Dinheiro */
int   estoqueDisponivel = 0;            /* estoque do produto menos o que já está no carrinho */
int   quantidadeItem = 0;               /* quantidade do item que está sendo digitado */
float precoItem = 0;                    /* preço unitário do item que está sendo digitado */
float precoSugerido = 0;                /* custoMedio x (1 + margem) */

/* ---------- novas variáveis globais: valores da nota ---------- */
float subtotal = 0;                     /* soma de quantidade x preço dos itens */
float descontoPercentual = 0;           /* desconto de 0 a 100 */
float totalVenda = 0;                   /* subtotal já com desconto */
float valorLiquido = 0;                 /* total menos a taxa do cartão (se crédito) */
float totalCustoBrinde = 0;             /* soma de quantidade x custoMedio no brinde */

/* Esvazia o carrinho para começar uma nota nova */
void limparCarrinho(void) {
    totalItensCarrinho = 0;
    subtotal = 0;
    totalCustoBrinde = 0;
}

/* ---------- leituras da venda ---------- */

/* Lê o código do cliente. Resultado: clienteVendaOk (1 = pode continuar) */
void lerClienteDaVenda(void) {
    int i;

    clienteVendaOk = 0;
    indiceClienteVenda = -1;

    printf("Código do cliente (0 = consumidor final): ");
    lerInteiro();
    if (fimEntrada == 1) {
        return;
    }
    if (leuNumero == 0) {
        printf("Código inválido. Digite apenas números.\n");
        return;
    }

    codigoClienteVenda = inteiroLido;
    if (codigoClienteVenda == 0) {
        printf("Cliente: consumidor final\n");
        clienteVendaOk = 1;
        return;
    }

    for (i = 0; i < totalClientes && indiceClienteVenda == -1; i++) {
        if (codigoCliente[i] == codigoClienteVenda) {
            indiceClienteVenda = i;
        }
    }
    if (indiceClienteVenda == -1) {
        printf("Erro: cliente não encontrado.\n");
        return;
    }

    printf("Cliente: %s\n", nomeCliente[indiceClienteVenda]);
    clienteVendaOk = 1;
}

/* Lê o desconto (0 a 100). Resultado em descontoPercentual */
void lerDescontoVenda(void) {
    int retorno;
    int valido = 0;

    while (valido == 0) {
        printf("Desconto em %% (0 a 100): ");
        leuNumero = 0;
        retorno = scanf("%f", &realLido);
        if (retorno == EOF) {
            fimEntrada = 1;
            return;
        }
        if (retorno == 1) {
            conferirFimDaLinha();
        } else {
            limparBuffer();
        }

        if (leuNumero == 0) {
            printf("Valor inválido. Digite apenas números (use ponto, ex.: 10.5).\n");
        } else if (!(realLido >= 0 && realLido <= 100)) {   /* escrito assim para recusar também "nan" */
            printf("O desconto deve estar entre 0 e 100.\n");
        } else {
            descontoPercentual = realLido;
            valido = 1;
        }
    }
}

/* Lê a forma de pagamento (1 a 4). Resultado em formaPagamento */
void lerFormaPagamento(void) {
    int valido = 0;

    while (valido == 0) {
        printf("\nForma de pagamento:\n");
        printf("1 - Pix\n");
        printf("2 - Débito\n");
        printf("3 - Crédito\n");
        printf("4 - Dinheiro\n");
        printf("Escolha: ");
        lerInteiro();
        if (fimEntrada == 1) {
            return;
        }
        if (leuNumero == 0) {
            printf("Valor inválido. Digite apenas números inteiros.\n");
        } else if (inteiroLido < 1 || inteiroLido > 4) {
            printf("Opção inválida. Escolha de 1 a 4.\n");
        } else {
            formaPagamento = inteiroLido;
            valido = 1;
        }
    }
}

/* Calcula totalVenda e valorLiquido a partir do subtotal */
void calcularTotaisVenda(void) {
    totalVenda = subtotal - subtotal * descontoPercentual / 100;
    if (formaPagamento == 3) {
        valorLiquido = totalVenda * (1 - TAXA_CARTAO);   /* crédito: desconta a taxa */
    } else {
        valorLiquido = totalVenda;
    }
}

/* ---------- carrinho (comum a venda e brinde) ---------- */

/* Usa indiceEncontrado: estoqueDisponivel = estoque - o que esse produto já tem no carrinho */
void calcularEstoqueDisponivel(void) {
    int i;
    int jaNoCarrinho = 0;

    for (i = 0; i < totalItensCarrinho; i++) {
        if (carrinhoIndice[i] == indiceEncontrado) {
            jaNoCarrinho = jaNoCarrinho + carrinhoQtd[i];
        }
    }
    estoqueDisponivel = estoque[indiceEncontrado] - jaNoCarrinho;
}

/* Lê a quantidade do item (> 0 e <= estoqueDisponivel). Resultado em quantidadeItem */
void lerQuantidadeItem(void) {
    int valido = 0;

    while (valido == 0) {
        printf("Quantidade (disponível: %d): ", estoqueDisponivel);
        lerInteiro();
        if (fimEntrada == 1) {
            return;
        }
        if (leuNumero == 0) {
            printf("Valor inválido. Digite apenas números inteiros.\n");
        } else if (inteiroLido <= 0) {
            printf("A quantidade deve ser maior que zero.\n");
        } else if (inteiroLido > estoqueDisponivel) {
            printf("Estoque insuficiente. Disponível: %d.\n", estoqueDisponivel);
        } else {
            quantidadeItem = inteiroLido;
            valido = 1;
        }
    }
}

/* Mostra o preço sugerido e o de cadastro e lê o preço unitário. Resultado em precoItem */
void lerPrecoItem(void) {
    int retorno;
    int valido = 0;

    /* 100.0 (e não 100): com inteiros, 40 / 100 daria 0 */
    precoSugerido = custoMedio[indiceEncontrado] * (1 + MARGEM_PADRAO / 100.0);
    printf("Preço sugerido (custo médio + %d%%): R$ %.2f\n", MARGEM_PADRAO, precoSugerido);
    printf("Preço de cadastro: R$ %.2f\n", preco[indiceEncontrado]);

    while (valido == 0) {
        printf("Preço unitário (R$): ");
        leuNumero = 0;
        retorno = scanf("%f", &realLido);
        if (retorno == EOF) {
            fimEntrada = 1;
            return;
        }
        if (retorno == 1) {
            conferirFimDaLinha();
        } else {
            limparBuffer();
        }

        if (leuNumero == 0) {
            printf("Valor inválido. Digite apenas números (use ponto, ex.: 12.50).\n");
        } else if (!(realLido > 0 && realLido <= LIMITE_PRECO_VENDA)) {
            printf("O preço deve ser maior que zero e no máximo R$ %.2f.\n", LIMITE_PRECO_VENDA);
        } else {
            precoItem = realLido;
            valido = 1;
        }
    }

    if (precoItem < custoMedio[indiceEncontrado]) {
        printf("ATENÇÃO: preço abaixo do custo médio, venda com prejuízo\n");
    }
}

/* Valida o produto que está em indiceEncontrado e, se tudo certo, coloca o item no carrinho */
void adicionarItemAoCarrinho(void) {
    if (indiceEncontrado == -1) {
        printf("Erro: produto não encontrado.\n");
        return;
    }
    if (ativo[indiceEncontrado] == 0) {
        printf("Erro: produto inativo.\n");
        return;
    }

    calcularEstoqueDisponivel();
    if (estoqueDisponivel <= 0) {
        printf("Erro: sem estoque disponível deste produto.\n");
        return;
    }

    printf("Produto: %s - %s\n", nome[indiceEncontrado], marca[indiceEncontrado]);

    lerQuantidadeItem();
    if (fimEntrada == 1) {
        return;
    }

    if (modoBrinde == 0) {
        lerPrecoItem();
        if (fimEntrada == 1) {
            return;
        }
    } else {
        precoItem = 0;                           /* brinde não tem preço */
        printf("Custo médio do brinde: R$ %.2f por unidade\n", custoMedio[indiceEncontrado]);
    }

    /* tudo validado: guarda nos vetores do carrinho */
    carrinhoIndice[totalItensCarrinho] = indiceEncontrado;
    carrinhoQtd[totalItensCarrinho] = quantidadeItem;
    carrinhoPreco[totalItensCarrinho] = precoItem;

    if (modoBrinde == 0) {
        subtotal = subtotal + quantidadeItem * precoItem;
    } else {
        totalCustoBrinde = totalCustoBrinde + quantidadeItem * custoMedio[indiceEncontrado];
    }
    totalItensCarrinho++;
    printf("Item adicionado ao carrinho.\n");
}

/* Repete: pede o código (0 encerra) até terminar ou o carrinho encher */
void montarCarrinho(void) {
    int terminou = 0;

    while (terminou == 0) {
        if (totalItensCarrinho >= MAX_ITENS_NOTA) {
            printf("Limite de %d itens por nota atingido. Itens encerrados.\n", MAX_ITENS_NOTA);
            terminou = 1;
        } else {
            printf("\nItem %d de %d (digite 0 para finalizar os itens)\n",
                   totalItensCarrinho + 1, MAX_ITENS_NOTA);
            pedirCodigoEBuscar();
            if (fimEntrada == 1) {
                return;
            }
            if (codigoDigitadoOk == 1 && codigoBuscado == 0) {
                terminou = 1;                    /* código 0: acabaram os itens */
            } else if (codigoDigitadoOk == 1) {
                adicionarItemAoCarrinho();
                if (fimEntrada == 1) {
                    return;
                }
            }
        }
    }
}

/* ---------- resumo, confirmação e gravação ---------- */

/* Mostra a nota inteira (venda ou brinde) */
void mostrarResumoNota(void) {
    int i;
    float unitario;

    if (modoBrinde == 0) {
        printf("\n----- Resumo da venda -----\n");
        if (codigoClienteVenda == 0) {
            printf("Cliente .........: consumidor final\n");
        } else {
            printf("Cliente .........: %s\n", nomeCliente[indiceClienteVenda]);
        }
    } else {
        printf("\n----- Resumo do brinde -----\n");
    }

    printf("%-5s %-22s %6s %12s %12s\n", "Item", "Produto", "Qtd", "Unitario", "Valor");
    for (i = 0; i < totalItensCarrinho; i++) {
        if (modoBrinde == 0) {
            unitario = carrinhoPreco[i];
        } else {
            unitario = custoMedio[carrinhoIndice[i]];      /* brinde mostra o custo */
        }
        printf("%-5d %-22.22s %6d %12.2f %12.2f\n", i + 1, nome[carrinhoIndice[i]],
               carrinhoQtd[i], unitario, carrinhoQtd[i] * unitario);
    }

    if (modoBrinde == 0) {
        printf("Subtotal ........: R$ %.2f\n", subtotal);
        printf("Desconto ........: %.2f%% (R$ %.2f)\n", descontoPercentual,
               subtotal * descontoPercentual / 100);
        printf("Total ...........: R$ %.2f\n", totalVenda);
        switch (formaPagamento) {
            case 1: printf("Pagamento ......: Pix\n");      break;
            case 2: printf("Pagamento ......: Débito\n");   break;
            case 3: printf("Pagamento ......: Crédito (taxa de %.0f%%)\n", TAXA_CARTAO * 100); break;
            case 4: printf("Pagamento ......: Dinheiro\n"); break;
        }
        printf("Valor líquido ...: R$ %.2f\n", valorLiquido);
    } else {
        printf("Custo total do brinde: R$ %.2f\n", totalCustoBrinde);
    }
}

/* Pergunta S/N até receber resposta válida. Resultado em respostaConfirmada */
void lerConfirmacaoNota(void) {
    char resposta = ' ';
    int retorno;
    int valido = 0;

    while (valido == 0) {
        if (modoBrinde == 0) {
            printf("Confirmar venda? (S/N): ");
        } else {
            printf("Confirmar brinde? (S/N): ");
        }
        retorno = scanf(" %c", &resposta);
        if (retorno == EOF) {
            fimEntrada = 1;
            return;
        }
        conferirFimDaLinha();                    /* rejeita "SIM", "sn" etc. */

        if (leuNumero == 0) {
            printf("Digite apenas S ou N.\n");
        } else if (resposta == 'S' || resposta == 's') {
            respostaConfirmada = 1;
            valido = 1;
        } else if (resposta == 'N' || resposta == 'n') {
            respostaConfirmada = 0;
            valido = 1;
        } else {
            printf("Digite apenas S ou N.\n");
        }
    }
}

/* Só é chamada DEPOIS da confirmação: baixa estoque, grava histórico e acumuladores */
void gravarNota(void) {
    int i;
    int indice;
    float valorItem;

    for (i = 0; i < totalItensCarrinho; i++) {
        indice = carrinhoIndice[i];

        if (modoBrinde == 0) {
            /* valor do item já com o desconto proporcional */
            valorItem = carrinhoQtd[i] * carrinhoPreco[i] * (1 - descontoPercentual / 100);
            tipoMov[totalMov] = 2;                                   /* 2 = VENDA */
            cmv = cmv + carrinhoQtd[i] * custoMedio[indice];         /* custo da mercadoria vendida */
        } else {
            valorItem = carrinhoQtd[i] * custoMedio[indice];         /* custo do brinde */
            tipoMov[totalMov] = 3;                                   /* 3 = BRINDE */
        }

        estoque[indice] = estoque[indice] - carrinhoQtd[i];          /* baixa o estoque */
        notaMov[totalMov] = proximaNotaSaida;
        indiceProdutoMov[totalMov] = indice;
        quantidadeMov[totalMov] = carrinhoQtd[i];
        valorMov[totalMov] = valorItem;
        totalMov++;
    }

    if (modoBrinde == 0) {
        faturamento = faturamento + totalVenda;
        saldoCaixa = saldoCaixa + valorLiquido;
        printf("Venda registrada, nota de saída nº %d\n", proximaNotaSaida);
    } else {
        printf("Brinde registrado, nota de saída nº %d\n", proximaNotaSaida);
    }
    proximaNotaSaida++;                          /* só agora avança a numeração */
}

/* Lista os produtos ativos com estoque <= estoque mínimo */
void avisarEstoqueBaixo(void) {
    int i;
    int achouAlgum = 0;

    for (i = 0; i < totalProdutos; i++) {
        if (ativo[i] == 1 && estoque[i] <= estoqueMinimo[i]) {
            if (achouAlgum == 0) {
                printf("\nATENÇÃO: produtos com estoque baixo (menor ou igual ao mínimo):\n");
                achouAlgum = 1;
            }
            printf(" - %s (%s): estoque %d, mínimo %d\n",
                   nome[i], marca[i], estoque[i], estoqueMinimo[i]);
        }
    }
}

/* Parte final comum: espaço no histórico, resumo, confirmação, gravação e alerta */
void finalizarNota(void) {
    if (totalMov + totalItensCarrinho > MAX_MOV) {
        printf("Erro: histórico sem espaço para %d itens (limite %d). Nota não registrada.\n",
               totalItensCarrinho, MAX_MOV);
        return;
    }

    mostrarResumoNota();
    lerConfirmacaoNota();
    if (fimEntrada == 1) {
        return;
    }
    if (respostaConfirmada == 0) {
        if (modoBrinde == 0) {
            printf("Venda cancelada.\n");
        } else {
            printf("Brinde cancelado.\n");
        }
        return;
    }

    gravarNota();
    avisarEstoqueBaixo();
}

/* ---------- opção 4 do menu principal (substitui o stub) ---------- */
void registrarVenda(void) {
    modoBrinde = 0;
    limparCarrinho();
    printf("\n--- Registrar Venda ---\n");

    if (totalMov >= MAX_MOV) {
        printf("Erro: histórico de movimentações cheio (%d). Venda não registrada.\n", MAX_MOV);
        return;
    }

    lerClienteDaVenda();
    if (fimEntrada == 1 || clienteVendaOk == 0) {
        return;
    }

    montarCarrinho();
    if (fimEntrada == 1) {
        return;
    }
    if (totalItensCarrinho == 0) {
        printf("Carrinho vazio. Venda cancelada.\n");
        return;
    }

    lerDescontoVenda();
    if (fimEntrada == 1) {
        return;
    }
    lerFormaPagamento();
    if (fimEntrada == 1) {
        return;
    }

    calcularTotaisVenda();
    finalizarNota();
}

/* ---------- opção 5 do menu principal (substitui o stub) ---------- */
void registrarBrinde(void) {
    modoBrinde = 1;
    limparCarrinho();
    printf("\n--- Registrar Brinde ---\n");

    if (totalMov >= MAX_MOV) {
        printf("Erro: histórico de movimentações cheio (%d). Brinde não registrado.\n", MAX_MOV);
        return;
    }

    montarCarrinho();
    if (fimEntrada == 1) {
        return;
    }
    if (totalItensCarrinho == 0) {
        printf("Carrinho vazio. Brinde cancelado.\n");
        return;
    }

    finalizarNota();
}
```

## 3. Explicação das partes principais

- **Carrinho em vetores paralelos.** `carrinhoIndice`, `carrinhoQtd` e `carrinhoPreco` seguem a mesma ideia dos vetores de produtos: o item `i` está na posição `i` dos três. `totalItensCarrinho` diz quantos itens existem e é zerado em `limparCarrinho()` no início de cada nota.
- **Venda e brinde sem repetir código.** `modoBrinde` é consultada com `if` dentro das funções compartilhadas (`adicionarItemAoCarrinho`, `mostrarResumoNota`, `gravarNota` etc.). `registrarVenda()` e `registrarBrinde()` ficam curtas: cada uma prepara o que é só dela e chama `montarCarrinho()` e `finalizarNota()`.
- **Estoque disponível.** `calcularEstoqueDisponivel()` soma o que o produto já tem no carrinho e subtrai do estoque. Assim, dois itens do mesmo produto na mesma nota nunca passam do estoque real. O mesmo produto pode entrar em linhas separadas, até com preços diferentes.
- **O código 0.** Nenhum produto tem código 0, porque `proximoCodigoProduto` começa em 1. Por isso `pedirCodigoEBuscar()` serve sem alteração. Em `montarCarrinho()` eu testo `codigoDigitadoOk == 1 && codigoBuscado == 0` antes de tratar "não encontrado".
- **Pegadinha do preço sugerido.** `MARGEM_PADRAO` é `int`, então `40 / 100` daria 0 e o preço sugerido seria igual ao custo. Por isso uso `MARGEM_PADRAO / 100.0`.
- **Validações extras.**
  - O desconto é testado com `!(realLido >= 0 && realLido <= 100)` para recusar também `nan`, que passaria num `if (x < 0 || x > 100)`.
  - O preço tem teto de `LIMITE_PRECO_VENDA` pelo mesmo motivo, e para evitar valores absurdos.
  - A divisão é sempre por 100, uma constante, então não há divisão por zero.
- **Gravação só depois do S.** Até a confirmação, só o carrinho é alterado. `gravarNota()` baixa o estoque, grava o histórico (`tipoMov` 2 ou 3), soma `cmv` (só na venda), `faturamento` e `saldoCaixa`. Só no fim ela incrementa `proximaNotaSaida`, para a numeração não pular se a nota for cancelada.
- **Valor do item no histórico.** Na venda é `qtd × preço × (1 − desconto/100)`. Assim a soma dos itens bate com o total da nota, e no brinde é `qtd × custoMedio`.
- **Espaço no histórico.** O `if (totalMov + totalItensCarrinho > MAX_MOV)` fica em `finalizarNota()`, antes do resumo, como pedido. Há também uma checagem rápida `totalMov >= MAX_MOV` no início, para não montar um carrinho em vão.
- **Fim de entrada.** Toda função que lê do teclado testa `fimEntrada` logo depois, como nos módulos anteriores, para não travar com Ctrl+D.
- **Decisões minhas.** Estas duas escolhas não estavam no enunciado:
  - Cliente inexistente cancela a venda, como o módulo de compra faz com produto inexistente.
  - O alerta de estoque baixo olha todos os produtos **ativos**, não só os da nota.

## 4. Testes que você deve fazer

1. **Venda simples.** Cliente 0, produto 1, quantidade 2, preço 129.90, desconto 0, Pix, S. Confira a nota nº 1, o estoque 20 → 18, e faturamento e caixa subindo 259.80.
2. **Crédito.** Venda de R$ 100,00 total no crédito: o valor líquido deve ser R$ 95,00. O faturamento sobe 100 e o caixa sobe 95.
3. **Desconto.** Subtotal 200, desconto 10 e dinheiro: total 180,00. Teste também desconto 100 (total 0, aceito), 100.5, -1 e `abc` (recusados).
4. **Carrinho com vários itens.** Dois produtos diferentes, depois confira no histórico os valores proporcionais ao desconto.
5. **Borda: mesmo produto duas vezes.** O Whey tem 20 em estoque. Adicione 15 e, no segundo item do mesmo produto, o programa deve oferecer "disponível: 5". Peça 6 (recusado) e depois 5 (aceito).
6. **Borda: limite de 20 itens.** Adicione 20 itens (um produto com estoque alto ou vários). Na 21ª rodada o programa encerra os itens sozinho.
7. **Borda: histórico cheio.** Com `MAX_MOV` temporariamente em 3, tente uma venda de 4 itens. Deve aparecer o erro de espaço, sem mudar estoque nem caixa.
8. **Carrinho vazio.** Digite 0 logo no primeiro item. Deve aparecer "Carrinho vazio. Venda cancelada."
9. **Produtos inválidos.** Código inexistente, produto inativo (inative um no menu de produtos) e letra no lugar do código. Cada um deve dar mensagem e voltar a pedir o item.
10. **Quantidade e preço inválidos.** Quantidade 0, -3, `2x` e maior que o estoque. Preço 0, -5, `12,50` e `abc`. Todos devem ser recusados.
11. **Cliente.** Cliente inexistente (ex.: 99) cancela a venda. Cliente cadastrado mostra o nome no resumo.
12. **Cancelar na confirmação.** Responda N e confira que estoque, histórico, caixa e número da nota não mudaram. Responda `SIM` e veja o pedido de apenas S ou N.
13. **Brinde.** Brinde de 2 Whey (custo 80): histórico com `tipoMov = 3` e valor 160, estoque baixando, e faturamento e caixa **sem mudança**. A nota continua a sequência da venda.
14. **Alerta de estoque baixo.** Venda 15 unidades de Creatina (estoque 15 → 0, mínimo 4): o aviso deve listar a Creatina. Teste também o limite exato, estoque igual ao mínimo.
15. **Preço com prejuízo.** Digite um preço abaixo do custo médio: aparece o aviso, mas a venda segue.


---

## Módulo 6 – Despesas

### Resposta ao prompt v1

Aqui está um programa completo em C. Ele tem menu para cadastrar e listar despesas, mostra o total e salva tudo em arquivo, então os dados continuam na próxima vez que você abrir.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_DESC 64
#define TAM_CAT  32
#define ARQUIVO  "despesas.txt"

typedef struct {
    char   descricao[TAM_DESC];
    double valor;
    char   categoria[TAM_CAT];
} Despesa;

static Despesa *lista = NULL;
static int qtd = 0, capacidade = 0;

/* Lê uma linha do teclado, sem o '\n'. Troca ';' por ',' (usado como separador no arquivo). */
static void ler_texto(const char *msg, char *dest, size_t tam) {
    do {
        printf("%s", msg);
        if (!fgets(dest, (int)tam, stdin)) { dest[0] = '\0'; return; }
        dest[strcspn(dest, "\n")] = '\0';
        for (char *p = dest; *p; p++)
            if (*p == ';') *p = ',';
        if (dest[0] == '\0') printf("Campo nao pode ficar vazio.\n");
    } while (dest[0] == '\0');
}

/* Lê um valor positivo; aceita ponto ou virgula como separador decimal. */
static double ler_valor(const char *msg) {
    char buf[64], *fim;
    double v;
    for (;;) {
        printf("%s", msg);
        if (!fgets(buf, sizeof buf, stdin)) return 0;
        for (char *p = buf; *p; p++)
            if (*p == ',') *p = '.';
        v = strtod(buf, &fim);
        if (fim != buf && v > 0) return v;
        printf("Valor invalido. Digite um numero maior que zero.\n");
    }
}

static int garantir_espaco(void) {
    if (qtd < capacidade) return 1;
    int nova = capacidade ? capacidade * 2 : 16;
    Despesa *tmp = realloc(lista, nova * sizeof *lista);
    if (!tmp) { printf("Erro: sem memoria.\n"); return 0; }
    lista = tmp;
    capacidade = nova;
    return 1;
}

static void salvar(void) {
    FILE *f = fopen(ARQUIVO, "w");
    if (!f) { printf("Aviso: nao foi possivel salvar em %s.\n", ARQUIVO); return; }
    for (int i = 0; i < qtd; i++)
        fprintf(f, "%s;%.2f;%s\n", lista[i].descricao, lista[i].valor, lista[i].categoria);
    fclose(f);
}

static void carregar(void) {
    FILE *f = fopen(ARQUIVO, "r");
    if (!f) return;
    char linha[256];
    while (fgets(linha, sizeof linha, f)) {
        Despesa d;
        if (sscanf(linha, "%63[^;];%lf;%31[^\n]", d.descricao, &d.valor, d.categoria) == 3) {
            if (!garantir_espaco()) break;
            lista[qtd++] = d;
        }
    }
    fclose(f);
}

static void adicionar(void) {
    if (!garantir_espaco()) return;
    Despesa d;
    ler_texto("Descricao: ", d.descricao, sizeof d.descricao);
    d.valor = ler_valor("Valor (R$): ");
    ler_texto("Categoria: ", d.categoria, sizeof d.categoria);
    lista[qtd++] = d;
    salvar();
    printf("Despesa registrada!\n");
}

static void listar(void) {
    if (qtd == 0) { printf("Nenhuma despesa cadastrada.\n"); return; }
    double total = 0;
    printf("\n%-4s %-30s %-15s %12s\n", "N", "Descricao", "Categoria", "Valor (R$)");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < qtd; i++) {
        printf("%-4d %-30.30s %-15.15s %12.2f\n",
               i + 1, lista[i].descricao, lista[i].categoria, lista[i].valor);
        total += lista[i].valor;
    }
    printf("---------------------------------------------------------------\n");
    printf("%-50s %12.2f\n\n", "TOTAL", total);
}

static void remover(void) {
    if (qtd == 0) { printf("Nenhuma despesa cadastrada.\n"); return; }
    listar();
    char buf[16];
    printf("Numero da despesa a remover (0 cancela): ");
    if (!fgets(buf, sizeof buf, stdin)) return;
    int n = atoi(buf);
    if (n < 1 || n > qtd) { printf("Cancelado.\n"); return; }
    for (int i = n - 1; i < qtd - 1; i++) lista[i] = lista[i + 1];
    qtd--;
    salvar();
    printf("Despesa removida.\n");
}

int main(void) {
    carregar();
    char buf[16];
    int op;
    do {
        printf("=== Controle de Despesas da Loja ===\n"
               "1 - Adicionar despesa\n"
               "2 - Listar despesas e total\n"
               "3 - Remover despesa\n"
               "0 - Sair\n"
               "Opcao: ");
        if (!fgets(buf, sizeof buf, stdin)) break;
        op = atoi(buf);
        switch (op) {
            case 1: adicionar(); break;
            case 2: listar();    break;
            case 3: remover();   break;
            case 0: printf("Ate mais!\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (op != 0);
    free(lista);
    return 0;
}
```

**Como compilar e executar**

```bash
gcc -Wall -Wextra -o despesas despesas.c
./despesas
```

**O que o programa faz**
- **Cadastro:** cada despesa tem descrição, valor e categoria. O valor aceita vírgula ou ponto (`12,50` ou `12.50`) e precisa ser maior que zero.
- **Listagem:** mostra uma tabela numerada com o **total** no final.
- **Remoção:** você escolhe pelo número da listagem.
- **Persistência:** os dados ficam em `despesas.txt`, no formato `descricao;valor;categoria`. Por isso o `;` digitado é trocado por `,`.
- **Memória:** o vetor cresce sozinho com `realloc`, sem limite fixo de despesas.

Se quiser, posso acrescentar subtotal por categoria, filtro por categoria ou exportação em CSV.

### Resposta ao prompt v2

## 1. Resumo do módulo

O módulo 6 troca o stub `menuDespesas()` por um submenu em laço (1-Lançar, 2-Listar, 0-Voltar).
Ao lançar, o sistema bloqueia se o limite `MAX_DESPESAS` foi atingido. Depois lê a descrição (obrigatória), o valor (> 0) e a categoria (1 a 4), e só então grava nos vetores paralelos.
A gravação soma o valor em `totalDespesasValor` e desconta de `saldoCaixa`. Se o caixa ficar negativo, aparece "ATENÇÃO: caixa negativo" com o saldo.
Ao listar, o sistema mostra a tabela (nº, descrição, categoria pelo nome, valor), o total de cada categoria e o total geral.

## 2. Código do módulo (apague o stub antigo `menuDespesas` e coloque este bloco no lugar dele)

```c
/* ================================================================
   MÓDULO 6 – DESPESAS
   (usa os vetores descricaoDespesa, valorDespesa, categoriaDespesa e
    totalDespesas, e os acumuladores totalDespesasValor e saldoCaixa,
    que já existem no código atual)
   ================================================================ */

/* ---------- nova constante ---------- */
#define LIMITE_VALOR_DESPESA 1000000.0   /* valor máximo aceito por despesa (evita números absurdos) */

/* ---------- novas variáveis globais ---------- */

/* Nomes das 4 categorias. A categoria 1 está na linha 0, a 2 na linha 1, e assim por diante */
char  nomeCategoriaDespesa[4][20] = {"Aluguel", "Energia/Água", "Salários", "Outras"};

char  descricaoDespesaTemp[50];      /* dados da despesa em lançamento (ainda não gravados) */
float valorDespesaTemp = 0;
int   categoriaDespesaTemp = 0;

float totalPorCategoria[4];          /* soma de cada categoria (calculada ao listar) */

/* ---------- leituras do módulo ---------- */

/* Lê o valor da despesa: número > 0 e até LIMITE_VALOR_DESPESA. Resultado em valorDespesaTemp */
void lerValorDespesa(void) {
    int retorno;
    int valido = 0;

    while (valido == 0) {
        printf("Valor da despesa (R$): ");
        leuNumero = 0;
        retorno = scanf("%f", &realLido);
        if (retorno == EOF) {
            fimEntrada = 1;                      /* teclado encerrado */
            return;
        }
        if (retorno == 1) {
            conferirFimDaLinha();                /* rejeita "12abc" e "12,50" */
        } else {
            limparBuffer();                      /* digitou letra: descarta a linha */
        }

        if (leuNumero == 0) {
            printf("Valor inválido. Digite apenas números (use ponto, ex.: 150.00).\n");
        } else if (!(realLido > 0 && realLido <= LIMITE_VALOR_DESPESA)) {
            /* escrito assim para recusar também "nan" e "inf" */
            printf("O valor deve ser maior que zero e no máximo R$ %.2f.\n", LIMITE_VALOR_DESPESA);
        } else {
            valorDespesaTemp = realLido;
            valido = 1;
        }
    }
}

/* Mostra o menu de categorias e lê uma opção de 1 a 4. Resultado em categoriaDespesaTemp */
void lerCategoriaDespesa(void) {
    int i;
    int valido = 0;

    while (valido == 0) {
        printf("\nCategoria:\n");
        for (i = 0; i < 4; i++) {
            printf("%d - %s\n", i + 1, nomeCategoriaDespesa[i]);
        }
        printf("Escolha: ");
        lerInteiro();
        if (fimEntrada == 1) {
            return;
        }
        if (leuNumero == 0) {
            printf("Valor inválido. Digite apenas números inteiros.\n");
        } else if (inteiroLido < 1 || inteiroLido > 4) {
            printf("Categoria inválida. Escolha de 1 a 4.\n");
        } else {
            categoriaDespesaTemp = inteiroLido;
            valido = 1;
        }
    }
}

/* ---------- opções do submenu ---------- */

/* 1 - Lançar despesa */
void lancarDespesa(void) {
    printf("\n--- Lançar Despesa ---\n");

    /* 1) tem espaço nos vetores? */
    if (totalDespesas >= MAX_DESPESAS) {
        printf("Erro: limite de %d despesas atingido. Não é possível lançar.\n", MAX_DESPESAS);
        return;
    }

    /* 2) descrição obrigatória (pode ter espaços; vetor tem 50 posições = 49 + '\0') */
    strcpy(rotuloCampo, "Descrição da despesa");
    maxCaracteresTexto = 49;
    lerTextoObrigatorio();
    if (fimEntrada == 1) {
        return;
    }
    strcpy(descricaoDespesaTemp, textoLido);

    /* 3) valor > 0 */
    lerValorDespesa();
    if (fimEntrada == 1) {
        return;
    }

    /* 4) categoria de 1 a 4 */
    lerCategoriaDespesa();
    if (fimEntrada == 1) {
        return;
    }

    /* 5) tudo validado: agora sim grava nos vetores paralelos */
    strcpy(descricaoDespesa[totalDespesas], descricaoDespesaTemp);
    valorDespesa[totalDespesas] = valorDespesaTemp;
    categoriaDespesa[totalDespesas] = categoriaDespesaTemp;
    totalDespesas++;

    /* 6) acumuladores: a despesa sai do caixa */
    totalDespesasValor = totalDespesasValor + valorDespesaTemp;
    saldoCaixa = saldoCaixa - valorDespesaTemp;

    printf("Despesa lançada com sucesso! (%s - R$ %.2f)\n",
           nomeCategoriaDespesa[categoriaDespesaTemp - 1], valorDespesaTemp);

    /* 7) aviso de caixa negativo. Usa -0.005 (e não 0) para que uma sobra de
          arredondamento do float não mostre um "-0.00" como se fosse negativo */
    if (saldoCaixa < -0.005) {
        printf("ATENÇÃO: caixa negativo\n");
        printf("Saldo do caixa: R$ %.2f\n", saldoCaixa);
    }
}

/* 2 - Listar despesas */
void listarDespesas(void) {
    int i;
    int c;

    printf("\n--- Lista de Despesas ---\n");
    if (totalDespesas == 0) {
        printf("Nenhuma despesa lançada.\n");
        return;
    }

    for (c = 0; c < 4; c++) {
        totalPorCategoria[c] = 0;                /* zera antes de somar de novo */
    }

    printf("%-4s %-30s %-14s %12s\n", "No", "Descricao", "Categoria", "Valor");
    for (i = 0; i < totalDespesas; i++) {
        printf("%-4d %-30.30s %-14s %12.2f\n", i + 1, descricaoDespesa[i],
               nomeCategoriaDespesa[categoriaDespesa[i] - 1], valorDespesa[i]);
        /* a categoria 1 soma na posição 0, a 2 na posição 1... */
        totalPorCategoria[categoriaDespesa[i] - 1] =
            totalPorCategoria[categoriaDespesa[i] - 1] + valorDespesa[i];
    }

    printf("\n----- Total por categoria -----\n");
    for (c = 0; c < 4; c++) {
        printf("%-14s : R$ %.2f\n", nomeCategoriaDespesa[c], totalPorCategoria[c]);
    }
    printf("TOTAL GERAL    : R$ %.2f\n", totalDespesasValor);
}

/* ---------- submenu (substitui o stub) ---------- */
void menuDespesas(void) {
    int opcaoDespesa = 0;

    do {
        printf("\n========== DESPESAS ==========\n");
        printf("1 - Lançar despesa\n");
        printf("2 - Listar despesas\n");
        printf("0 - Voltar\n");
        printf("==============================\n");
        printf("Escolha uma opção: ");

        lerInteiro();
        if (fimEntrada == 1) {
            return;                              /* teclado encerrado: o main também vai encerrar */
        }
        if (leuNumero == 0) {
            opcaoDespesa = -1;                   /* letra ou lixo: cai no default */
        } else {
            opcaoDespesa = inteiroLido;
        }

        switch (opcaoDespesa) {
            case 1: lancarDespesa();  break;
            case 2: listarDespesas(); break;
            case 0: printf("Voltando ao menu principal...\n"); break;
            default: printf("Opção inválida\n");
        }

        if (fimEntrada == 1) {
            opcaoDespesa = 0;                    /* se o teclado acabou dentro de uma opção, sai do laço */
        }
    } while (opcaoDespesa != 0);
}
```

O `main` não muda: o `case 6` já chama `menuDespesas()`.

## 3. Explicação das partes principais

- **Matriz de categorias.** `nomeCategoriaDespesa[4][20]` é uma matriz de char: cada linha é um nome. A categoria digitada (1 a 4) é guardada em `categoriaDespesa[]` como número. O nome aparece na tela com `nomeCategoriaDespesa[categoria - 1]`, porque os vetores começam em 0. O mesmo `for` imprime o menu de categorias, então o menu e a tabela usam os mesmos nomes.
- **Variáveis `...Temp`.** Seguem o padrão dos módulos 2 e 3: lemos tudo, validamos e só depois gravamos. Se o teclado for encerrado no meio do lançamento, nada fica gravado pela metade, e `totalDespesas` só aumenta no final.
- **Descrição.** Reaproveitei `lerTextoObrigatorio()`, com `rotuloCampo` e `maxCaracteresTexto = 49`. Ela já usa `fgets` e rejeita texto vazio, só com espaços ou maior que o vetor.
- **Valor com leitura própria.** Não reaproveitei `lerRealMaiorQueZero()` porque ela aceita "nan" e "inf" (o `scanf("%f")` os lê como número, e `nan <= 0` é falso). Em `lerValorDespesa()` uso `!(realLido > 0 && realLido <= LIMITE_VALOR_DESPESA)`, que recusa zero, negativos, "nan" e "inf". É o mesmo truque que você já tem em `lerDescontoVenda`. O limite de R$ 1.000.000,00 evita valores absurdos. `conferirFimDaLinha()` (dentro da leitura) rejeita "12abc" e "12,50". Letras caem em `limparBuffer()` e a pergunta se repete, sem travar.
- **Categoria.** `lerCategoriaDespesa()` repete o menu até vir um inteiro de 1 a 4. Usa `lerInteiro()` e `leuNumero`, como as outras leituras.
- **Gravação.** O índice livre é `totalDespesas`, que é também a contagem atual. Depois de gravar nos 3 vetores, `totalDespesas++`. Em seguida `totalDespesasValor` soma o valor e `saldoCaixa` desconta o valor.
- **Aviso de caixa negativo.** Testo `saldoCaixa < -0.005` em vez de `< 0`. Com `float`, somas e subtrações podem deixar sobras minúsculas (como -0.0000001). Sem a folga, o programa avisaria "caixa negativo" e mostraria "R$ -0.00". Para você explicar: é um teste de "negativo de verdade".
- **Listagem.** `totalPorCategoria[4]` é zerado a cada listagem, para não somar duas vezes. No mesmo `for` da tabela, cada valor entra na posição `categoria - 1`. O total geral mostra `totalDespesasValor`, que sempre é igual à soma das 4 categorias.
- **Alinhamento do acento.** `"Energia/Água"` tem 12 letras, mas 13 bytes em UTF-8. O `%-14s` conta bytes, então essa linha pode ficar 1 coluna desalinhada em alguns terminais. É só estético. `%-30.30s` também conta bytes e pode cortar uma letra acentuada no limite dos 30.
- **Submenu.** É a mesma estrutura de `menuClientes`: `do-while`, `lerInteiro()`, `switch` e "Opção inválida" para letra ou número fora da faixa.

## 4. Testes que você deve fazer

Antes de começar, faça uma venda para ter saldo no caixa (o saldo inicial é 0, então a primeira despesa já dispara o aviso).

1. **Submenu.** Digite `abc`, `7`, `-1` e `1x`. Todos devem mostrar "Opção inválida". `0` volta ao menu principal.
2. **Listar vazio.** Com nenhuma despesa, deve aparecer "Nenhuma despesa lançada." e a tabela não deve ser mostrada.
3. **Descrição.** Teste Enter vazio, só espaços e um texto de 60 caracteres. Os três devem ser recusados e a pergunta repetida. "Conta de luz de março" (com espaços) deve ser aceito.
4. **Valor inválido.** Teste `0`, `-5`, `abc`, `12,50`, `12abc`, `nan`, `inf` e `2000000`. Todos devem ser recusados, sem travar. `150.50` e `0.01` devem ser aceitos.
5. **Categoria inválida.** Teste `0`, `5`, `-1` e `x`. Todos devem ser recusados com o menu repetido. De 1 a 4 deve ser aceito.
6. **Saldo do caixa.**
   - Com saldo R$ 500,00, lance R$ 200,00. Não deve haver aviso, e o saldo vira R$ 300,00.
   - Lance mais R$ 400,00. Deve aparecer "ATENÇÃO: caixa negativo" com "Saldo do caixa: R$ -100.00".
7. **Borda: despesa igual ao saldo.** Com caixa em R$ 100,00, lance exatamente R$ 100,00. O saldo fica 0 e não deve haver aviso.
8. **Borda: limite de despesas.** Mude temporariamente `MAX_DESPESAS` para 2, recompile e lance 3 despesas. A terceira deve mostrar "Erro: limite de 2 despesas atingido". Volte o valor para 100 depois.
9. **Totais.** Lance 2 despesas de Aluguel, 1 de Salários e nenhuma de Energia/Água ou Outras. Na listagem, Energia/Água e Outras devem mostrar R$ 0.00, e o TOTAL GERAL deve ser a soma de tudo.
10. **Listar duas vezes seguidas.** Os totais devem ser iguais nas duas vezes (prova que o zeramento funciona).
11. **Nome da categoria.** Confira se cada despesa mostra o nome certo, inclusive "Energia/Água" com acento.
12. **Fim do teclado.** Pressione Ctrl+D durante a leitura da descrição ou do valor. O programa deve encerrar sem laço infinito, sem gravar a despesa incompleta.


---

## Módulo 7 – Relatórios

### Resposta ao prompt v1

# Relatórios para um sistema de loja em C

Como não vi o restante do seu sistema, fiz um programa completo e autocontido, com as structs, dados de exemplo e os 4 relatórios. Se você já tem suas próprias structs, basta adaptar os nomes dos campos.

## Decisões de projeto

- **Estoque baixo**: produto com `quantidade <= estoque_minimo`.
- **Faturamento**: soma de `quantidade * preco_unitario` das saídas (vendas).
- **Custo**: soma de `quantidade * custo_unitario` das saídas. O custo é gravado na movimentação, então mudar o preço de custo depois não altera o histórico.
- **Lucro**: faturamento menos custo.
- **Margem**: `lucro / faturamento * 100`, com proteção contra divisão por zero.
- Entradas (compras) aparecem no histórico, mas não entram no faturamento.

## Código (`relatorios.c`)

```c
#include <stdio.h>
#include <string.h>

#define MAX_PRODUTOS      100
#define MAX_MOVIMENTACOES 1000

typedef enum { ENTRADA, SAIDA } TipoMov;

typedef struct {
    int    id;
    char   nome[50];
    int    quantidade;
    int    estoque_minimo;
    double preco_custo;
    double preco_venda;
} Produto;

typedef struct {
    int     id;
    int     produto_id;
    TipoMov tipo;
    int     quantidade;
    double  preco_unitario;  /* venda (SAIDA) ou compra (ENTRADA) */
    double  custo_unitario;  /* custo do produto no momento da movimentação */
    char    data[11];        /* AAAA-MM-DD */
} Movimentacao;

static Produto      produtos[MAX_PRODUTOS];
static Movimentacao movs[MAX_MOVIMENTACOES];
static int n_produtos = 0;
static int n_movs     = 0;

/* ---------- Funções auxiliares ---------- */

static void linha(char c, int n) {
    for (int i = 0; i < n; i++) putchar(c);
    putchar('\n');
}

static const Produto *buscar_produto(int id) {
    for (int i = 0; i < n_produtos; i++)
        if (produtos[i].id == id) return &produtos[i];
    return NULL;
}

static int cadastrar_produto(int id, const char *nome, int qtd, int minimo,
                             double custo, double venda) {
    if (n_produtos >= MAX_PRODUTOS) return 0;
    Produto *p = &produtos[n_produtos++];
    p->id = id;
    strncpy(p->nome, nome, sizeof p->nome - 1);
    p->nome[sizeof p->nome - 1] = '\0';
    p->quantidade = qtd;
    p->estoque_minimo = minimo;
    p->preco_custo = custo;
    p->preco_venda = venda;
    return 1;
}

/* Registra movimentação e atualiza o estoque. Retorna 0 em caso de erro. */
static int registrar_mov(int produto_id, TipoMov tipo, int qtd,
                         double preco, const char *data) {
    if (n_movs >= MAX_MOVIMENTACOES || qtd <= 0) return 0;

    Produto *p = NULL;
    for (int i = 0; i < n_produtos; i++)
        if (produtos[i].id == produto_id) { p = &produtos[i]; break; }
    if (!p) return 0;
    if (tipo == SAIDA && p->quantidade < qtd) return 0;  /* estoque insuficiente */

    p->quantidade += (tipo == ENTRADA) ? qtd : -qtd;

    Movimentacao *m = &movs[n_movs];
    m->id = n_movs + 1;
    m->produto_id = produto_id;
    m->tipo = tipo;
    m->quantidade = qtd;
    m->preco_unitario = preco;
    m->custo_unitario = p->preco_custo;
    strncpy(m->data, data, sizeof m->data - 1);
    m->data[sizeof m->data - 1] = '\0';
    n_movs++;
    return 1;
}

/* ---------- Relatório 1: estoque completo ---------- */

static void relatorio_estoque(void) {
    double valor_custo_total = 0, valor_venda_total = 0;
    int itens_total = 0;

    printf("\n=== RELATORIO DE ESTOQUE ===\n");
    linha('-', 78);
    printf("%-4s %-22s %6s %6s %10s %10s %12s\n",
           "ID", "Produto", "Qtd", "Min", "Custo", "Venda", "Valor Est.");
    linha('-', 78);

    for (int i = 0; i < n_produtos; i++) {
        const Produto *p = &produtos[i];
        double valor = p->quantidade * p->preco_custo;
        printf("%-4d %-22.22s %6d %6d %10.2f %10.2f %12.2f\n",
               p->id, p->nome, p->quantidade, p->estoque_minimo,
               p->preco_custo, p->preco_venda, valor);
        valor_custo_total += valor;
        valor_venda_total += p->quantidade * p->preco_venda;
        itens_total += p->quantidade;
    }

    linha('-', 78);
    printf("Produtos cadastrados : %d\n", n_produtos);
    printf("Unidades em estoque  : %d\n", itens_total);
    printf("Valor total (custo)  : R$ %.2f\n", valor_custo_total);
    printf("Valor total (venda)  : R$ %.2f\n", valor_venda_total);
}

/* ---------- Relatório 2: estoque baixo ---------- */

static void relatorio_estoque_baixo(void) {
    int encontrados = 0;

    printf("\n=== PRODUTOS COM ESTOQUE BAIXO ===\n");
    linha('-', 60);
    printf("%-4s %-22s %6s %6s %8s  %s\n",
           "ID", "Produto", "Qtd", "Min", "Repor", "Situacao");
    linha('-', 60);

    for (int i = 0; i < n_produtos; i++) {
        const Produto *p = &produtos[i];
        if (p->quantidade <= p->estoque_minimo) {
            printf("%-4d %-22.22s %6d %6d %8d  %s\n",
                   p->id, p->nome, p->quantidade, p->estoque_minimo,
                   p->estoque_minimo - p->quantidade,
                   p->quantidade == 0 ? "SEM ESTOQUE" : "BAIXO");
            encontrados++;
        }
    }

    if (encontrados == 0)
        printf("Nenhum produto com estoque baixo.\n");
    else {
        linha('-', 60);
        printf("Total de produtos em alerta: %d\n", encontrados);
    }
}

/* ---------- Relatório 3: histórico de movimentações ---------- */

static void relatorio_movimentacoes(void) {
    printf("\n=== HISTORICO DE MOVIMENTACOES ===\n");
    linha('-', 78);
    printf("%-5s %-10s %-8s %-22s %6s %10s %10s\n",
           "ID", "Data", "Tipo", "Produto", "Qtd", "Unit.", "Total");
    linha('-', 78);

    if (n_movs == 0) {
        printf("Nenhuma movimentacao registrada.\n");
        return;
    }

    for (int i = 0; i < n_movs; i++) {
        const Movimentacao *m = &movs[i];
        const Produto *p = buscar_produto(m->produto_id);
        printf("%-5d %-10s %-8s %-22.22s %6d %10.2f %10.2f\n",
               m->id, m->data,
               m->tipo == ENTRADA ? "ENTRADA" : "SAIDA",
               p ? p->nome : "(removido)",
               m->quantidade, m->preco_unitario,
               m->quantidade * m->preco_unitario);
    }
    linha('-', 78);
    printf("Total de movimentacoes: %d\n", n_movs);
}

/* ---------- Relatório 4: resumo financeiro ---------- */

static void relatorio_financeiro(void) {
    double faturamento = 0, custo_vendas = 0, compras = 0;
    int vendas = 0, unidades_vendidas = 0;

    for (int i = 0; i < n_movs; i++) {
        const Movimentacao *m = &movs[i];
        if (m->tipo == SAIDA) {
            faturamento  += m->quantidade * m->preco_unitario;
            custo_vendas += m->quantidade * m->custo_unitario;
            unidades_vendidas += m->quantidade;
            vendas++;
        } else {
            compras += m->quantidade * m->preco_unitario;
        }
    }

    double lucro  = faturamento - custo_vendas;
    double margem = (faturamento > 0) ? (lucro / faturamento) * 100.0 : 0.0;
    double ticket = (vendas > 0) ? faturamento / vendas : 0.0;

    printf("\n=== RESUMO FINANCEIRO ===\n");
    linha('-', 44);
    printf("Vendas realizadas      : %d\n", vendas);
    printf("Unidades vendidas      : %d\n", unidades_vendidas);
    printf("Faturamento            : R$ %10.2f\n", faturamento);
    printf("Custo das mercadorias  : R$ %10.2f\n", custo_vendas);
    printf("Lucro bruto            : R$ %10.2f\n", lucro);
    printf("Margem de lucro        : %10.2f %%\n", margem);
    printf("Ticket medio por venda : R$ %10.2f\n", ticket);
    linha('-', 44);
    printf("Total gasto em compras : R$ %10.2f\n", compras);
}

/* ---------- Programa principal (dados de exemplo) ---------- */

int main(void) {
    cadastrar_produto(1, "Camiseta Basica",   0, 10, 20.00,  49.90);
    cadastrar_produto(2, "Calca Jeans",       0,  5, 60.00, 129.90);
    cadastrar_produto(3, "Tenis Esportivo",   0,  4, 110.00, 249.90);
    cadastrar_produto(4, "Meia Algodao",      0, 20,  5.00,  14.90);

    /* Compras (entradas) */
    registrar_mov(1, ENTRADA, 50, 20.00,  "2026-11-01");
    registrar_mov(2, ENTRADA, 20, 60.00,  "2026-11-01");
    registrar_mov(3, ENTRADA, 10, 110.00, "2026-11-02");
    registrar_mov(4, ENTRADA, 40,  5.00,  "2026-11-02");

    /* Vendas (saidas) */
    registrar_mov(1, SAIDA, 42, 49.90,  "2026-11-10");
    registrar_mov(2, SAIDA, 16, 129.90, "2026-11-12");
    registrar_mov(3, SAIDA,  7, 249.90, "2026-11-15");
    registrar_mov(4, SAIDA, 25, 14.90,  "2026-11-20");

    relatorio_estoque();
    relatorio_estoque_baixo();
    relatorio_movimentacoes();
    relatorio_financeiro();

    return 0;
}
```

## Como compilar e executar

```bash
gcc -Wall -Wextra -o relatorios relatorios.c
./relatorios
```

## Observações

1. **Persistência**: os dados ficam em memória. Para um sistema real, salve e carregue de arquivo (`fwrite`/`fread` ou CSV). Posso montar essa parte se quiser.
2. **Filtro por período**: o histórico e o resumo financeiro usam todas as movimentações. Como a data está em `AAAA-MM-DD`, dá para filtrar com `strcmp(m->data, inicio) >= 0 && strcmp(m->data, fim) <= 0`.
3. **Margem sobre vendas**: a margem é `lucro / faturamento`. Se você prefere markup (`lucro / custo`), é só trocar o divisor.
4. **Menu interativo**: se quiser cadastro e movimentação via `scanf` e um menu, é uma extensão simples sobre esse código.

Se você me mostrar suas structs ou o formato dos seus dados, adapto os relatórios a eles.

### Resposta ao prompt v2

**Módulo 7 – Relatórios**

**1. Resumo**
- Substitui o stub `menuRelatorios()` por um submenu em laço `do-while`, com as opções 1, 2, 3, 4 e 0.
- Estoque valorizado: lista os produtos ativos com estoque × custo médio e mostra o valor total.
- Estoque baixo: lista os produtos ativos com estoque menor ou igual ao mínimo.
- Histórico: lista as movimentações, com o tipo por extenso e o nome do produto.
- Resumo financeiro: faturamento, CMV, lucros, despesas, compras e caixa, com proteção contra divisão por zero na margem.

**2. Código do módulo**

Este módulo não precisa de variáveis globais novas. Os cálculos usam variáveis locais e os vetores e acumuladores que já existem. Cole as funções abaixo no lugar do stub `menuRelatorios()`, antes de `carregarDemonstracao()`.

```c
/* ================================================================
   MÓDULO 7 – RELATÓRIOS
   (só lê os vetores e acumuladores existentes; não altera nenhum dado)
   ================================================================ */

/* 1 - Estoque valorizado: estoque x custo médio de cada produto ativo */
void relatorioEstoqueValorizado(void) {
    int i;
    int achouAtivo = 0;              /* 1 = já apareceu pelo menos um produto ativo */
    float valorProduto = 0;          /* estoque x custo médio do produto atual */
    float valorTotalEstoque = 0;     /* soma de todos os produtos */

    printf("\n--- Estoque Valorizado ---\n");

    for (i = 0; i < totalProdutos; i++) {
        if (ativo[i] == 1) {
            if (achouAtivo == 0) {                       /* imprime o cabeçalho só uma vez */
                printf("%-6s %-22s %-14s %8s %12s %14s\n",
                       "Cod", "Nome", "Marca", "Estoque", "Custo Med", "Valor Estoque");
                achouAtivo = 1;
            }
            valorProduto = estoque[i] * custoMedio[i];
            valorTotalEstoque = valorTotalEstoque + valorProduto;
            printf("%-6d %-22.22s %-14.14s %8d %12.2f %14.2f\n",
                   codigo[i], nome[i], marca[i], estoque[i], custoMedio[i], valorProduto);
        }
    }

    if (achouAtivo == 0) {
        printf("Nenhum produto ativo cadastrado.\n");
    } else {
        printf("\nVALOR TOTAL DO ESTOQUE: R$ %.2f\n", valorTotalEstoque);
    }
}

/* 2 - Estoque baixo: produtos ativos com estoque <= estoque mínimo */
void relatorioEstoqueBaixo(void) {
    int i;
    int achouBaixo = 0;              /* 1 = achou pelo menos um produto com estoque baixo */

    printf("\n--- Estoque Baixo ---\n");

    for (i = 0; i < totalProdutos; i++) {
        if (ativo[i] == 1 && estoque[i] <= estoqueMinimo[i]) {
            if (achouBaixo == 0) {
                printf("%-6s %-22s %-14s %8s %8s\n",
                       "Cod", "Nome", "Marca", "Estoque", "Minimo");
                achouBaixo = 1;
            }
            printf("%-6d %-22.22s %-14.14s %8d %8d\n",
                   codigo[i], nome[i], marca[i], estoque[i], estoqueMinimo[i]);
        }
    }

    if (achouBaixo == 0) {
        printf("Nenhum produto com estoque baixo\n");
    }
}

/* 3 - Histórico de movimentações (compras, vendas e brindes) */
void relatorioHistorico(void) {
    int i;
    char tipoTexto[10];              /* "COMPRA", "VENDA" ou "BRINDE" */

    printf("\n--- Histórico de Movimentações ---\n");

    if (totalMov == 0) {
        printf("Nenhuma movimentação registrada.\n");
        return;
    }

    printf("%-6s %-8s %-22s %8s %12s\n", "Nota", "Tipo", "Produto", "Qtd", "Valor");
    for (i = 0; i < totalMov; i++) {
        switch (tipoMov[i]) {
            case 1:  strcpy(tipoTexto, "COMPRA"); break;
            case 2:  strcpy(tipoTexto, "VENDA");  break;
            default: strcpy(tipoTexto, "BRINDE"); break;     /* só sobra o tipo 3 */
        }
        printf("%-6d %-8s %-22.22s %8d %12.2f\n",
               notaMov[i], tipoTexto, nome[indiceProdutoMov[i]],
               quantidadeMov[i], valorMov[i]);
    }
}

/* 4 - Resumo financeiro */
void relatorioResumoFinanceiro(void) {
    float lucroBruto;
    float lucroLiquido;
    float margem;

    lucroBruto = faturamento - cmv;
    lucroLiquido = lucroBruto - totalDespesasValor;

    printf("\n--- Resumo Financeiro ---\n");
    printf("Faturamento ........: R$ %.2f\n", faturamento);
    printf("CMV ................: R$ %.2f\n", cmv);
    printf("Lucro bruto ........: R$ %.2f\n", lucroBruto);
    printf("Total de despesas ..: R$ %.2f\n", totalDespesasValor);
    printf("Lucro líquido ......: R$ %.2f\n", lucroLiquido);
    printf("Total de compras ...: R$ %.2f\n", totalCompras);
    printf("Saldo do caixa .....: R$ %.2f\n", saldoCaixa);

    /* divisão por zero: só calcula a margem se houve faturamento */
    if (faturamento > 0) {
        margem = lucroLiquido / faturamento * 100;
        printf("Margem .............: %.2f%%\n", margem);
    } else {
        printf("Margem: não calculada (sem faturamento)\n");
    }

    /* -0.005 (e não 0): evita "PREJUÍZO" quando a sobra de arredondamento do float
       mostraria -0.00 */
    if (lucroLiquido < -0.005) {
        printf("Situação: PREJUÍZO\n");
    } else {
        printf("Situação: LUCRO\n");
    }
}

/* ---------- submenu (substitui o stub) ---------- */
void menuRelatorios(void) {
    int opcaoRelatorio = 0;

    do {
        printf("\n========== RELATÓRIOS ==========\n");
        printf("1 - Estoque valorizado\n");
        printf("2 - Estoque baixo\n");
        printf("3 - Histórico de movimentações\n");
        printf("4 - Resumo financeiro\n");
        printf("0 - Voltar\n");
        printf("================================\n");
        printf("Escolha uma opção: ");

        lerInteiro();
        if (fimEntrada == 1) {
            return;                              /* teclado encerrado: o main também vai encerrar */
        }
        if (leuNumero == 0) {
            opcaoRelatorio = -1;                 /* letra ou lixo: cai no default */
        } else {
            opcaoRelatorio = inteiroLido;
        }

        switch (opcaoRelatorio) {
            case 1: relatorioEstoqueValorizado(); break;
            case 2: relatorioEstoqueBaixo();      break;
            case 3: relatorioHistorico();         break;
            case 4: relatorioResumoFinanceiro();  break;
            case 0: printf("Voltando ao menu principal...\n"); break;
            default: printf("Opção inválida\n");
        }
    } while (opcaoRelatorio != 0);
}
```

**3. Explicação das partes principais**

- **Submenu em laço.** É o mesmo padrão dos módulos 2, 3 e 6, e corresponde ao REPITA ... ATÉ 0 do fluxograma.
  - `lerInteiro()` já rejeita letras e lixo como `2abc` ou `2.5`. Nesses casos `leuNumero` fica 0 e usamos `-1`, que cai no `default` do `switch` e mostra "Opção inválida". Um número fora da faixa, como 9, também cai no `default`.
  - O `if (fimEntrada == 1) return;` evita laço infinito se o teclado for encerrado (Ctrl+D).
- **Só leitura.** As quatro funções apenas leem os vetores e acumuladores e nunca os alteram. Os acumuladores `faturamento`, `cmv`, `totalCompras`, `totalDespesasValor` e `saldoCaixa` já foram atualizados pelos módulos 4, 5 e 6.
- **Estoque valorizado.**
  - Percorremos de 0 até `totalProdutos - 1` e filtramos com `ativo[i] == 1`.
  - Para cada produto: `valorProduto = estoque[i] * custoMedio[i]`, somado em `valorTotalEstoque`, que é impresso no final.
  - A variável `achouAtivo` imprime o cabeçalho só uma vez e permite avisar quando não há produto ativo. Esse aviso é um complemento meu, porque o enunciado não pedia esse caso.
  - `%-22.22s` corta nomes longos e mantém as colunas alinhadas, como no `listarProdutos`.
- **Estoque baixo.** A condição `ativo[i] == 1 && estoque[i] <= estoqueMinimo[i]` usa `<=`, então um produto com estoque igual ao mínimo também aparece. Se a variável `achouBaixo` continuar em 0 no fim do laço, mostramos "Nenhum produto com estoque baixo".
- **Histórico.**
  - Como não existem vetores de texto para o tipo, guardamos "COMPRA", "VENDA" ou "BRINDE" na variável local `tipoTexto` com `strcpy`, escolhida por um `switch` sobre `tipoMov[i]`.
  - O nome do produto vem de `nome[indiceProdutoMov[i]]`. Esse índice foi guardado como posição nos vetores de produtos, e produto nunca é apagado, só inativado, então o índice continua válido.
  - As notas de entrada e de saída têm contadores separados (`proximaNotaEntrada` e `proximaNotaSaida`). Por isso pode aparecer "nota 1" como COMPRA e também "nota 1" como VENDA, e a coluna Tipo é o que diferencia as duas.
  - Numa venda ou brinde com vários itens, a mesma nota aparece em várias linhas, uma por item.
  - No BRINDE, o valor mostrado é o custo, como foi gravado no módulo 5.
- **Resumo financeiro.** O cálculo segue a ordem do enunciado: lucro bruto = faturamento − CMV e lucro líquido = lucro bruto − despesas.
  - A margem só é calculada dentro de `if (faturamento > 0)`, o que evita a divisão por zero. No `else` mostramos "Margem: não calculada (sem faturamento)".
  - Para o prejuízo usei `lucroLiquido < -0.005` em vez de `< 0`. Eu me afastei do enunciado só neste ponto, e o motivo é o mesmo do módulo 6: `float` pode deixar uma sobra minúscula, como `-0.0000001`, que apareceria como "-0.00" e "PREJUÍZO" ao mesmo tempo. Se preferir seguir o enunciado ao pé da letra, troque por `< 0`.
  - Em `%.2f%%`, o `%%` imprime o símbolo de porcentagem.

**4. Testes que você deve fazer**

Use os 3 produtos de demonstração: Whey (20 un., custo 80), Creatina (15 un., custo 45) e Pré-treino (10 un., custo 60).

1. **Menu, entradas inválidas.** Digite `9`, `-1`, `abc`, `2.5` e a opção vazia (só ENTER). Esperado: "Opção inválida" em todas, e o menu volta. Depois `0` volta ao menu principal.
2. **Estoque valorizado, logo ao iniciar.** Esperado: Whey 1600.00, Creatina 675.00, Pré-treino 600.00 e total de R$ 2875.00.
3. **Estoque baixo, sem produto baixo.** Logo ao iniciar, nenhum produto tem estoque baixo. Esperado: "Nenhum produto com estoque baixo".
4. **Estoque baixo, caso de borda (igual ao mínimo).** Venda 15 unidades do Whey, ficando com 5, igual ao mínimo 5. Esperado: o Whey aparece na lista.
5. **Produto inativo.** Inative a Creatina. Esperado: ela some dos relatórios 1 e 2, mas continua no histórico se já tinha movimentação.
6. **Histórico vazio.** Antes de qualquer compra, venda ou brinde. Esperado: "Nenhuma movimentação registrada."
7. **Histórico com os três tipos.** Faça uma compra, uma venda com 2 itens e um brinde. Esperado: tipos COMPRA, VENDA e BRINDE por extenso, nome do produto correto, e a nota da venda repetida nas duas linhas dos itens.
8. **Resumo sem faturamento, caso de borda (divisão por zero).** Ao iniciar, tudo é zero. Esperado: "Margem: não calculada (sem faturamento)" e "Situação: LUCRO".
9. **Resumo só com despesa.** Lance uma despesa de R$ 100,00 sem vender nada. Esperado: lucro líquido −100.00, saldo do caixa −100.00, margem não calculada e "Situação: PREJUÍZO".
10. **Resumo com venda e despesa.**
    - Parta de um sistema recém-iniciado, sem outras movimentações, e venda 2 Whey a R$ 129,90 (Pix, sem desconto).
    - Lance uma despesa de R$ 50,00.
    - Esperado:
      - faturamento 259.80
      - CMV 160.00
      - lucro bruto 99.80
      - despesas 50.00
      - lucro líquido 49.80
      - margem 19.17%
      - saldo do caixa 209.80
      - "Situação: LUCRO"
11. **Compra no resumo.** Registre uma compra e confira se "Total de compras" subiu e se o saldo do caixa diminuiu na mesma quantia.
12. **Venda com prejuízo.** Venda um produto abaixo do custo e confirme que o lucro líquido fica negativo, com "Situação: PREJUÍZO" e margem negativa.
