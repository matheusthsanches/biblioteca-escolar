-- Biblioteca Escolar - Modelo relacional SQLite
-- Dados de exemplo alinhados a dados_exemplo/biblioteca.dat; consultas usam 09/11/2026 como referencia.
PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS LIVRO (
    id_livro       INTEGER PRIMARY KEY,
    titulo         TEXT NOT NULL CHECK (length(trim(titulo)) > 0),
    isbn           TEXT NOT NULL UNIQUE CHECK (length(trim(isbn)) > 0),
    categoria      TEXT NOT NULL CHECK (length(trim(categoria)) > 0),
    ano_publicacao INTEGER NOT NULL CHECK (ano_publicacao BETWEEN 1000 AND 2200),
    ativo          INTEGER NOT NULL DEFAULT 1 CHECK (ativo IN (0, 1))
);

CREATE TABLE IF NOT EXISTS AUTOR (
    id_autor INTEGER PRIMARY KEY,
    nome     TEXT NOT NULL COLLATE NOCASE UNIQUE CHECK (length(trim(nome)) > 0)
);

CREATE TABLE IF NOT EXISTS LIVRO_AUTOR (
    id_livro INTEGER NOT NULL,
    id_autor INTEGER NOT NULL,
    ordem    INTEGER NOT NULL CHECK (ordem > 0),
    PRIMARY KEY (id_livro, id_autor),
    UNIQUE (id_livro, ordem),
    FOREIGN KEY (id_livro) REFERENCES LIVRO(id_livro) ON UPDATE CASCADE ON DELETE RESTRICT,
    FOREIGN KEY (id_autor) REFERENCES AUTOR(id_autor) ON UPDATE CASCADE ON DELETE RESTRICT
);

CREATE TABLE IF NOT EXISTS LEITOR (
    id_leitor INTEGER PRIMARY KEY,
    nome      TEXT NOT NULL CHECK (length(trim(nome)) > 0),
    turma     TEXT NOT NULL CHECK (length(trim(turma)) > 0),
    email     TEXT NOT NULL COLLATE NOCASE UNIQUE CHECK (length(trim(email)) > 0),
    ativo     INTEGER NOT NULL DEFAULT 1 CHECK (ativo IN (0, 1))
);

CREATE TABLE IF NOT EXISTS FUNCIONARIO (
    id_funcionario INTEGER PRIMARY KEY,
    nome           TEXT NOT NULL CHECK (length(trim(nome)) > 0),
    login          TEXT NOT NULL COLLATE NOCASE UNIQUE CHECK (length(trim(login)) > 0),
    senha          TEXT NOT NULL CHECK (length(senha) > 0),
    ativo          INTEGER NOT NULL DEFAULT 1 CHECK (ativo IN (0, 1))
);

CREATE TABLE IF NOT EXISTS EMPRESTIMO (
    id_emprestimo    INTEGER PRIMARY KEY,
    id_livro         INTEGER NOT NULL,
    id_leitor        INTEGER NOT NULL,
    id_funcionario   INTEGER NOT NULL,
    data_emprestimo  TEXT NOT NULL CHECK (
        length(data_emprestimo) = 10 AND date(data_emprestimo) IS NOT NULL
        AND strftime('%Y-%m-%d', data_emprestimo) = data_emprestimo
    ),
    data_prevista    TEXT NOT NULL CHECK (
        length(data_prevista) = 10 AND date(data_prevista) IS NOT NULL
        AND strftime('%Y-%m-%d', data_prevista) = data_prevista
    ),
    data_devolucao   TEXT CHECK (
        data_devolucao IS NULL OR
        (length(data_devolucao) = 10 AND date(data_devolucao) IS NOT NULL
         AND strftime('%Y-%m-%d', data_devolucao) = data_devolucao)
    ),
    CHECK (data_prevista = date(data_emprestimo, '+7 days')),
    CHECK (data_devolucao IS NULL OR data_devolucao >= data_emprestimo),
    FOREIGN KEY (id_livro) REFERENCES LIVRO(id_livro) ON UPDATE CASCADE ON DELETE RESTRICT,
    FOREIGN KEY (id_leitor) REFERENCES LEITOR(id_leitor) ON UPDATE CASCADE ON DELETE RESTRICT,
    FOREIGN KEY (id_funcionario) REFERENCES FUNCIONARIO(id_funcionario) ON UPDATE CASCADE ON DELETE RESTRICT
);

-- O cadastro representa uma unidade física por livro: impede dois empréstimos abertos da mesma obra.
CREATE UNIQUE INDEX IF NOT EXISTS UX_EMPRESTIMO_LIVRO_ABERTO
    ON EMPRESTIMO(id_livro) WHERE data_devolucao IS NULL;
CREATE INDEX IF NOT EXISTS IX_EMPRESTIMO_LEITOR ON EMPRESTIMO(id_leitor);
CREATE INDEX IF NOT EXISTS IX_EMPRESTIMO_DATA_PREVISTA ON EMPRESTIMO(data_prevista);

