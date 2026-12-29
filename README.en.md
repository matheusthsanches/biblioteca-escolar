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

Part of a run on 2026-12-29, returning (option 11) a book borrowed on 2026-12-01:

```
Numero do emprestimo: 1
Data efetiva da devolucao (DD/MM/AAAA; Enter = hoje 29/12/2026): 11/12/2026
Devolucao registrada em 11/12/2026. Multa: R$ 1,50
```

The book was due on 2026-12-08: 3 days late x R$ 0.50.

## How to run

You need `gcc`. On Windows, it comes with [MSYS2](https://www.msys2.org/). Download the project from **Code > Download ZIP**, extract it and open a terminal in the folder that contains `biblioteca.c`.

Windows:

```
gcc -std=c99 -Wall -Wextra biblioteca.c -o biblioteca.exe
.\biblioteca.exe
```

Linux or macOS:

```
gcc -std=c99 -Wall -Wextra biblioteca.c -o biblioteca
./biblioteca
```

Sign in with login `admin` and password `admin123`, which exist only for the demo.

The program starts empty. To try it:

1. Option **1**: add a book. It gets ID 1.
2. Option **5**: add a reader. It also gets ID 1.
3. Option **10**: record a loan, giving both IDs and the date (DD/MM/YYYY). With a date more than 7 days ago, returning the book (option **11**) produces a fee.

The data is saved in `biblioteca.dat`, created in the program's folder. To start over, close the program and delete that file.

### Databases

- **SQLite:** `sqlite3 biblioteca.db ".read banco/biblioteca.sql"` creates the tables, inserts the data and prints the queries. You can also open the script in DB Browser for SQLite.
- **MongoDB:** `mongosh "mongodb://localhost:27017" banco/biblioteca.mongodb.js`, only once, on a server that does not have a `biblioteca_escolar` database yet.
- **Diagram:** paste the content of `banco/modelo.dbml` into [dbdiagram.io](https://dbdiagram.io) to see the tables and how they connect.

Both scripts answer the same six questions: available books, open loans, overdue loans, most borrowed books, total fees and the authors of each book. They use 2026-11-09 as the reference date, so the result is always the same.

## Structure

| File | Content |
|---|---|
| `biblioteca.c` | The whole program |
| `banco/biblioteca.sql` | Tables, constraints, data and queries in SQLite |
| `banco/biblioteca.mongodb.js` | The same data and queries in MongoDB |
| `banco/modelo.dbml` | Table model |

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
