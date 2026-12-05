-- PersonalExpenseSystem - Database
-- Studente: Martina Ricci - Matricola: 0092600178

CREATE TABLE IF NOT EXISTS expenses (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    description TEXT NOT NULL,
    amount REAL NOT NULL,
    category TEXT,
    date TEXT
);

CREATE TABLE IF NOT EXISTS categories (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL UNIQUE
);

INSERT INTO categories (name) VALUES ('Cibo');
INSERT INTO categories (name) VALUES ('Trasporti');
INSERT INTO categories (name) VALUES ('Casa');
INSERT INTO categories (name) VALUES ('Svago');
INSERT INTO categories (name) VALUES ('Altro');

INSERT INTO expenses (description, amount, category, date) VALUES ('Spesa supermercato', 45.50, 'Cibo', '2026-12-01');
INSERT INTO expenses (description, amount, category, date) VALUES ('Benzina', 30.00, 'Trasporti', '2026-12-02');
INSERT INTO expenses (description, amount, category, date) VALUES ('Cinema', 12.00, 'Svago', '2026-12-03');
