#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "finance.dat"
#define MAX 500

typedef struct {
    int id;
    char type[10];
    char category[30];
    float amount;
    char date[15];
    char note[100];
} Transaction;

Transaction transactions[MAX];
int count = 0;
float monthlyBudget = 0;

void loadData() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp != NULL) {
        count = fread(transactions, sizeof(Transaction), MAX, fp);
        fclose(fp);
    }
}

void saveData() {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) {
        printf("Error saving data!\n");
        return;
    }
    fwrite(transactions, sizeof(Transaction), count, fp);
    fclose(fp);
}

void addTransaction() {
    if (count >= MAX) {
        printf("Storage is full!\n");
        return;
    }

    Transaction t;
    t.id = count == 0 ? 1 : transactions[count - 1].id + 1;

    int choice;
    printf("\n1. Income\n2. Expense\nChoose type: ");
    scanf("%d", &choice);

    if (choice == 1)
        strcpy(t.type, "Income");
    else if (choice == 2)
        strcpy(t.type, "Expense");
    else {
        printf("Invalid choice!\n");
        return;
    }

    printf("Enter category: ");
    scanf(" %29[^\n]", t.category);

    printf("Enter amount: ");
    if (scanf("%f", &t.amount) != 1 || t.amount <= 0) {
        printf("Invalid amount!\n");
        return;
    }

    printf("Enter date (DD-MM-YYYY): ");
    scanf("%14s", t.date);

    printf("Enter note: ");
    scanf(" %99[^\n]", t.note);

    transactions[count++] = t;
    saveData();

    printf("\nTransaction added successfully!\n");
}

void viewTransactions() {
    if (count == 0) {
        printf("\nNo transactions found.\n");
        return;
    }

    printf("\n========== TRANSACTION HISTORY ==========\n");

    for (int i = 0; i < count; i++) {
        printf("\nID       : %d", transactions[i].id);
        printf("\nType     : %s", transactions[i].type);
        printf("\nCategory : %s", transactions[i].category);
        printf("\nAmount   : %.2f", transactions[i].amount);
        printf("\nDate     : %s", transactions[i].date);
        printf("\nNote     : %s\n", transactions[i].note);
    }
}

void searchTransaction() {
    int id, found = 0;

    printf("Enter transaction ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (transactions[i].id == id) {
            printf("\nTransaction Found!\n");
            printf("Type: %s\n", transactions[i].type);
            printf("Category: %s\n", transactions[i].category);
            printf("Amount: %.2f\n", transactions[i].amount);
            printf("Date: %s\n", transactions[i].date);
            printf("Note: %s\n", transactions[i].note);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Transaction not found!\n");
}

void deleteTransaction() {
    int id, found = 0;

    printf("Enter transaction ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (transactions[i].id == id) {
            for (int j = i; j < count - 1; j++)
                transactions[j] = transactions[j + 1];

            count--;
            saveData();
            printf("Transaction deleted successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Transaction not found!\n");
}

void setBudget() {
    printf("Enter monthly budget: ");

    if (scanf("%f", &monthlyBudget) != 1 ||
        monthlyBudget < 0) {
        printf("Invalid budget!\n");
        monthlyBudget = 0;
        return;
    }

    printf("Monthly budget set successfully!\n");
}

void dashboard() {
    float income = 0, expense = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(transactions[i].type, "Income") == 0)
            income += transactions[i].amount;
        else
            expense += transactions[i].amount;
    }

    printf("\n========== FINANCIAL DASHBOARD ==========\n");
    printf("Total Income   : %.2f\n", income);
    printf("Total Expense  : %.2f\n", expense);
    printf("Current Balance: %.2f\n", income - expense);
    printf("Monthly Budget : %.2f\n", monthlyBudget);

    if (monthlyBudget > 0) {
        printf("Budget Remaining: %.2f\n",
               monthlyBudget - expense);

        if (expense > monthlyBudget)
            printf("Warning: Budget exceeded!\n");
    }
}

void categoryReport() {
    char category[30];
    float total = 0;

    printf("Enter category name: ");
    scanf(" %29[^\n]", category);

    for (int i = 0; i < count; i++) {
        if (strcmp(transactions[i].category, category) == 0 &&
            strcmp(transactions[i].type, "Expense") == 0) {
            total += transactions[i].amount;
        }
    }

    printf("\nTotal expense for %s: %.2f\n",
           category, total);
}

void monthlyReport() {
    char month[8];
    float income = 0, expense = 0;

    printf("Enter month (MM-YYYY): ");
    scanf("%7s", month);

    for (int i = 0; i < count; i++) {
        if (strlen(transactions[i].date) >= 10 &&
            strcmp(transactions[i].date + 3, month) == 0) {

            if (strcmp(transactions[i].type, "Income") == 0)
                income += transactions[i].amount;
            else
                expense += transactions[i].amount;
        }
    }

    printf("\n========== MONTHLY REPORT ==========\n");
    printf("Month         : %s\n", month);
    printf("Total Income  : %.2f\n", income);
    printf("Total Expense : %.2f\n", expense);
    printf("Savings       : %.2f\n", income - expense);
}

int main() {
    int choice;

    loadData();

    do {
        printf("\n\n====================================");
        printf("\n       SMART EXPENSE TRACKER");
        printf("\n====================================");
        printf("\n1. Add Transaction");
        printf("\n2. View Transactions");
        printf("\n3. Search Transaction");
        printf("\n4. Delete Transaction");
        printf("\n5. Set Monthly Budget");
        printf("\n6. Financial Dashboard");
        printf("\n7. Category Report");
        printf("\n8. Monthly Report");
        printf("\n9. Exit");
        printf("\n====================================");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        switch (choice) {
            case 1:
                addTransaction();
                break;

            case 2:
                viewTransactions();
                break;

            case 3:
                searchTransaction();
                break;

            case 4:
                deleteTransaction();
                break;

            case 5:
                setBudget();
                break;

            case 6:
                dashboard();
                break;

            case 7:
                categoryReport();
                break;

            case 8:
                monthlyReport();
                break;

            case 9:
                printf("\nThank you for using Smart Expense Tracker!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 9);

    return 0;
}