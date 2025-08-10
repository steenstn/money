#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "helper.c"
#include "transactions.c"

void assertTrue(char *message, bool expected) {
  if (!expected) {
    printf("%s", message);
    exit(1);
  }
}

void test_remove_whitespace() {
  char *input = " wee woo ";
  char *expected = "weewoo";
  char output[10];

  remove_whitespaces(output, input);
  assertTrue("removing whitespaces failed\n", strcmp(output, expected) == 0);

  remove_whitespaces(output, "");
  assertTrue("removing whitespaces failed\n", strcmp(output, "") == 0);
}

void test_parse_line() {
  Transaction result = parse_line(
      "2025-07-24;Ica Kvantum Sickla ;Reserverat belopp;-816,36 kr;\n");
  assertTrue("Wrong date", strcmp(result.date, "2025-07-24") == 0);
  assertTrue("Wrong description",
             strcmp(result.description, "Ica Kvantum Sickla ") == 0);
  assertTrue("Wrong type", result.type == 1);
  assertTrue("Wrong amount", result.amount == -816);
  assertTrue("Wrong saldo", result.saldo == 0);

  result = parse_line(
      "2025-07-15;Bauhaus Sickla;Korttransaktion;-239,00 kr;-21 039,54 kr");
  assertTrue("Wrong date", strcmp(result.date, "2025-07-15") == 0);
  assertTrue("Wrong description",
             strcmp(result.description, "Bauhaus Sickla") == 0);
  assertTrue("Wrong type", result.type == 1);
  assertTrue("Wrong amount", result.amount == -239);
  assertTrue("Wrong saldo", result.saldo == -21039);
}

int main() {

  test_remove_whitespace();
  test_parse_line();
  printf("All tests succeeded\n");
  return 0;
}
