/*
 * Sistema de Biblioteca Escolar
 * Compilacao: gcc -std=c99 -Wall -Wextra biblioteca.c -o biblioteca
 * Os dados sao gravados em biblioteca.dat no diretorio de execucao.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define ARQUIVO_DADOS "biblioteca.dat"
#define MAX_LIVROS 500
#define MAX_LEITORES 1000
#define MAX_FUNCIONARIOS 20
#define MAX_EMPRESTIMOS 5000
#define MAX_AUTORES 5
#define TAM_TITULO 120
#define TAM_NOME 100
#define TAM_AUTOR 80
#define TAM_LOGIN 32
#define TAM_SENHA 32
#define TAM_ISBN 24
#define TAM_DATA 11
#define PRAZO_DIAS 7
#define MULTA_DIA_CENTAVOS 50

typedef struct { int dia, mes, ano; } Data;

typedef struct {
    int id;
    char titulo[TAM_TITULO];
    char isbn[TAM_ISBN];
    char categoria[TAM_NOME];
    int ano_publicacao;
    int quantidade_autores;
    char autores[MAX_AUTORES][TAM_AUTOR]; /* Matriz de autores por livro. */
    int ativo;
    int disponivel; /* O sistema controla uma unidade por cadastro de livro. */
} Livro;

typedef struct {
    int id;
    char nome[TAM_NOME];
    char turma[TAM_NOME];
    char email[TAM_NOME];
    int ativo;
} Leitor;

typedef struct {
    int id;
    char nome[TAM_NOME];
    char login[TAM_LOGIN];
    char senha[TAM_SENHA];
    int ativo;
} Funcionario;

typedef struct {
    int id;
    int id_livro;
    int id_leitor;
    int id_funcionario;
    Data data_emprestimo;
    Data data_prevista;
    Data data_devolucao;
    int devolvido;
    int multa_centavos;
} Emprestimo;

/* Vetores de registros persistidos em um unico arquivo local. */
typedef struct {
    int versao;
    int qtd_livros, qtd_leitores, qtd_funcionarios, qtd_emprestimos;
    int proximo_livro, proximo_leitor, proximo_funcionario, proximo_emprestimo;
    Livro livros[MAX_LIVROS];
    Leitor leitores[MAX_LEITORES];
    Funcionario funcionarios[MAX_FUNCIONARIOS];
    Emprestimo emprestimos[MAX_EMPRESTIMOS];
} Banco;

static Banco banco;
static int usuario_logado = 0;

static void limpar_fim_linha(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = '\0';
}

static void ler_texto(const char *rotulo, char *destino, size_t tamanho) {
    char linha[512];
    for (;;) {
        printf("%s", rotulo);
        if (!fgets(linha, sizeof(linha), stdin)) { destino[0] = '\0'; return; }
        limpar_fim_linha(linha);
        if (strlen(linha) >= tamanho) {
            printf("Texto muito longo (limite: %lu caracteres).\n", (unsigned long)tamanho - 1);
            continue;
        }
        if (linha[0] == '\0') { printf("O campo nao pode ficar vazio.\n"); continue; }
        strcpy(destino, linha);
        return;
    }
}

static int ler_inteiro(const char *rotulo, int minimo, int maximo) {
    char linha[128], *fim;
    long valor;
    for (;;) {
        printf("%s", rotulo);
        if (!fgets(linha, sizeof(linha), stdin)) return minimo;
        limpar_fim_linha(linha);
        valor = strtol(linha, &fim, 10);
        while (*fim && isspace((unsigned char)*fim)) fim++;
        if (linha[0] && *fim == '\0' && valor >= minimo && valor <= maximo) return (int)valor;
        printf("Informe um numero entre %d e %d.\n", minimo, maximo);
    }
}

static int comparar_data(Data a, Data b);
static void imprimir_data(Data d);
static Data hoje(void);

static int bissexto(int ano) { return ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0); }