-- MULTA guarda os dias consolidados na devolução. O valor é calculado a R$ 0,50 por dia.
-- Multas de empréstimos ainda abertos são calculadas nas consultas, usando a data de referência.
CREATE TABLE IF NOT EXISTS MULTA (
    id_multa       INTEGER PRIMARY KEY,
    id_emprestimo  INTEGER NOT NULL UNIQUE,
    dias_atraso    INTEGER NOT NULL CHECK (dias_atraso > 0),
    situacao       TEXT NOT NULL DEFAULT 'PENDENTE' CHECK (situacao IN ('PENDENTE', 'PAGA')),
    FOREIGN KEY (id_emprestimo) REFERENCES EMPRESTIMO(id_emprestimo) ON UPDATE CASCADE ON DELETE RESTRICT
);

-- Livros, autores e leitores inventados. A disponibilidade é derivada da existência de um empréstimo sem devolução.
INSERT OR IGNORE INTO LIVRO (id_livro, titulo, isbn, categoria, ano_publicacao) VALUES
(1,  'O farol de papel',       '978-1',  'Literatura', 1943),
(2,  'A casa sem relogio',             '978-2',  'Romance',    1899),
(3,  'Vento no quintal',        '978-3',  'Romance',    1937),
(4,  'Diario de uma ponte',        '978-4',  'Biografia',  1960),
(5,  'O mapa dobrado',              '978-5',  'Romance',    1938),
(6,  'Rua das Sete Janelas',                '978-6',  'Romance',    1890),
(7,  'Cartas ao inverno',        '978-7',  'Literatura', 1881),
(8,  'A ilha de vidro',                  '978-8',  'Literatura', 1865),
(9,  'O ultimo bonde azul',        '978-9',  'Romance',    1977),
(10, 'Trilhas do cerrado',    '978-10', 'Romance',    1956);

INSERT OR IGNORE INTO AUTOR (id_autor, nome) VALUES
(1, 'Otavio Autor'), (2, 'Ana Tradutora'),
(3, 'Livia Autora'), (4, 'Heitor Autor'),
(5, 'Elisa Autora'), (6, 'Caio Autor'),
(7, 'Nadia Autora'), (8, 'Ivo Autor'),
(9, 'Sara Autora'), (10, 'Raul Autor');

INSERT OR IGNORE INTO LIVRO_AUTOR (id_livro, id_autor, ordem) VALUES
(1,1,1), (1,2,2), (2,3,1), (3,4,1), (4,5,1), (5,6,1),
(6,7,1), (7,3,1), (8,8,1), (9,9,1), (10,10,1);

INSERT OR IGNORE INTO LEITOR (id_leitor, nome, turma, email) VALUES
(1,  'Alice Leitora',    '2A', 'alice@example.com'),
(2,  'Bruno Leitor',      '2B', 'bruno@example.com'),
(3,  'Clara Leitora',     '1A', 'clara@example.com'),
(4,  'Davi Leitor',    '3A', 'davi@example.com'),
(5,  'Eva Leitora',  '1B', 'eva@example.com'),
(6,  'Fabio Leitor',  '2A', 'fabio@example.com'),
(7,  'Gisele Leitora',    '3B', 'gisele@example.com'),
(8,  'Hugo Leitor',   '1C', 'hugo@example.com'),
(9,  'Iris Leitora',   '2C', 'iris@example.com'),
(10, 'Joel Leitor', '3C', 'joel@example.com');

-- Credencial didática para ambiente local de teste; não usar senha simples em produção.
INSERT OR IGNORE INTO FUNCIONARIO (id_funcionario, nome, login, senha)
VALUES (1, 'Administrador da biblioteca', 'admin', 'admin123');

INSERT OR IGNORE INTO EMPRESTIMO
(id_emprestimo, id_livro, id_leitor, id_funcionario, data_emprestimo, data_prevista, data_devolucao) VALUES
(1,  1,  1, 1, '2026-10-01', '2026-10-08', '2026-10-10'),
(2,  1,  2, 1, '2026-10-12', '2026-10-19', '2026-10-25'),
(3,  2,  3, 1, '2026-10-01', '2026-10-08', '2026-10-20'),
(4,  2,  3, 1, '2026-10-21', '2026-10-28', NULL),
(5,  3,  4, 1, '2026-11-05', '2026-11-12', NULL),
(6,  4,  5, 1, '2026-10-10', '2026-10-17', '2026-10-17'),
(7,  4,  6, 1, '2026-11-01', '2026-11-08', NULL),
(8,  5,  7, 1, '2026-10-01', '2026-10-08', '2026-10-08'),
(9,  6,  8, 1, '2026-10-15', '2026-10-22', '2026-10-30'),
(10, 7,  9, 1, '2026-10-20', '2026-10-27', NULL),
(11, 8, 10, 1, '2026-10-25', '2026-11-01', '2026-11-05'),
(12, 9,  1, 1, '2026-11-01', '2026-11-08', NULL),
(13, 10, 1, 1, '2026-11-02', '2026-11-09', NULL),
(14, 1,  2, 1, '2026-11-03', '2026-11-10', NULL),
(15, 6,  3, 1, '2026-11-01', '2026-11-08', '2026-11-08');

