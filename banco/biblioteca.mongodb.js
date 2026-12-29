// Biblioteca Escolar - MongoDB / mongosh
// Dataset idêntico ao usado em biblioteca.sql e dados_exemplo/biblioteca.dat.
// Executar uma vez em banco de demonstração vazio: mongosh <uri> biblioteca.mongodb.js
var banco = db.getSiblingDB("biblioteca_escolar");
var dataReferencia = ISODate("2026-11-09T00:00:00.000Z");
var milissegundosPorDia = 24 * 60 * 60 * 1000;

// 10 autores distintos; os mesmos autores também aparecem embutidos em livros.autores.
banco.autores.insertMany([
  { _id: 1, id_autor: 1, nome: "Otavio Autor" },
  { _id: 2, id_autor: 2, nome: "Ana Tradutora" },
  { _id: 3, id_autor: 3, nome: "Livia Autora" },
  { _id: 4, id_autor: 4, nome: "Heitor Autor" },
  { _id: 5, id_autor: 5, nome: "Elisa Autora" },
  { _id: 6, id_autor: 6, nome: "Caio Autor" },
  { _id: 7, id_autor: 7, nome: "Nadia Autora" },
  { _id: 8, id_autor: 8, nome: "Ivo Autor" },
  { _id: 9, id_autor: 9, nome: "Sara Autora" },
  { _id: 10, id_autor: 10, nome: "Raul Autor" }
]);

banco.livros.insertMany([
  { _id: 1, id_livro: 1, titulo: "O farol de papel", isbn: "978-1", categoria: "Literatura", ano_publicacao: 1943, ativo: true,
    autores: [{ id_autor: 1, nome: "Otavio Autor" }, { id_autor: 2, nome: "Ana Tradutora" }] },
  { _id: 2, id_livro: 2, titulo: "A casa sem relogio", isbn: "978-2", categoria: "Romance", ano_publicacao: 1899, ativo: true,
    autores: [{ id_autor: 3, nome: "Livia Autora" }] },
  { _id: 3, id_livro: 3, titulo: "Vento no quintal", isbn: "978-3", categoria: "Romance", ano_publicacao: 1937, ativo: true,
    autores: [{ id_autor: 4, nome: "Heitor Autor" }] },
  { _id: 4, id_livro: 4, titulo: "Diario de uma ponte", isbn: "978-4", categoria: "Biografia", ano_publicacao: 1960, ativo: true,
    autores: [{ id_autor: 5, nome: "Elisa Autora" }] },
  { _id: 5, id_livro: 5, titulo: "O mapa dobrado", isbn: "978-5", categoria: "Romance", ano_publicacao: 1938, ativo: true,
    autores: [{ id_autor: 6, nome: "Caio Autor" }] },
  { _id: 6, id_livro: 6, titulo: "Rua das Sete Janelas", isbn: "978-6", categoria: "Romance", ano_publicacao: 1890, ativo: true,
    autores: [{ id_autor: 7, nome: "Nadia Autora" }] },
  { _id: 7, id_livro: 7, titulo: "Cartas ao inverno", isbn: "978-7", categoria: "Literatura", ano_publicacao: 1881, ativo: true,
    autores: [{ id_autor: 3, nome: "Livia Autora" }] },
  { _id: 8, id_livro: 8, titulo: "A ilha de vidro", isbn: "978-8", categoria: "Literatura", ano_publicacao: 1865, ativo: true,
    autores: [{ id_autor: 8, nome: "Ivo Autor" }] },
  { _id: 9, id_livro: 9, titulo: "O ultimo bonde azul", isbn: "978-9", categoria: "Romance", ano_publicacao: 1977, ativo: true,
    autores: [{ id_autor: 9, nome: "Sara Autora" }] },
  { _id: 10, id_livro: 10, titulo: "Trilhas do cerrado", isbn: "978-10", categoria: "Romance", ano_publicacao: 1956, ativo: true,
    autores: [{ id_autor: 10, nome: "Raul Autor" }] }
]);