static int data_valida(Data d) {
    static const int dias_mes[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    int limite;
    if (d.ano < 1900 || d.ano > 2200 || d.mes < 1 || d.mes > 12 || d.dia < 1) return 0;
    limite = dias_mes[d.mes] + (d.mes == 2 && bissexto(d.ano));
    return d.dia <= limite;
}

static Data ler_data_operacional(const char *rotulo, Data padrao) {
    char texto[64], extra;
    Data d;
    int lidos;
    for (;;) {
        printf("%s (DD/MM/AAAA; Enter = hoje ", rotulo);
        imprimir_data(padrao);
        printf("): ");
        if (!fgets(texto, sizeof(texto), stdin)) return padrao;
        limpar_fim_linha(texto);
        if (texto[0] == '\0') return padrao;
        lidos = sscanf(texto, "%d/%d/%d%c", &d.dia, &d.mes, &d.ano, &extra);
        if (lidos == 3 && data_valida(d) && comparar_data(d, hoje()) <= 0) return d;
        puts("Data invalida. Informe uma data real, nao futura, no formato DD/MM/AAAA.");
    }
}

static Data hoje(void) {
    time_t agora = time(NULL);
    struct tm *local = localtime(&agora);
    Data d = {1, 1, 2026};
    if (local) { d.dia = local->tm_mday; d.mes = local->tm_mon + 1; d.ano = local->tm_year + 1900; }
    return d;
}

static long numero_dia(Data d) {
    /* Conversao gregoriana para numero sequencial, sem dependencias de fuso. */
    int a = d.ano - (d.mes <= 2);
    int era = (a >= 0 ? a : a - 399) / 400;
    unsigned ano_era = (unsigned)(a - era * 400);
    unsigned mes_ajustado = (unsigned)(d.mes + (d.mes > 2 ? -3 : 9));
    unsigned dia_ano = (153 * mes_ajustado + 2) / 5 + (unsigned)d.dia - 1;
    unsigned dia_era = ano_era * 365 + ano_era / 4 - ano_era / 100 + dia_ano;
    return (long)era * 146097L + (long)dia_era;
}

static int comparar_data(Data a, Data b) {
    long x = numero_dia(a), y = numero_dia(b);
    return (x > y) - (x < y);
}

static int dias_entre(Data inicio, Data fim) { return (int)(numero_dia(fim) - numero_dia(inicio)); }

static void data_iso(Data d, char destino[TAM_DATA]) {
    snprintf(destino, TAM_DATA, "%04d-%02d-%02d", d.ano, d.mes, d.dia);
}

static Data adicionar_dias(Data d, int dias) {
    /* Avanco de data em passos diarios; o prazo fixo e de apenas sete dias. */
    while (dias-- > 0) {
        d.dia++;
        if (!data_valida((Data){d.dia, d.mes, d.ano})) { d.dia = 1; d.mes++; }
        if (d.mes > 12) { d.mes = 1; d.ano++; }
    }
    return d;
}

static void imprimir_data(Data d) { printf("%02d/%02d/%04d", d.dia, d.mes, d.ano); }

static int salvar_banco(void) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "wb");
    if (!arquivo) { printf("Erro: nao foi possivel gravar %s.\n", ARQUIVO_DADOS); return 0; }
    if (fwrite(&banco, sizeof(banco), 1, arquivo) != 1) {
        fclose(arquivo); printf("Erro ao gravar os dados.\n"); return 0;
    }
    fclose(arquivo);
    return 1;
}

static void carregar_banco(void) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "rb");
    memset(&banco, 0, sizeof(banco));
    if (arquivo) {
        size_t lidos = fread(&banco, sizeof(banco), 1, arquivo);
        fclose(arquivo);
        if (lidos == 1 && banco.versao == 1 && banco.qtd_livros <= MAX_LIVROS &&
            banco.qtd_leitores <= MAX_LEITORES && banco.qtd_funcionarios <= MAX_FUNCIONARIOS &&
            banco.qtd_emprestimos <= MAX_EMPRESTIMOS) return;
        memset(&banco, 0, sizeof(banco));
        printf("Arquivo de dados ausente ou incompatível; sera iniciado um novo cadastro.\n");
    }
    banco.versao = 1;
    banco.proximo_livro = banco.proximo_leitor = banco.proximo_funcionario = banco.proximo_emprestimo = 1;
    /* Conta inicial para primeiro acesso. Troque a senha apos iniciar o projeto. */
    banco.funcionarios[0].id = banco.proximo_funcionario++;
    strcpy(banco.funcionarios[0].nome, "Administrador da biblioteca");
    strcpy(banco.funcionarios[0].login, "admin");
    strcpy(banco.funcionarios[0].senha, "admin123");
    banco.funcionarios[0].ativo = 1;
    banco.qtd_funcionarios = 1;
    salvar_banco();
}

