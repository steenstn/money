#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "helper.c"
#include "transactions.c"

void load_transactions(TransactionList *transaction_list_out);
void save_transactions(const TransactionList *transaction_list);
void import_file(const char *file_name, TransactionList *transaction_list);

int main(int argc, char *argv[]) {
  Transaction transactions[MAX_TRANSACTIONS];
  TransactionList transaction_list = {
      .capacity = MAX_TRANSACTIONS, .size = 0, .transactions = transactions};
  load_transactions(&transaction_list);

  if (argc > 2) {
    if (strcmp("--import", argv[1]) == 0) {
      printf("Importing %s\n", argv[2]);
      import_file(argv[2], &transaction_list);
      save_transactions(&transaction_list);
    }
  } else {
    for (int i = 0; i < transaction_list.size; i++) {
      Transaction t = transactions[i];
      printf("%s\t%s\t%d\n", t.date, t.description, t.amount);
    }

    printf("Number of transactions: %d\n", transaction_list.size);
  }
  return 0;
}

void load_transactions(TransactionList *transaction_list_out) {
  FILE *file = NULL;
  char *file_name = "transactions.txt";
  file = fopen(file_name, "r");
  if (file == NULL) {
    return;
  }
  char buffer[1024];
  while (fgets(buffer, 1024, file)) {
    Transaction t;
    t = parse_line(buffer);
    transaction_list_out->transactions[transaction_list_out->size++] = t;
  }
  fclose(file);
}

void save_transactions(const TransactionList *transaction_list) {
  FILE *file = NULL;
  file = fopen("transactions.txt", "w");
  if (file == NULL) {
    printf("Failed to save file\n");
    return;
  }
  for (long i = 0; i < transaction_list->size; i++) {
    Transaction t = transaction_list->transactions[i];
    fprintf(file, "%s;%s;%d;%d;%d\n", t.date, t.description, t.type, t.amount,
            t.saldo);
  }
  fclose(file);
}

void import_file(const char *file_name, TransactionList *transaction_list) {
  FILE *file = NULL;
  file = fopen(file_name, "r");
  if (file == NULL) {
    printf("Could not open %s\n", file_name);
    return;
  }

  char buffer[1024];
  fgets(buffer, 1024, file);
  if (strstr(buffer, "Datum;Text;Typ;Belopp;Saldo") == NULL) {
    printf("Invalid start of file: %s\n", buffer);
    fclose(file);
    return;
  }

  int new_transactions = 0;
  while (fgets(buffer, 1024, file)) {
    Transaction t;
    t = parse_line(buffer);
    if (!TransactionList_contains(transaction_list, t)) {
      transaction_list->transactions[transaction_list->size++] = t;
      printf("Imported %s %s %d\n", t.date, t.description, t.amount);
      new_transactions++;
    }
  }
  printf("Imported %d new transactions\n", new_transactions);
  fclose(file);
}