banco.leitores.insertMany([
  { _id: 1, id_leitor: 1, nome: "Alice Leitora", turma: "2A", email: "alice@example.com", ativo: true },
  { _id: 2, id_leitor: 2, nome: "Bruno Leitor", turma: "2B", email: "bruno@example.com", ativo: true },
  { _id: 3, id_leitor: 3, nome: "Clara Leitora", turma: "1A", email: "clara@example.com", ativo: true },
  { _id: 4, id_leitor: 4, nome: "Davi Leitor", turma: "3A", email: "davi@example.com", ativo: true },
  { _id: 5, id_leitor: 5, nome: "Eva Leitora", turma: "1B", email: "eva@example.com", ativo: true },
  { _id: 6, id_leitor: 6, nome: "Fabio Leitor", turma: "2A", email: "fabio@example.com", ativo: true },
  { _id: 7, id_leitor: 7, nome: "Gisele Leitora", turma: "3B", email: "gisele@example.com", ativo: true },
  { _id: 8, id_leitor: 8, nome: "Hugo Leitor", turma: "1C", email: "hugo@example.com", ativo: true },
  { _id: 9, id_leitor: 9, nome: "Iris Leitora", turma: "2C", email: "iris@example.com", ativo: true },
  { _id: 10, id_leitor: 10, nome: "Joel Leitor", turma: "3C", email: "joel@example.com", ativo: true }
]);

// Credencial didática igual ao C/SQL; a senha é apenas para ambiente local de teste.
banco.funcionarios.insertMany([
  { _id: 1, id_funcionario: 1, nome: "Administrador da biblioteca", login: "admin", senha: "admin123", ativo: true }
]);

// Todas as datas estão em UTC à meia-noite. data_devolucao: null significa empréstimo aberto.
banco.emprestimos.insertMany([
  { _id: 1, id_emprestimo: 1, id_livro: 1, id_leitor: 1, id_funcionario: 1, data_emprestimo: ISODate("2026-10-01T00:00:00.000Z"), data_prevista: ISODate("2026-10-08T00:00:00.000Z"), data_devolucao: ISODate("2026-10-10T00:00:00.000Z") },
  { _id: 2, id_emprestimo: 2, id_livro: 1, id_leitor: 2, id_funcionario: 1, data_emprestimo: ISODate("2026-10-12T00:00:00.000Z"), data_prevista: ISODate("2026-10-19T00:00:00.000Z"), data_devolucao: ISODate("2026-10-25T00:00:00.000Z") },
  { _id: 3, id_emprestimo: 3, id_livro: 2, id_leitor: 3, id_funcionario: 1, data_emprestimo: ISODate("2026-10-01T00:00:00.000Z"), data_prevista: ISODate("2026-10-08T00:00:00.000Z"), data_devolucao: ISODate("2026-10-20T00:00:00.000Z") },
  { _id: 4, id_emprestimo: 4, id_livro: 2, id_leitor: 3, id_funcionario: 1, data_emprestimo: ISODate("2026-10-21T00:00:00.000Z"), data_prevista: ISODate("2026-10-28T00:00:00.000Z"), data_devolucao: null },
  { _id: 5, id_emprestimo: 5, id_livro: 3, id_leitor: 4, id_funcionario: 1, data_emprestimo: ISODate("2026-11-05T00:00:00.000Z"), data_prevista: ISODate("2026-11-12T00:00:00.000Z"), data_devolucao: null },
  { _id: 6, id_emprestimo: 6, id_livro: 4, id_leitor: 5, id_funcionario: 1, data_emprestimo: ISODate("2026-10-10T00:00:00.000Z"), data_prevista: ISODate("2026-10-17T00:00:00.000Z"), data_devolucao: ISODate("2026-10-17T00:00:00.000Z") },
  { _id: 7, id_emprestimo: 7, id_livro: 4, id_leitor: 6, id_funcionario: 1, data_emprestimo: ISODate("2026-11-01T00:00:00.000Z"), data_prevista: ISODate("2026-11-08T00:00:00.000Z"), data_devolucao: null },
  { _id: 8, id_emprestimo: 8, id_livro: 5, id_leitor: 7, id_funcionario: 1, data_emprestimo: ISODate("2026-10-01T00:00:00.000Z"), data_prevista: ISODate("2026-10-08T00:00:00.000Z"), data_devolucao: ISODate("2026-10-08T00:00:00.000Z") },
  { _id: 9, id_emprestimo: 9, id_livro: 6, id_leitor: 8, id_funcionario: 1, data_emprestimo: ISODate("2026-10-15T00:00:00.000Z"), data_prevista: ISODate("2026-10-22T00:00:00.000Z"), data_devolucao: ISODate("2026-10-30T00:00:00.000Z") },
  { _id: 10, id_emprestimo: 10, id_livro: 7, id_leitor: 9, id_funcionario: 1, data_emprestimo: ISODate("2026-10-20T00:00:00.000Z"), data_prevista: ISODate("2026-10-27T00:00:00.000Z"), data_devolucao: null },
  { _id: 11, id_emprestimo: 11, id_livro: 8, id_leitor: 10, id_funcionario: 1, data_emprestimo: ISODate("2026-10-25T00:00:00.000Z"), data_prevista: ISODate("2026-11-01T00:00:00.000Z"), data_devolucao: ISODate("2026-11-05T00:00:00.000Z") },
  { _id: 12, id_emprestimo: 12, id_livro: 9, id_leitor: 1, id_funcionario: 1, data_emprestimo: ISODate("2026-11-01T00:00:00.000Z"), data_prevista: ISODate("2026-11-08T00:00:00.000Z"), data_devolucao: null },
  { _id: 13, id_emprestimo: 13, id_livro: 10, id_leitor: 1, id_funcionario: 1, data_emprestimo: ISODate("2026-11-02T00:00:00.000Z"), data_prevista: ISODate("2026-11-09T00:00:00.000Z"), data_devolucao: null },
  { _id: 14, id_emprestimo: 14, id_livro: 1, id_leitor: 2, id_funcionario: 1, data_emprestimo: ISODate("2026-11-03T00:00:00.000Z"), data_prevista: ISODate("2026-11-10T00:00:00.000Z"), data_devolucao: null },
  { _id: 15, id_emprestimo: 15, id_livro: 6, id_leitor: 3, id_funcionario: 1, data_emprestimo: ISODate("2026-11-01T00:00:00.000Z"), data_prevista: ISODate("2026-11-08T00:00:00.000Z"), data_devolucao: ISODate("2026-11-08T00:00:00.000Z") }
]);