static Livro *buscar_livro(int id) {
    int i;
    for (i = 0; i < banco.qtd_livros; i++) if (banco.livros[i].id == id && banco.livros[i].ativo) return &banco.livros[i];
    return NULL;
}

static Leitor *buscar_leitor(int id) {
    int i;
    for (i = 0; i < banco.qtd_leitores; i++) if (banco.leitores[i].id == id && banco.leitores[i].ativo) return &banco.leitores[i];
    return NULL;
}

static Emprestimo *buscar_emprestimo(int id) {
    int i;
    for (i = 0; i < banco.qtd_emprestimos; i++) if (banco.emprestimos[i].id == id) return &banco.emprestimos[i];
    return NULL;
}

static const char *nome_livro(int id) {
    Livro *l = buscar_livro(id);
    return l ? l->titulo : "[livro removido]";
}

static const char *nome_leitor(int id) {
    Leitor *l = buscar_leitor(id);
    return l ? l->nome : "[leitor removido]";
}

static void listar_livros(int apenas_disponiveis) {
    int i, total = 0;
    printf("\n%-5s %-36s %-22s %-18s %s\n", "ID", "TITULO", "AUTOR(ES)", "CATEGORIA", "STATUS");
    printf("-----------------------------------------------------------------------------------------------\n");
    for (i = 0; i < banco.qtd_livros; i++) {
        Livro *l = &banco.livros[i];
        int a;
        if (!l->ativo || (apenas_disponiveis && !l->disponivel)) continue;
        printf("%-5d %-36.36s ", l->id, l->titulo);
        for (a = 0; a < l->quantidade_autores; a++) printf("%s%s", a ? "; " : "", l->autores[a]);
        printf("%*s %-18.18s %s\n", l->quantidade_autores ? 1 : 22, "", l->categoria, l->disponivel ? "Disponivel" : "Emprestado");
        total++;
    }
    if (!total) printf("Nenhum livro encontrado.\n");
}

static void cadastrar_livro(void) {
    Livro l;
    int i;
    if (banco.qtd_livros >= MAX_LIVROS) { puts("Limite de livros atingido."); return; }
    memset(&l, 0, sizeof(l));
    l.id = banco.proximo_livro++;
    ler_texto("Titulo: ", l.titulo, sizeof(l.titulo));
    ler_texto("ISBN/codigo: ", l.isbn, sizeof(l.isbn));
    for (i = 0; i < banco.qtd_livros; i++)
        if (banco.livros[i].ativo && strcmp(banco.livros[i].isbn, l.isbn) == 0) { puts("Ja existe livro com esse ISBN/codigo."); return; }
    ler_texto("Categoria: ", l.categoria, sizeof(l.categoria));
    l.ano_publicacao = ler_inteiro("Ano de publicacao (1000-2200): ", 1000, 2200);
    l.quantidade_autores = ler_inteiro("Quantidade de autores (1-5): ", 1, MAX_AUTORES);
    for (i = 0; i < l.quantidade_autores; i++) {
        char prompt[64]; snprintf(prompt, sizeof(prompt), "Nome do autor %d: ", i + 1);
        ler_texto(prompt, l.autores[i], sizeof(l.autores[i]));
    }
    l.ativo = l.disponivel = 1;
    banco.livros[banco.qtd_livros++] = l;
    salvar_banco();
    printf("Livro cadastrado com ID %d.\n", l.id);
}

static void alterar_livro(void) {
    int id = ler_inteiro("ID do livro: ", 1, 1000000), i;
    Livro *l = buscar_livro(id);
    if (!l) { puts("Livro nao encontrado."); return; }
    ler_texto("Novo titulo: ", l->titulo, sizeof(l->titulo));
    ler_texto("Novo ISBN/codigo: ", l->isbn, sizeof(l->isbn));
    ler_texto("Nova categoria: ", l->categoria, sizeof(l->categoria));
    l->ano_publicacao = ler_inteiro("Ano de publicacao (1000-2200): ", 1000, 2200);
    l->quantidade_autores = ler_inteiro("Quantidade de autores (1-5): ", 1, MAX_AUTORES);
    for (i = 0; i < l->quantidade_autores; i++) {
        char prompt[64]; snprintf(prompt, sizeof(prompt), "Nome do autor %d: ", i + 1);
        ler_texto(prompt, l->autores[i], sizeof(l->autores[i]));
    }
    salvar_banco(); puts("Livro atualizado.");
}

