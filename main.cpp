#include <iostream>
#include <stdio.h>

int main(int argc, char *argv[]) {
  FILE *input_file;
  input_file = fopen(argv[1], "r");
  FILE *output_file;
  output_file = fopen(argv[2], "w+");

  if (!input_file) {
    std::cout << "deu merda ao abrir o arquivo de entrada\n";
    return 1;
  }
  if (!output_file) {
    std::cout << "deu merda ao abrir o arquivo de saida\n";
    return 1;
  }

  int total_code;
  fscanf(input_file, "%d", &total_code);

  int code_size;

  for (int i = 0; i < total_code; i++) {
    fscanf(input_file, "%d", &code_size);
    uint8_t code[code_size];
    for (int j = 0; j < code_size; j++) {
      fscanf(input_file, "%2hhX", &code[j]);
    }

    for (int j = 0; j < code_size; j++) {
      fprintf(output_file, "%2hhX ", code[j]);
    }
    fprintf(output_file, "\n");
  }

  return 0;
}