// As mesmas cinco linhas da tabela MULTA do SQL: o valor é dias_atraso * R$ 0,50.
banco.multas.insertMany([
  { _id: 1, id_multa: 1, id_emprestimo: 1, dias_atraso: 2, situacao: "PENDENTE" },
  { _id: 2, id_multa: 2, id_emprestimo: 2, dias_atraso: 6, situacao: "PENDENTE" },
  { _id: 3, id_multa: 3, id_emprestimo: 3, dias_atraso: 12, situacao: "PENDENTE" },
  { _id: 4, id_multa: 4, id_emprestimo: 9, dias_atraso: 8, situacao: "PENDENTE" },
  { _id: 5, id_multa: 5, id_emprestimo: 11, dias_atraso: 4, situacao: "PENDENTE" }
]);

banco.emprestimos.createIndex({ id_livro: 1, data_devolucao: 1 });
banco.emprestimos.createIndex({ id_leitor: 1 });
banco.multas.createIndex({ id_emprestimo: 1 }, { unique: true });

// CONSULTA 1 / SQL 1: livros disponíveis; disponibilidade é derivada de não haver empréstimo aberto.
print("CONSULTA 1 - LIVROS DISPONIVEIS");
banco.livros.aggregate([
  { $match: { ativo: true } },
  { $lookup: {
      from: "emprestimos",
      let: { idLivro: "$id_livro" },
      pipeline: [{ $match: { $expr: { $and: [
        { $eq: ["$id_livro", "$$idLivro"] },
        { $eq: ["$data_devolucao", null] }
      ] } } }],
      as: "abertos"
  } },
  { $match: { "abertos.0": { $exists: false } } },
  { $project: { _id: 0, id_livro: 1, titulo: 1, categoria: 1 } },
  { $sort: { id_livro: 1 } }
]).forEach(printjson);

// CONSULTA 2 / SQL 2: empréstimos em aberto.
print("CONSULTA 2 - EMPRESTIMOS EM ABERTO");
banco.emprestimos.aggregate([
  { $match: { data_devolucao: null } },
  { $lookup: { from: "livros", localField: "id_livro", foreignField: "id_livro", as: "livro" } },
  { $unwind: "$livro" },
  { $lookup: { from: "leitores", localField: "id_leitor", foreignField: "id_leitor", as: "leitor" } },
  { $unwind: "$leitor" },
  { $project: { _id: 0, id_emprestimo: 1, titulo: "$livro.titulo", leitor: "$leitor.nome",
      data_emprestimo: 1, data_prevista: 1 } },
  { $sort: { id_emprestimo: 1 } }
]).forEach(printjson);

