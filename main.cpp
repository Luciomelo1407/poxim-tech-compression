#include <iostream>
#include <stdio.h>

int rle(uint8_t *target, uint8_t target_len, uint8_t *compressed) {

  uint8_t caracter = target[0];
  uint8_t counter = 1;
  int cursor = 0;

  for (int i = 1; i < target_len; i++) {
    if (target[i] == caracter) {
      counter++;
    } else {
      compressed[cursor++] = counter;
      compressed[cursor++] = caracter;
      caracter = target[i];
      counter = 1;
    }
  }

  // último grupo
  compressed[cursor++] = counter;
  compressed[cursor++] = caracter;

  return cursor;
}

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
    uint8_t compressed_rle[code_size * 2];
    int rle_compressed_size;
    for (int j = 0; j < code_size; j++) {
      fscanf(input_file, "%2hhX", &code[j]);
    }

    rle_compressed_size = rle(code, code_size, compressed_rle);

    for (int j = 0; j < rle_compressed_size; j++) {
      printf("%02X", compressed_rle[j]);
    }

    for (int j = 0; j < code_size; j++) {
      fprintf(output_file, "%2hhX ", code[j]);
    }
    fprintf(output_file, "\n");
    printf("\n");
  }

  return 0;
}