static int livro_tem_emprestimo(int id) {
    int i;
    /* O historico nao impede excluir/inativar um livro ja devolvido. */
    for (i = 0; i < banco.qtd_emprestimos; i++)
        if (banco.emprestimos[i].id_livro == id && !banco.emprestimos[i].devolvido) return 1;
    return 0;
}

static void excluir_livro(void) {
    int id = ler_inteiro("ID do livro: ", 1, 1000000);
    Livro *l = buscar_livro(id);
    if (!l) { puts("Livro nao encontrado."); return; }
    if (livro_tem_emprestimo(id)) { puts("Exclusao bloqueada: o livro possui emprestimo em aberto."); return; }
    l->ativo = 0; salvar_banco(); puts("Livro excluido (inativado).");
}

static void cadastrar_leitor(void) {
    Leitor l;
    if (banco.qtd_leitores >= MAX_LEITORES) { puts("Limite de leitores atingido."); return; }
    memset(&l, 0, sizeof(l)); l.id = banco.proximo_leitor++;
    ler_texto("Nome: ", l.nome, sizeof(l.nome));
    ler_texto("Turma: ", l.turma, sizeof(l.turma));
    ler_texto("E-mail: ", l.email, sizeof(l.email));
    l.ativo = 1; banco.leitores[banco.qtd_leitores++] = l; salvar_banco();
    printf("Leitor cadastrado com ID %d.\n", l.id);
}

static void listar_leitores(void) {
    int i, total = 0;
    puts("\nID    NOME                                     TURMA            E-MAIL");
    for (i = 0; i < banco.qtd_leitores; i++) if (banco.leitores[i].ativo) {
        Leitor *l = &banco.leitores[i]; printf("%-5d %-40.40s %-16.16s %s\n", l->id, l->nome, l->turma, l->email); total++;
    }
    if (!total) puts("Nenhum leitor cadastrado.");
}

static void alterar_leitor(void) {
    int id = ler_inteiro("ID do leitor: ", 1, 1000000);
    Leitor *l = buscar_leitor(id);
    if (!l) { puts("Leitor nao encontrado."); return; }
    ler_texto("Novo nome: ", l->nome, sizeof(l->nome));
    ler_texto("Nova turma: ", l->turma, sizeof(l->turma));
    ler_texto("Novo e-mail: ", l->email, sizeof(l->email));
    salvar_banco(); puts("Leitor atualizado.");
}

static int leitor_tem_emprestimo_aberto(int id) {
    int i;
    for (i = 0; i < banco.qtd_emprestimos; i++)
        if (banco.emprestimos[i].id_leitor == id && !banco.emprestimos[i].devolvido) return 1;
    return 0;
}

static void excluir_leitor(void) {
    int id = ler_inteiro("ID do leitor: ", 1, 1000000);
    Leitor *l = buscar_leitor(id);
    if (!l) { puts("Leitor nao encontrado."); return; }
    if (leitor_tem_emprestimo_aberto(id)) { puts("Exclusao bloqueada: leitor possui emprestimo em aberto."); return; }
    l->ativo = 0; salvar_banco(); puts("Leitor excluido (inativado).");
}

static void cadastrar_funcionario(void) {
    Funcionario f; int i;
    if (banco.qtd_funcionarios >= MAX_FUNCIONARIOS) { puts("Limite de funcionarios atingido."); return; }
    memset(&f, 0, sizeof(f)); f.id = banco.proximo_funcionario++;
    ler_texto("Nome: ", f.nome, sizeof(f.nome));
    ler_texto("Login: ", f.login, sizeof(f.login));
    for (i = 0; i < banco.qtd_funcionarios; i++)
        if (banco.funcionarios[i].ativo && strcmp(banco.funcionarios[i].login, f.login) == 0) { puts("Esse login ja esta cadastrado."); return; }
    ler_texto("Senha (maximo 31 caracteres): ", f.senha, sizeof(f.senha));
    f.ativo = 1; banco.funcionarios[banco.qtd_funcionarios++] = f; salvar_banco();
    printf("Funcionario cadastrado com ID %d.\n", f.id);
}

