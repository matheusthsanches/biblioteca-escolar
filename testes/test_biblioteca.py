"""Testes do programa em C e do script SQL. Rodar na raiz: python testes/test_biblioteca.py

Cada teste compila/usa o programa em uma pasta temporaria e conversa com ele
pelo teclado (stdin), como uma pessoa faria. Nada e gravado no projeto.
"""
import csv
import shutil
import sqlite3
import subprocess
import tempfile
import unittest
from datetime import date, timedelta
from pathlib import Path

RAIZ = Path(__file__).resolve().parent.parent
LOGIN = ["admin", "admin123"]
LIVRO = ["1", "A casa sem relogio", "978-2", "Romance", "1899", "1", "Livia Autora"]
LEITOR = ["5", "Clara Leitora", "1A", "clara@example.com"]


def br(d):
    return d.strftime("%d/%m/%Y")


class TesteProgramaC(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.pasta_programa = tempfile.TemporaryDirectory()
        cls.programa = Path(cls.pasta_programa.name) / "biblioteca.exe"
        subprocess.run(
            ["gcc", "-std=c99", "-Wall", "-Wextra", "-Werror",
             str(RAIZ / "biblioteca.c"), "-o", str(cls.programa)],
            check=True,
        )

    @classmethod
    def tearDownClass(cls):
        cls.pasta_programa.cleanup()

    def setUp(self):
        temporaria = tempfile.TemporaryDirectory()
        self.addCleanup(temporaria.cleanup)
        self.pasta = Path(temporaria.name)

    def rodar(self, *linhas, login=LOGIN):
        entrada = "\n".join([*login, *linhas, "0"]) + "\n"
        resultado = subprocess.run(
            [str(self.programa)], input=entrada, cwd=self.pasta,
            capture_output=True, text=True, encoding="utf-8", timeout=10,
        )
        self.assertEqual(resultado.returncode, 0)
        return resultado.stdout

    def test_senha_errada_nao_abre_o_menu(self):
        saida = self.rodar(login=["admin", "errada"])
        self.assertIn("Login ou senha incorretos.", saida)
        self.assertNotIn("Cadastrar livro", saida)

    def test_dados_continuam_depois_de_fechar(self):
        self.rodar(*LIVRO, *LEITOR)
        saida = self.rodar("3", "7")
        self.assertIn("A casa sem relogio", saida)
        self.assertIn("clara@example.com", saida)

    def test_isbn_repetido_e_recusado(self):
        self.assertIn("Ja existe livro com esse ISBN/codigo.", self.rodar(*LIVRO, *LIVRO[:3]))

    def test_opcao_e_ano_invalidos_pedem_de_novo(self):
        saida = self.rodar("99", "abc", *LIVRO[:4], "999", *LIVRO[4:])
        self.assertEqual(saida.count("Informe um numero entre 0 e 16."), 2)
        self.assertIn("Informe um numero entre 1000 e 2200.", saida)
        self.assertIn("Livro cadastrado com ID 1.", saida)

    def test_prazo_e_multa_por_atraso(self):
        inicio = date.today() - timedelta(days=10)
        saida = self.rodar(*LIVRO, *LEITOR, "10", "1", "1", br(inicio), "11", "1", "")
        self.assertIn("Devolucao prevista em " + br(inicio + timedelta(days=7)), saida)
        self.assertIn("Multa: R$ 1,50", saida)  # 3 dias de atraso x R$ 0,50

    def test_devolucao_no_prazo_nao_tem_multa(self):
        inicio = date.today() - timedelta(days=7)
        saida = self.rodar(*LIVRO, *LEITOR, "10", "1", "1", br(inicio), "11", "1", "")
        self.assertIn("Multa: R$ 0,00", saida)

    def test_data_impossivel_ou_futura_e_recusada(self):
        amanha = br(date.today() + timedelta(days=1))
        saida = self.rodar(*LIVRO, *LEITOR, "10", "1", "1", "31/02/2026", amanha, "")
        self.assertEqual(saida.count("Data invalida."), 2)
        self.assertIn("Emprestimo #1 registrado", saida)

    def test_livro_emprestado_nao_sai_de_novo_nem_e_excluido(self):
        saida = self.rodar(*LIVRO, *LEITOR, "10", "1", "1", "", "10", "1", "4", "1", "8", "1")
        self.assertIn("Livro inexistente ou indisponivel.", saida)
        self.assertIn("Exclusao bloqueada: o livro possui emprestimo em aberto.", saida)
        self.assertIn("Exclusao bloqueada: leitor possui emprestimo em aberto.", saida)

    def test_dados_de_exemplo_e_csv(self):
        shutil.copy(RAIZ / "dados_exemplo" / "biblioteca.dat", self.pasta)
        self.rodar("16")
        with open(self.pasta / "emprestimos.csv", encoding="utf-8", newline="") as arquivo:
            linhas = list(csv.DictReader(arquivo))
        no_c = [(int(l["id"]), int(l["id_livro"]), int(l["id_leitor"]), l["data_emprestimo"],
                 l["data_prevista"], l["data_devolucao"] or None) for l in linhas]
        no_sql = abrir_sql().execute(
            "SELECT id_emprestimo, id_livro, id_leitor, data_emprestimo, data_prevista,"
            " data_devolucao FROM EMPRESTIMO ORDER BY id_emprestimo").fetchall()
        self.assertEqual(no_c, no_sql)
        self.assertEqual(len(no_c), 15)


def abrir_sql():
    conexao = sqlite3.connect(":memory:")
    conexao.executescript((RAIZ / "banco" / "biblioteca.sql").read_text(encoding="utf-8"))
    conexao.execute("PRAGMA foreign_keys = ON")
    return conexao


class TesteSQL(unittest.TestCase):
    def setUp(self):
        self.banco = abrir_sql()
        self.addCleanup(self.banco.close)

    def recusa(self, comando):
        with self.assertRaises(sqlite3.IntegrityError):
            self.banco.execute(comando)

    def test_multas_guardadas_batem_com_as_datas(self):
        calculadas = self.banco.execute(
            "SELECT id_emprestimo, CAST(julianday(data_devolucao) - julianday(data_prevista)"
            " AS INTEGER) FROM EMPRESTIMO WHERE data_devolucao > data_prevista ORDER BY 1").fetchall()
        guardadas = self.banco.execute(
            "SELECT id_emprestimo, dias_atraso FROM MULTA ORDER BY 1").fetchall()
        self.assertEqual(calculadas, guardadas)

    def test_banco_recusa_dados_invalidos(self):
        novo = "INSERT INTO EMPRESTIMO VALUES (99, {}, {}, 1, '2026-11-05', '{}', NULL)"
        self.recusa(novo.format(3, 1, "2026-11-12"))   # livro 3 ja esta emprestado
        self.recusa(novo.format(5, 77, "2026-11-12"))  # leitor nao existe
        self.recusa(novo.format(5, 1, "2026-11-20"))   # prazo diferente de 7 dias
        self.banco.execute(novo.format(5, 1, "2026-11-12"))


if __name__ == "__main__":
    unittest.main()
