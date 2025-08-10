#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Transaction {
  char date[11];
  char description[50];
  int type;
  int amount;
  int saldo;
} Transaction;

typedef struct TransactionList {
  int size;
  int capacity;
  Transaction *transactions;

} TransactionList;

#define MAX_TRANSACTIONS 1000
#define TRANSACTIONS_FILE_NAME "transactions.txt"

Transaction parse_line(char *line) {
  char copied_line[1024];
  strncpy(copied_line, line, sizeof(copied_line) - 1);
  copied_line[1023] = '\0';

  char *token = strtok(copied_line, ";");
  Transaction transaction;
  strncpy(transaction.date, token, sizeof(transaction.date));
  token = strtok(NULL, ";");
  strncpy(transaction.description, token, sizeof(transaction.description));
  token = strtok(NULL, ";");

  transaction.type = 1;
  token = strtok(NULL, ";");
  char trimmed[20];

  remove_whitespaces(trimmed, token);
  transaction.amount = strtol(trimmed, NULL, 10);

  token = strtok(NULL, ";");
  remove_whitespaces(trimmed, token);
  transaction.saldo = strtol(trimmed, NULL, 10);
  return transaction;
}

bool TransactionList_contains(TransactionList *transaction_list,
                              Transaction t) {
  for (long i = 0; i < transaction_list->size; i++) {
    Transaction target_transaction = transaction_list->transactions[i];
    if (target_transaction.amount == t.amount &&
        strcmp(target_transaction.date, t.date) == 0 &&
        strcmp(target_transaction.description, t.description) == 0 &&
        target_transaction.saldo == t.saldo) {
      return true;
    }
  }
  return false;
}