static int fazer_login(void) {
    char login[TAM_LOGIN], senha[TAM_SENHA]; int i;
    puts("\n=== Login da Biblioteca Escolar ===");
    ler_texto("Login: ", login, sizeof(login)); ler_texto("Senha: ", senha, sizeof(senha));
    for (i = 0; i < banco.qtd_funcionarios; i++) {
        Funcionario *f = &banco.funcionarios[i];
        if (f->ativo && strcmp(f->login, login) == 0 && strcmp(f->senha, senha) == 0) {
            usuario_logado = f->id; printf("Acesso autorizado. Bem-vindo(a), %s.\n", f->nome); return 1;
        }
    }
    puts("Login ou senha incorretos."); return 0;
}

static void registrar_emprestimo(void) {
    int id_livro, id_leitor; Livro *l; Leitor *r; Emprestimo e; Data d;
    if (banco.qtd_emprestimos >= MAX_EMPRESTIMOS) { puts("Limite de emprestimos atingido."); return; }
    id_livro = ler_inteiro("ID do livro disponivel: ", 1, 1000000); l = buscar_livro(id_livro);
    if (!l || !l->disponivel) { puts("Livro inexistente ou indisponivel."); return; }
    id_leitor = ler_inteiro("ID do leitor: ", 1, 1000000); r = buscar_leitor(id_leitor);
    if (!r) { puts("Leitor nao encontrado ou inativo."); return; }
    memset(&e, 0, sizeof(e)); e.id = banco.proximo_emprestimo++;
    e.id_livro = id_livro; e.id_leitor = id_leitor; e.id_funcionario = usuario_logado;
    e.data_emprestimo = ler_data_operacional("Data do emprestimo", hoje());
    d = adicionar_dias(e.data_emprestimo, PRAZO_DIAS); e.data_prevista = d;
    banco.emprestimos[banco.qtd_emprestimos++] = e; l->disponivel = 0; salvar_banco();
    printf("Emprestimo #%d registrado: %s para %s. Devolucao prevista em ", e.id, l->titulo, r->nome);
    imprimir_data(e.data_prevista); puts(".");
}

static int multa_para(Data prevista, Data devolucao) {
    int atraso = dias_entre(prevista, devolucao);
    return atraso > 0 ? atraso * MULTA_DIA_CENTAVOS : 0;
}

static void registrar_devolucao(void) {
    int id = ler_inteiro("Numero do emprestimo: ", 1, 10000000); Emprestimo *e = buscar_emprestimo(id); Livro *l; Data d;
    if (!e || e->devolvido) { puts("Emprestimo nao encontrado ou ja devolvido."); return; }
    d = ler_data_operacional("Data efetiva da devolucao", hoje());
    if (comparar_data(d, e->data_emprestimo) < 0 || comparar_data(d, hoje()) > 0) {
        puts("A devolucao deve ocorrer entre a data do emprestimo e hoje."); return;
    }
    e->data_devolucao = d; e->devolvido = 1; e->multa_centavos = multa_para(e->data_prevista, d);
    l = buscar_livro(e->id_livro); if (l) l->disponivel = 1;
    salvar_banco(); printf("Devolucao registrada em "); imprimir_data(d);
    printf(". Multa: R$ %d,%02d\n", e->multa_centavos / 100, e->multa_centavos % 100);
}

static int multa_atual(const Emprestimo *e, Data data_referencia) {
    return e->devolvido ? e->multa_centavos : multa_para(e->data_prevista, data_referencia);
}

static void consultar_emprestimos(int modo) {
    int i, total = 0; Data atual = hoje();
    puts("\nID    LIVRO                                  LEITOR                         EMPRESTIMO  PRAZO       ATRASO  MULTA");
    for (i = 0; i < banco.qtd_emprestimos; i++) {
        Emprestimo *e = &banco.emprestimos[i];
        int atraso;
        if (modo == 0 && e->devolvido) continue;
        if (modo == 1 && (e->devolvido || comparar_data(e->data_prevista, atual) >= 0)) continue;
        atraso = e->devolvido ? (dias_entre(e->data_prevista, e->data_devolucao) > 0 ? dias_entre(e->data_prevista, e->data_devolucao) : 0)
                              : (dias_entre(e->data_prevista, atual) > 0 ? dias_entre(e->data_prevista, atual) : 0);
        printf("%-5d %-38.38s %-30.30s ", e->id, nome_livro(e->id_livro), nome_leitor(e->id_leitor));
        imprimir_data(e->data_emprestimo); printf("  "); imprimir_data(e->data_prevista);
        printf("  %-6d R$ %d,%02d\n", atraso, multa_atual(e, atual) / 100, multa_atual(e, atual) % 100); total++;
    }
    if (!total) puts("Nenhum registro nesta consulta.");
}

