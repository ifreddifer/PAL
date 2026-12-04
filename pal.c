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

/* ================================================================
   MÓDULO 2 – PRODUTOS
   ================================================================ */

/* ---------- nova constante ---------- */
#define TAM_LINHA 100            /* tamanho do vetor que recebe uma linha digitada */
#define MAX_DIGITOS 6           /* inteiros com no máximo 6 dígitos (Etapa 4, QA 1) */
#define LIMITE_VALOR 1000000.0   /* maior valor em R$ aceito nas leituras (Etapa 4, bug 1) */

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
    /* CORREÇÃO (Etapa 4, QA 1): antes era scanf("%d"). Um número gigante como
       4294967297 estourava o int em silêncio e virava 1. Agora a linha é lida
       como texto e convertida dígito por dígito, com no máximo MAX_DIGITOS. */
    char linha[TAM_LINHA];
    int posicao;
    int i;
    int negativo = 0;
    int digitos = 0;
    int valor = 0;

    leuNumero = 0;
    if (fgets(linha, TAM_LINHA, stdin) == NULL) {
        fimEntrada = 1;                  /* teclado encerrado */
        return;
    }
    posicao = strcspn(linha, "\n");
    if (linha[posicao] == '\0') {
        limparBuffer();                  /* linha maior que o vetor: descarta o resto */
    }
    linha[posicao] = '\0';

    i = 0;
    while (linha[i] == ' ') {            /* ignora espaços antes do número */
        i++;
    }
    if (linha[i] == '-') {               /* aceita o sinal para as mensagens de "negativo" */
        negativo = 1;
        i++;
    }
    while (isdigit((unsigned char)linha[i]) && digitos <= MAX_DIGITOS) {
        valor = valor * 10 + (linha[i] - '0');
        digitos++;
        i++;
    }
    while (linha[i] == ' ') {            /* ignora espaços depois do número */
        i++;
    }

    /* só vale se leu de 1 a MAX_DIGITOS dígitos e a linha acabou ali */
    if (digitos >= 1 && digitos <= MAX_DIGITOS && linha[i] == '\0') {
        if (negativo == 1) {
            valor = -valor;
        }
        inteiroLido = valor;
        leuNumero = 1;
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
        } else if (!(realLido > 0 && realLido <= LIMITE_VALOR)) {
            /* CORREÇÃO (Etapa 4, bug 1): antes era "realLido <= 0".
               Toda comparação com nan dá falso, então nan passava.
               Agora só aceita se "maior que zero E até o limite" for VERDADEIRO,
               o que recusa nan, inf e valores absurdos. */
            printf("O valor deve ser maior que zero e no máximo R$ %.2f.\n", LIMITE_VALOR);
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
    int j;
    int inicio;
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

        /* CORREÇÃO (Etapa 4, bug 3): tira os espaços do FIM, andando de trás
           para frente e colocando '\0' onde havia espaço */
        i = posicao - 1;
        while (i >= 0 && textoLido[i] == ' ') {
            textoLido[i] = '\0';
            i--;
        }

        /* ...e tira os espaços do COMEÇO, deslocando os caracteres para a
           esquerda com dois índices (o '\0' final também é copiado) */
        inicio = 0;
        while (textoLido[inicio] == ' ') {
            inicio++;
        }
        if (inicio > 0) {
            j = 0;
            do {
                textoLido[j] = textoLido[j + inicio];
                j++;
            } while (textoLido[j - 1] != '\0');
        }

        tamanho = strlen(textoLido);             /* tamanho já sem os espaços das pontas */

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
        conferirFimDaLinha();            /* CORREÇÃO (Etapa 4, QA 2): "Sei lá" não vale como S */
        if (leuNumero == 1 &&
            (confirmacao == 'S' || confirmacao == 's' ||
             confirmacao == 'N' || confirmacao == 'n')) {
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

    /* CORREÇÃO (Etapa 4, bug 2): a compra não é bloqueada (ela aconteceu na
       vida real), mas o usuário é avisado antes de confirmar */
    if (saldoCaixa - totalCompra < -0.005) {
        printf("ATENÇÃO: com esta compra o caixa ficará negativo (R$ %.2f).\n",
               saldoCaixa - totalCompra);
    }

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
float totalTaxasCartao = 0;             /* CORREÇÃO (Etapa 4, QA 3): soma das taxas do crédito */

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
        /* CORREÇÃO (Etapa 4, QA 3): a taxa do cartão (total - líquido) é um custo
           da loja; antes ela saía do caixa mas não aparecia no lucro */
        totalTaxasCartao = totalTaxasCartao + (totalVenda - valorLiquido);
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
    lucroLiquido = lucroBruto - totalDespesasValor - totalTaxasCartao;   /* CORREÇÃO (Etapa 4, QA 3) */

    printf("\n--- Resumo Financeiro ---\n");
    printf("Faturamento ........: R$ %.2f\n", faturamento);
    printf("CMV ................: R$ %.2f\n", cmv);
    printf("Lucro bruto ........: R$ %.2f\n", lucroBruto);
    printf("Total de despesas ..: R$ %.2f\n", totalDespesasValor);
    printf("Taxas de cartão ....: R$ %.2f\n", totalTaxasCartao);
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

/* ================================================================
   CORREÇÃO (Etapa 4, bug 2): SALDO INICIAL DO CAIXA
   Antes, saldoCaixa sempre começava em 0, um valor que o programa nunca
   recebeu da loja. A primeira compra já deixava o caixa negativo.
   ================================================================ */

/* Pede o saldo inicial do caixa ao abrir o programa (>= 0 e até o limite) */
void lerSaldoInicial(void) {
    int retorno;
    int valido = 0;

    while (valido == 0) {
        printf("Saldo inicial do caixa hoje (R$): ");
        leuNumero = 0;
        retorno = scanf("%f", &realLido);
        if (retorno == EOF) {
            fimEntrada = 1;                      /* teclado encerrado */
            return;
        }
        if (retorno == 1) {
            conferirFimDaLinha();
        } else {
            limparBuffer();
        }

        if (leuNumero == 0) {
            printf("Valor inválido. Digite apenas números (use ponto, ex.: 500.00).\n");
        } else if (!(realLido >= 0 && realLido <= LIMITE_VALOR)) {
            /* mesma lógica do bug 1: só aceita se a condição boa for verdadeira */
            printf("O saldo deve ser de 0 até R$ %.2f.\n", LIMITE_VALOR);
        } else {
            saldoCaixa = realLido;
            valido = 1;
        }
    }
}

/* ======= STUBS: serão preenchidos nos próximos módulos ======= */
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
    char resposta = ' ';
    int valido = 0;

    printf("\nATENÇÃO: o sistema não grava arquivos. Todos os dados serão perdidos!\n");
    /* CORREÇÃO (Etapa 4, QA 2): antes só o primeiro caractere era lido e o resto
       da linha era jogado fora, então "Sei lá" ou "Seguir usando" encerravam o
       programa. Agora a resposta precisa ser exatamente S, s, N ou n. */
    while (valido == 0) {
        printf("Deseja realmente sair? (S/N): ");
        if (scanf(" %c", &resposta) != 1) {
            /* entrada encerrada (EOF): evita laço infinito */
            saidaConfirmada = 1;
            return;
        }
        conferirFimDaLinha();
        if (leuNumero == 1 &&
            (resposta == 'S' || resposta == 's' || resposta == 'N' || resposta == 'n')) {
            valido = 1;
        } else {
            printf("Digite apenas S ou N.\n");
        }
    }

    if (resposta == 'S' || resposta == 's') {
        saidaConfirmada = 1;
        printf("Encerrando o sistema. Até logo!\n");
    } else {
        printf("Saída cancelada. Voltando ao menu.\n");
    }
}

int main(void) {
    int opcao = 0;

    /* Os acumuladores já foram zerados na declaração (variáveis globais).
       Aqui só carregamos os dados de exemplo. */
    carregarDemonstracao();
    printf("%d produtos de demonstração carregados.\n", totalProdutos);

    lerSaldoInicial();               /* CORREÇÃO (Etapa 4, bug 2) */
    if (fimEntrada == 1) {
        printf("\nEntrada encerrada. Saindo...\n");
        return 0;
    }

    do {
        mostrarMenu();
        /* CORREÇÃO (Etapa 4, QA 1): o menu principal também usa lerInteiro(),
           que recusa números gigantes em vez de estourar o int */
        lerInteiro();
        if (fimEntrada == 1) {
            /* entrada encerrada: sai sem travar */
            printf("\nEntrada encerrada. Saindo...\n");
            return 0;
        }
        if (leuNumero == 1) {
            opcao = inteiroLido;
        } else {
            opcao = 0;    /* letra, símbolo ou número grande demais: cai no default */
        }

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
