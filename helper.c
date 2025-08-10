void remove_whitespaces(char *trimmed_string, const char *input_string) {
  while (*input_string != '\0') {
    if (*input_string != ' ' && *input_string != '\t') {
      *trimmed_string = *input_string;
      trimmed_string++;
    }
    input_string++;
  }
  *trimmed_string = '\0';
}