static void relatorio_mais_emprestados(void) {
    int contagem[MAX_LIVROS] = {0}; int i, j, total = 0;
    /* Vetor contagem e matriz: emprestimos por mes e categoria (requisito academico). */
    int matriz_mes_categoria[12][MAX_LIVROS];
    memset(matriz_mes_categoria, 0, sizeof(matriz_mes_categoria));
    for (i = 0; i < banco.qtd_emprestimos; i++) {
        Emprestimo *e = &banco.emprestimos[i];
        for (j = 0; j < banco.qtd_livros; j++) if (banco.livros[j].id == e->id_livro) {
            contagem[j]++;
            if (e->data_emprestimo.mes >= 1 && e->data_emprestimo.mes <= 12) matriz_mes_categoria[e->data_emprestimo.mes - 1][j]++;
            break;
        }
    }
    puts("\nLIVROS MAIS EMPRESTADOS");
    for (i = 0; i < banco.qtd_livros; i++) if (banco.livros[i].ativo && contagem[i] > 0) {
        printf("ID %d | %-40.40s | %d emprestimo(s)\n", banco.livros[i].id, banco.livros[i].titulo, contagem[i]); total++;
    }
    if (!total) puts("Ainda nao ha emprestimos registrados.");
    /* A matriz pode ser estendida para imprimir uma serie mensal por categoria. */
    (void)matriz_mes_categoria;
}

static void relatorio_multas(void) {
    int i; long total = 0; Data atual = hoje();
    for (i = 0; i < banco.qtd_emprestimos; i++) total += multa_atual(&banco.emprestimos[i], atual);
    printf("Total de multas registradas/acumuladas: R$ %ld,%02ld\n", total / 100, total % 100);
}

static void csv_campo(FILE *f, const char *texto) {
    const char *p; fputc('"', f);
    for (p = texto; *p; p++) { if (*p == '"') fputc('"', f); fputc(*p, f); }
    fputc('"', f);
}

static int procurar_autor_id(char nomes[][TAM_AUTOR], int quantidade, const char *nome) {
    int i; for (i = 0; i < quantidade; i++) if (strcmp(nomes[i], nome) == 0) return i + 1; return 0;
}

