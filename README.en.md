# School library

[Português](README.md) | **English**

A command-line system written in C to run a school library: books, readers, loans, returns and late fees. The same problem is also modeled in two databases, SQLite (relational) and MongoDB (documents), with equivalent queries in both.

**College project**, made for the Systems Analysis and Development degree at UNIP (Brazil). The books, authors, readers, emails and loans are made up. The program's screens and the code are in Portuguese.

## What it does

- Staff login.
- Adds, edits, lists and deletes books (with up to 5 authors) and readers.
- Records loans, due in 7 days, and returns, with a late fee of R$ 0.50 per day.
- Lists open and overdue loans, with the days late and the fee up to today.
- Shows how many times each book was borrowed and the total in fees.
- Exports the loans and the active records to CSV, without the passwords.
- Refuses to lend a book that is already out, or to delete a book or reader with an open loan.

Part of a run on 2026-12-29, using the sample data (option 11, return a book):

```
Numero do emprestimo: 10
Data efetiva da devolucao (DD/MM/AAAA; Enter = hoje 29/12/2026):
Devolucao registrada em 29/12/2026. Multa: R$ 31,50
```

The book was due on 2026-10-27: 63 days late x R$ 0.50.

## How to run

You need `gcc`. On Windows, it comes with [MSYS2](https://www.msys2.org/). Download the project from **Code > Download ZIP**, extract it and open a terminal in the folder that contains `biblioteca.c`.

Windows:

```
gcc -std=c99 -Wall -Wextra biblioteca.c -o biblioteca.exe
copy dados_exemplo\biblioteca.dat .
.\biblioteca.exe
```

Linux or macOS:

```
gcc -std=c99 -Wall -Wextra biblioteca.c -o biblioteca
cp dados_exemplo/biblioteca.dat .
./biblioteca
```

Sign in with login `admin` and password `admin123`, which exist only for the demo.

Copying `biblioteca.dat` is optional: it brings 10 books, 10 readers and 15 loans. Without it, the program starts empty. To start over, delete `biblioteca.dat` from the program's folder.

### Databases

- **SQLite:** `sqlite3 biblioteca.db ".read banco/biblioteca.sql"` creates the tables, inserts the data and prints the queries. You can also open the script in DB Browser for SQLite.
- **MongoDB:** `mongosh "mongodb://localhost:27017" banco/biblioteca.mongodb.js`, only once, on a server that does not have a `biblioteca_escolar` database yet.
- **Diagram:** paste the content of `banco/modelo.dbml` into [dbdiagram.io](https://dbdiagram.io) to see the tables and how they connect.

Both scripts answer the same six questions: available books, open loans, overdue loans, most borrowed books, total fees and the authors of each book. They use 2026-11-09 as the reference date, so the result is always the same.

## How to test

With `gcc` and Python 3 installed:

```
python testes/test_biblioteca.py
```

On Linux or macOS the command may be `python3`. The tests compile the program in a temporary folder and use it through the keyboard, as a person would. They cover login, due dates, fees, invalid dates and blocked actions, and check the rules of the SQLite database. The MongoDB script is not part of the automated tests.

## Structure

| File | Content |
|---|---|
| `biblioteca.c` | The whole program |
| `banco/biblioteca.sql` | Tables, constraints, data and queries in SQLite |
| `banco/biblioteca.mongodb.js` | The same data and queries in MongoDB |
| `banco/modelo.dbml` | Table model |
| `dados_exemplo/biblioteca.dat` | Fictitious data for the C program |
| `testes/test_biblioteca.py` | Automated tests |

The C program does not connect to the databases: it saves to its own file. These are three implementations of the same problem.

## Decisions

- **Fees in cents, as whole numbers**, to avoid rounding errors.
- **Deleting means deactivating.** The book leaves the lists, but the loan history is kept.
- **Rules in the database too.** In SQLite, `CHECK`, `UNIQUE` and foreign keys refuse invalid data, and a partial unique index prevents two open loans of the same book.
- **Authors stored differently.** In SQLite they have their own table, linked to the books; in MongoDB they are also inside the book document.

## Limitations

- Passwords are saved without encryption. This is for study, not for real use.
- Each entry stands for a single copy of the book.
- The C program's most borrowed books report comes out in registration order. The SQL and MongoDB queries sort by quantity.
- When editing a book, the C program does not check whether the new ISBN already exists. It also accepts two readers with the same email, which the SQLite database refuses.
- In the book list, the columns are misaligned when the authors' names have different lengths.
- Text longer than the field limit is refused, but beyond about 510 characters the rest is read as the next answer.
- If the input is interrupted in the middle of a registration, the program may save the record with empty fields.
- If `biblioteca.dat` is incomplete or from another version, the program warns and starts a new set of records over it, and the old data is lost. Keep a copy of the file.
- Apart from that, the program trusts the content of `biblioteca.dat`. A tampered file can make the program fail.
- `biblioteca.dat` is a binary file that depends on the program's structures: if they change, the old file stops working.

## Authors

College project made together by:

- [matheusthsanches](https://github.com/matheusthsanches)
- [aquimpbgamer12345-cloud](https://github.com/aquimpbgamer12345-cloud)

## License

[MIT](LICENSE)
