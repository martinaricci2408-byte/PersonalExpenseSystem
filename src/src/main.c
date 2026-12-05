#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

// PersonalExpenseSystem
// Studente: Martina Ricci - Matricola: 0092600178
// Compilazione: gcc src/main.c -o PersonalExpenseSystem -lsqlite3

sqlite3 *db;

void init_db() {
    int rc = sqlite3_open("expenses.db", &db);
    if (rc) {
        printf("Errore apertura DB: %s\n", sqlite3_errmsg(db));
        exit(1);
    }
    char *sql = "CREATE TABLE IF NOT EXISTS expenses ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                "description TEXT NOT NULL,"
                "amount REAL NOT NULL,"
                "category TEXT,"
                "date TEXT);";
    char *err = NULL;
    sqlite3_exec(db, sql, 0, 0, &err);
    if (err) printf("Errore SQL: %s\n", err);
}

void add_expense() {
    char desc[100], cat[50], date[20];
    float amount;
    printf("\n--- Aggiungi Spesa ---\n");
    printf("Descrizione: ");
    getchar();
    fgets(desc, sizeof(desc), stdin);
    desc[strcspn(desc, "\n")] = 0;
    printf("Importo: ");
    scanf("%f", &amount);
    printf("Categoria (Cibo, Trasporti, Casa, Svago, Altro): ");
    getchar();
    fgets(cat, sizeof(cat), stdin);
    cat[strcspn(cat, "\n")] = 0;
    printf("Data (AAAA-MM-GG): ");
    fgets(date, sizeof(date), stdin);
    date[strcspn(date, "\n")] = 0;

    char sql[300];
    sprintf(sql, "INSERT INTO expenses (description, amount, category, date) VALUES ('%s', %f, '%s', '%s');", desc, amount, cat, date);
    char *err = NULL;
    sqlite3_exec(db, sql, 0, 0, &err);
    if (err) printf("Errore: %s\n", err);
    else printf("Spesa salvata!\n");
}

void list_expenses() {
    printf("\n--- Elenco Spese ---\n");
    char *sql = "SELECT id, description, amount, category, date FROM expenses;";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    printf("ID | Descrizione | Importo | Categoria | Data\n");
    printf("--------------------------------------------\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("%d | %s | %.2f | %s | %s\n",
            sqlite3_column_int(stmt, 0),
            sqlite3_column_text(stmt, 1),
            sqlite3_column_double(stmt, 2),
            sqlite3_column_text(stmt, 3),
            sqlite3_column_text(stmt, 4));
    }
    sqlite3_finalize(stmt);
}

void total_by_category() {
    printf("\n--- Totale per Categoria ---\n");
    char *sql = "SELECT category, SUM(amount) FROM expenses GROUP BY category;";
    sqlite3_stmt *stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("%s: %.2f euro\n",
            sqlite3_column_text(stmt, 0),
            sqlite3_column_double(stmt, 1));
    }
    sqlite3_finalize(stmt);
}

void delete_expense() {
    int id;
    printf("\nID da eliminare: ");
    scanf("%d", &id);
    char sql[100];
    sprintf(sql, "DELETE FROM expenses WHERE id=%d;", id);
    sqlite3_exec(db, sql, 0, 0, NULL);
    printf("Spesa eliminata se esisteva.\n");
}

int main() {
    init_db();
    int scelta;
    do {
        printf("\n=== PersonalExpenseSystem ===\n");
        printf("1. Aggiungi spesa\n");
        printf("2. Vedi tutte le spese\n");
        printf("3. Totale per categoria\n");
        printf("4. Elimina spesa\n");
        printf("0. Esci\n");
        printf("Scelta: ");
        scanf("%d", &scelta);
        switch(scelta) {
            case 1: add_expense(); break;
            case 2: list_expenses(); break;
            case 3: total_by_category(); break;
            case 4: delete_expense(); break;
            case 0: printf("Arrivederci!\n"); break;
            default: printf("Scelta non valida.\n");
        }
    } while (scelta != 0);
    sqlite3_close(db);
    return 0;
}