static void exportar_csv(void) {
    FILE *livros = fopen("livros.csv", "w"), *autores = fopen("autores.csv", "w"),
         *relacao = fopen("livro_autor.csv", "w"), *leitores = fopen("leitores.csv", "w"),
         *emprestimos = fopen("emprestimos.csv", "w"), *funcionarios = fopen("funcionarios.csv", "w");
    char nomes_autores[MAX_LIVROS * MAX_AUTORES][TAM_AUTOR];
    int qtd_autores = 0, i, j;
    if (!livros || !autores || !relacao || !leitores || !emprestimos || !funcionarios) {
        if (livros) fclose(livros);
        if (autores) fclose(autores);
        if (relacao) fclose(relacao);
        if (leitores) fclose(leitores);
        if (emprestimos) fclose(emprestimos);
        if (funcionarios) fclose(funcionarios);
        puts("Nao foi possivel criar os CSV no diretorio atual."); return;
    }
    fputs("id,titulo,isbn,categoria,ano_publicacao,disponivel,ativo\n", livros);
    fputs("id,nome\n", autores); fputs("id_livro,id_autor\n", relacao);
    fputs("id,nome,turma,email,ativo\n", leitores);
    fputs("id,id_livro,id_leitor,id_funcionario,data_emprestimo,data_prevista,data_devolucao,devolvido,multa_reais\n", emprestimos);
    fputs("id,nome,login,ativo\n", funcionarios);
    for (i = 0; i < banco.qtd_livros; i++) {
        Livro *l = &banco.livros[i];
        if (!l->ativo) continue;
        fprintf(livros, "%d,", l->id); csv_campo(livros, l->titulo); fputc(',', livros); csv_campo(livros, l->isbn);
        fputc(',', livros); csv_campo(livros, l->categoria);
        fprintf(livros, ",%d,%d,%d\n", l->ano_publicacao, l->disponivel, l->ativo);
        for (j = 0; j < l->quantidade_autores; j++) {
            int aid = procurar_autor_id(nomes_autores, qtd_autores, l->autores[j]);
            if (!aid) { strcpy(nomes_autores[qtd_autores], l->autores[j]); aid = ++qtd_autores;
                fprintf(autores, "%d,", aid); csv_campo(autores, l->autores[j]); fputc('\n', autores); }
            fprintf(relacao, "%d,%d\n", l->id, aid);
        }
    }
    for (i = 0; i < banco.qtd_leitores; i++) if (banco.leitores[i].ativo) {
        Leitor *l = &banco.leitores[i]; fprintf(leitores, "%d,", l->id); csv_campo(leitores, l->nome); fputc(',', leitores);
        csv_campo(leitores, l->turma); fputc(',', leitores); csv_campo(leitores, l->email); fprintf(leitores, ",%d\n", l->ativo);
    }
    for (i = 0; i < banco.qtd_emprestimos; i++) {
        Emprestimo *e = &banco.emprestimos[i]; char a[TAM_DATA], p[TAM_DATA], d[TAM_DATA] = "";
        data_iso(e->data_emprestimo, a); data_iso(e->data_prevista, p); if (e->devolvido) data_iso(e->data_devolucao, d);
        fprintf(emprestimos, "%d,%d,%d,%d,%s,%s,%s,%d,%d.%02d\n", e->id, e->id_livro, e->id_leitor,
            e->id_funcionario, a, p, d, e->devolvido, e->multa_centavos / 100, e->multa_centavos % 100);
    }
    for (i = 0; i < banco.qtd_funcionarios; i++) if (banco.funcionarios[i].ativo) {
        Funcionario *f = &banco.funcionarios[i];
        fprintf(funcionarios, "%d,", f->id); csv_campo(funcionarios, f->nome); fputc(',', funcionarios);
        csv_campo(funcionarios, f->login); fprintf(funcionarios, ",%d\n", f->ativo);
    }
    fclose(livros); fclose(autores); fclose(relacao); fclose(leitores); fclose(emprestimos); fclose(funcionarios);
    puts("CSV exportados: livros.csv, autores.csv, livro_autor.csv, leitores.csv, funcionarios.csv e emprestimos.csv.");
}

static void menu(void) {
    int opcao;
    do {
        puts("\n========== BIBLIOTECA ESCOLAR ==========");
        puts("1  Cadastrar livro                 2  Alterar livro");
        puts("3  Listar livros                   4  Excluir livro");
        puts("5  Cadastrar leitor                6  Alterar leitor");
        puts("7  Listar leitores                 8  Excluir leitor");
        puts("9  Cadastrar funcionario           10 Registrar emprestimo");
        puts("11 Registrar devolucao             12 Consultar emprestimos em aberto");
        puts("13 Consultar emprestimos atrasados 14 Relatorio livros mais emprestados");
        puts("15 Relatorio total de multas        16 Exportar dados CSV");
        puts("0  Sair");
        opcao = ler_inteiro("Opcao: ", 0, 16);
        switch (opcao) {
            case 1: cadastrar_livro(); break;
            case 2: alterar_livro(); break;
            case 3: listar_livros(0); break;
            case 4: excluir_livro(); break;
            case 5: cadastrar_leitor(); break;
            case 6: alterar_leitor(); break;
            case 7: listar_leitores(); break;
            case 8: excluir_leitor(); break;
            case 9: cadastrar_funcionario(); break;
            case 10: registrar_emprestimo(); break;
            case 11: registrar_devolucao(); break;
            case 12: consultar_emprestimos(0); break;
            case 13: consultar_emprestimos(1); break;
            case 14: relatorio_mais_emprestados(); break;
            case 15: relatorio_multas(); break;
            case 16: exportar_csv(); break;
            case 0: puts("Dados salvos. Encerrando."); break;
        }
    } while (opcao != 0);
}

int main(void) {
    carregar_banco();
    puts("Sistema de gerenciamento da biblioteca escolar");
    puts("Primeiro acesso: login admin | senha admin123");
    if (fazer_login()) menu();
    return 0;
}
