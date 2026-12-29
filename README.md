# Biblioteca escolar

**Português** | [English](README.en.md)

Sistema de linha de comando, escrito em C, para controlar a biblioteca de uma escola: livros, leitores, empréstimos, devoluções e multas por atraso. O mesmo problema também foi modelado em dois bancos de dados, SQLite (relacional) e MongoDB (documentos), com consultas equivalentes nos dois.

**Trabalho da faculdade**, feito no curso de Análise e Desenvolvimento de Sistemas da UNIP. Os livros, autores, leitores, e-mails e empréstimos são inventados.

## O que faz

- Login de funcionário.
- Cadastra, altera, lista e exclui livros (com até 5 autores) e leitores.
- Registra empréstimo com prazo de 7 dias e devolução com multa de R$ 0,50 por dia de atraso.
- Lista empréstimos em aberto e atrasados, com os dias e a multa até hoje.
- Mostra quantas vezes cada livro foi emprestado e o total de multas.
- Exporta os empréstimos e os cadastros ativos para CSV, sem as senhas.
- Não deixa emprestar um livro que já saiu, nem excluir livro ou leitor com empréstimo em aberto.

Trecho de uma execução em 29/12/2026, com os dados de exemplo (opção 11, devolução):

```
Numero do emprestimo: 10
Data efetiva da devolucao (DD/MM/AAAA; Enter = hoje 29/12/2026):
Devolucao registrada em 29/12/2026. Multa: R$ 31,50
```

O livro devia ter voltado em 27/10/2026: são 63 dias de atraso x R$ 0,50.

## Como rodar

Você precisa do `gcc`. No Windows, ele vem com o [MSYS2](https://www.msys2.org/). Baixe o projeto em **Code > Download ZIP**, extraia e abra um terminal na pasta onde está o `biblioteca.c`.

Windows:

```
gcc -std=c99 -Wall -Wextra biblioteca.c -o biblioteca.exe
copy dados_exemplo\biblioteca.dat .
.\biblioteca.exe
```

Linux ou macOS:

```
gcc -std=c99 -Wall -Wextra biblioteca.c -o biblioteca
cp dados_exemplo/biblioteca.dat .
./biblioteca
```

Entre com o login `admin` e a senha `admin123`, que existem só para demonstração.

Copiar o `biblioteca.dat` é opcional: ele traz 10 livros, 10 leitores e 15 empréstimos. Sem ele, o programa começa vazio. Para recomeçar, apague o `biblioteca.dat` da pasta do programa.

### Bancos de dados

- **SQLite:** `sqlite3 biblioteca.db ".read banco/biblioteca.sql"` cria as tabelas, insere os dados e mostra as consultas. Também dá para abrir o script no DB Browser for SQLite.
- **MongoDB:** `mongosh "mongodb://localhost:27017" banco/biblioteca.mongodb.js`, uma única vez, em um servidor que ainda não tenha o banco `biblioteca_escolar`.
- **Diagrama:** cole o conteúdo de `banco/modelo.dbml` em [dbdiagram.io](https://dbdiagram.io) para ver as tabelas e as ligações.

Os dois scripts respondem às mesmas seis perguntas: livros disponíveis, empréstimos em aberto, atrasados, mais emprestados, total de multas e autores de cada livro. Eles usam 09/11/2026 como data de referência, para o resultado ser sempre o mesmo.

## Como testar

Com `gcc` e Python 3 instalados:

```
python testes/test_biblioteca.py
```

No Linux ou macOS, o comando pode ser `python3`. Os testes compilam o programa em uma pasta temporária e o usam pelo teclado, como uma pessoa faria. Eles cobrem login, prazo, multa, datas inválidas e bloqueios, e conferem as regras do banco SQLite. O script do MongoDB não faz parte dos testes automáticos.

## Estrutura

| Arquivo | Conteúdo |
|---|---|
| `biblioteca.c` | O programa completo |
| `banco/biblioteca.sql` | Tabelas, restrições, dados e consultas em SQLite |
| `banco/biblioteca.mongodb.js` | Os mesmos dados e consultas em MongoDB |
| `banco/modelo.dbml` | Modelo das tabelas |
| `dados_exemplo/biblioteca.dat` | Dados fictícios para o programa em C |
| `testes/test_biblioteca.py` | Testes automatizados |

O programa em C não se conecta aos bancos: ele grava em arquivo próprio. São três implementações do mesmo problema.

## Decisões

- **Multa em centavos, com número inteiro**, para não ter erro de arredondamento.
- **Excluir é inativar.** O livro sai das listas, mas o histórico de empréstimos continua guardado.
- **Regras também no banco.** No SQLite, `CHECK`, `UNIQUE` e chaves estrangeiras recusam dado inválido, e um índice único parcial impede dois empréstimos abertos do mesmo livro.
- **Autores de formas diferentes.** No SQLite ficam em tabela própria, ligada aos livros; no MongoDB ficam também dentro do documento do livro.

## Limitações

- As senhas são gravadas sem criptografia. Serve para estudo, não para uso real.
- Cada cadastro representa um único exemplar do livro.
- O relatório de livros mais emprestados do programa em C sai na ordem de cadastro. As consultas em SQL e MongoDB ordenam pela quantidade.
- Ao alterar um livro, o programa em C não confere se o novo ISBN já existe. Ele também aceita dois leitores com o mesmo e-mail, o que o banco SQLite recusa.
- Na lista de livros, as colunas ficam desalinhadas quando os nomes dos autores têm tamanhos diferentes.
- Um texto maior que o limite do campo é recusado, mas acima de cerca de 510 caracteres a sobra é lida como a resposta seguinte.
- Se a entrada for interrompida no meio de um cadastro, o programa pode gravar o registro com campos vazios.
- Se o `biblioteca.dat` estiver incompleto ou for de outra versão, o programa avisa e começa um cadastro novo por cima dele, e os dados antigos se perdem. Guarde uma cópia do arquivo.
- Fora isso, o programa confia no conteúdo do `biblioteca.dat`. Um arquivo adulterado pode fazer o programa falhar.
- O arquivo `biblioteca.dat` é binário e depende do formato das estruturas do programa: se elas mudarem, o arquivo antigo deixa de servir.

## Autores

Trabalho da faculdade feito em conjunto por:

- [matheusthsanches](https://github.com/matheusthsanches)
- [aquimpbgamer12345-cloud](https://github.com/aquimpbgamer12345-cloud)

## Licença

[MIT](LICENSE)