// CONSULTA 3 / SQL 3: atrasados, dias e multa calculados em relação à data fixa.
print("CONSULTA 3 - EMPRESTIMOS ATRASADOS EM 2026-11-09");
banco.emprestimos.aggregate([
  { $match: { data_devolucao: null, data_prevista: { $lt: dataReferencia } } },
  { $addFields: { dias_atraso: { $toInt: { $divide: [
      { $subtract: [dataReferencia, "$data_prevista"] }, milissegundosPorDia
  ] } } } },
  { $lookup: { from: "livros", localField: "id_livro", foreignField: "id_livro", as: "livro" } },
  { $unwind: "$livro" },
  { $lookup: { from: "leitores", localField: "id_leitor", foreignField: "id_leitor", as: "leitor" } },
  { $unwind: "$leitor" },
  { $project: { _id: 0, id_emprestimo: 1, titulo: "$livro.titulo", leitor: "$leitor.nome",
      data_prevista: 1, dias_atraso: 1, multa_reais: { $multiply: ["$dias_atraso", 0.50] } } },
  { $sort: { id_emprestimo: 1 } }
]).forEach(printjson);

// CONSULTA 4 / SQL 4: quantidade de empréstimos por livro.
print("CONSULTA 4 - LIVROS MAIS EMPRESTADOS");
banco.emprestimos.aggregate([
  { $group: { _id: "$id_livro", quantidade_emprestimos: { $sum: 1 } } },
  { $lookup: { from: "livros", localField: "_id", foreignField: "id_livro", as: "livro" } },
  { $unwind: "$livro" },
  { $project: { _id: 0, id_livro: "$_id", titulo: "$livro.titulo", quantidade_emprestimos: 1 } },
  { $sort: { quantidade_emprestimos: -1, titulo: 1 } }
]).forEach(printjson);

// CONSULTA 5 / SQL 5: multas consolidadas + multas correntes em aberto.
print("CONSULTA 5 - TOTAL DE MULTAS EM 2026-11-09");
banco.emprestimos.aggregate([
  { $lookup: { from: "multas", localField: "id_emprestimo", foreignField: "id_emprestimo", as: "multa_fechada" } },
  { $addFields: {
      dias_correntes: { $cond: [
        { $and: [ { $eq: ["$data_devolucao", null] }, { $lt: ["$data_prevista", dataReferencia] } ] },
        { $toInt: { $divide: [ { $subtract: [dataReferencia, "$data_prevista"] }, milissegundosPorDia ] } },
        0
      ] },
      dias_consolidados: { $ifNull: [ { $arrayElemAt: ["$multa_fechada.dias_atraso", 0] }, 0 ] }
  } },
  { $addFields: { multa_centavos: { $cond: [
      { $ne: ["$data_devolucao", null] },
      { $multiply: ["$dias_consolidados", 50] },
      { $multiply: ["$dias_correntes", 50] }
  ] } } },
  { $group: { _id: null, total_centavos: { $sum: "$multa_centavos" } } },
  { $project: { _id: 0, total_multas_reais: { $divide: ["$total_centavos", 100] } } }
]).forEach(printjson);

// CONSULTA 6 / SQL 6: equivalente ao JOIN livro/autor; autores estão embutidos no documento livro.
print("CONSULTA 6 - LIVROS E AUTORES");
banco.livros.aggregate([
  { $unwind: "$autores" },
  { $sort: { id_livro: 1, "autores.id_autor": 1 } },
  { $group: { _id: "$id_livro", titulo: { $first: "$titulo" }, nomes: { $push: "$autores.nome" } } },
  { $project: { _id: 0, id_livro: "$_id", titulo: 1,
      autores: { $reduce: { input: "$nomes", initialValue: "", in: {
        $concat: ["$$value", { $cond: [ { $eq: ["$$value", ""] }, "", "; " ] }, "$$this"]
      } } } } },
  { $sort: { id_livro: 1 } }
]).forEach(printjson);

// UPDATE e DELETE demonstrativos, com restauração do mesmo documento para manter a base exata.
print("EXEMPLO UPDATE (alteração temporária e restauração)");
banco.livros.updateOne({ _id: 10 }, { $set: { ativo: false } });
banco.livros.updateOne({ _id: 10 }, { $set: { ativo: true } });
print("EXEMPLO DELETE (remove e reinsere o mesmo funcionário de demonstração)");
var funcionarioRestaurado = banco.funcionarios.findOne({ _id: 1 });
banco.funcionarios.deleteOne({ _id: 1 });
banco.funcionarios.insertOne(funcionarioRestaurado);