-- Multas consolidadas de empréstimos devolvidos (R$ 0,50 por dia).
INSERT OR IGNORE INTO MULTA (id_multa, id_emprestimo, dias_atraso, situacao) VALUES
(1, 1,  2, 'PENDENTE'),
(2, 2,  6, 'PENDENTE'),
(3, 3, 12, 'PENDENTE'),
(4, 9,  8, 'PENDENTE'),
(5, 11, 4, 'PENDENTE');

-- Exemplos de UPDATE e DELETE. SAVEPOINT/ROLLBACK preserva a base de demonstração.
SAVEPOINT EXEMPLOS_MANIPULACAO;
UPDATE LEITOR SET turma = '2A-TESTE' WHERE id_leitor = 10;
INSERT INTO LEITOR (id_leitor, nome, turma, email) VALUES
(99, 'Leitor temporario', 'TESTE', 'temporario@example.com');
DELETE FROM LEITOR WHERE id_leitor = 99;
ROLLBACK TO EXEMPLOS_MANIPULACAO;
RELEASE EXEMPLOS_MANIPULACAO;

-- CONSULTA 1: livros disponíveis (data de disponibilidade derivada de empréstimo aberto).
SELECT l.id_livro, l.titulo, l.categoria
FROM LIVRO AS l
WHERE l.ativo = 1
  AND NOT EXISTS (
      SELECT 1 FROM EMPRESTIMO AS e
      WHERE e.id_livro = l.id_livro AND e.data_devolucao IS NULL
  )
ORDER BY l.id_livro;

-- CONSULTA 2: empréstimos em aberto.
SELECT e.id_emprestimo, l.titulo, r.nome AS leitor,
       e.data_emprestimo, e.data_prevista
FROM EMPRESTIMO AS e
JOIN LIVRO AS l ON l.id_livro = e.id_livro
JOIN LEITOR AS r ON r.id_leitor = e.id_leitor
WHERE e.data_devolucao IS NULL
ORDER BY e.id_emprestimo;

-- CONSULTA 3: empréstimos atrasados, dias e multa corrente em 09/11/2026.
WITH referencia(hoje) AS (VALUES ('2026-11-09'))
SELECT e.id_emprestimo, l.titulo, r.nome AS leitor, e.data_prevista,
       CAST(julianday(ref.hoje) - julianday(e.data_prevista) AS INTEGER) AS dias_atraso,
       ROUND(CAST(julianday(ref.hoje) - julianday(e.data_prevista) AS INTEGER) * 0.50, 2) AS multa_reais
FROM EMPRESTIMO AS e
JOIN LIVRO AS l ON l.id_livro = e.id_livro
JOIN LEITOR AS r ON r.id_leitor = e.id_leitor
CROSS JOIN referencia AS ref
WHERE e.data_devolucao IS NULL AND e.data_prevista < ref.hoje
ORDER BY e.id_emprestimo;

-- CONSULTA 4: livros mais emprestados.
SELECT l.id_livro, l.titulo, COUNT(e.id_emprestimo) AS quantidade_emprestimos
FROM LIVRO AS l
LEFT JOIN EMPRESTIMO AS e ON e.id_livro = l.id_livro
WHERE l.ativo = 1
GROUP BY l.id_livro, l.titulo
ORDER BY quantidade_emprestimos DESC, l.titulo;

-- CONSULTA 5: total de multas consolidadas + multas correntes em aberto em 09/11/2026.
WITH referencia(hoje) AS (VALUES ('2026-11-09')),
multas_fechadas AS (
    SELECT COALESCE(SUM(m.dias_atraso * 50), 0) AS centavos
    FROM MULTA AS m
), multas_abertas AS (
    SELECT COALESCE(SUM(
        CASE WHEN e.data_devolucao IS NULL AND e.data_prevista < ref.hoje
             THEN CAST(julianday(ref.hoje) - julianday(e.data_prevista) AS INTEGER) * 50
             ELSE 0 END
    ), 0) AS centavos
    FROM EMPRESTIMO AS e CROSS JOIN referencia AS ref
)
SELECT ROUND((mf.centavos + ma.centavos) / 100.0, 2) AS total_multas_reais
FROM multas_fechadas AS mf CROSS JOIN multas_abertas AS ma;

-- CONSULTA 6: JOIN que reúne todos os autores de cada livro.
SELECT l.id_livro, l.titulo, GROUP_CONCAT(a.nome, '; ') AS autores
FROM LIVRO AS l
JOIN LIVRO_AUTOR AS la ON la.id_livro = l.id_livro
JOIN AUTOR AS a ON a.id_autor = la.id_autor
GROUP BY l.id_livro, l.titulo
ORDER BY l.id_livro;
