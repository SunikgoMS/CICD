#include "s21_cat.h"

#include <getopt.h>
#include <stdio.h>

int main(int argc, char **argv) {
  options options = {};
  int error = 0;
  error = parse_arguments(argc, argv, &options);
  if (!error) {
    for (int i = optind; i < argc; i++) {
      print_file(argv[i], options);
    }
  }
  return error;
}

int parse_arguments(int argc, char **argv, options *options) {
  int option, error = 0;
  int option_index = 0;
  while ((option = getopt_long(argc, argv, "benstET", long_options,
                               &option_index)) != -1) {
    switch (option) {
      case 'b':
        (*options).b = 1;
        break;
      case 'e':
        (*options).e = 1;
        (*options).v = 1;
        break;
      case 'n':
        (*options).n = 1;
        break;
      case 's':
        (*options).s = 1;
        break;
      case 't':
        (*options).t = 1;
        (*options).v = 1;
        break;
      case 'E':
        (*options).e = 1;
        break;
      case 'T':
        (*options).t = 1;
        break;
      default:
        break;
    }
  }

  if (optind >= argc) {
    error = 1;
    fprintf(stderr, "Provide filename");
  }
  return error;
}

void print_file(char *filename, options options) {
  int ch, count = 1, blank_line_count = 0, prev_symbol = '\n';
  FILE *file = NULL;

  file = fopen(filename, "r");
  if (file != NULL) {
    while ((ch = fgetc(file)) != EOF) {
      if (options.b) {
        if (prev_symbol == '\n' && ch != '\n') {
          fprintf(stdout, "%6d\t", count);
          count++;
        }
      } else if (options.n) {
        if (prev_symbol == '\n') {
          fprintf(stdout, "%6d\t", count);
          count++;
        }
      }
      if (options.e) {
        if (ch == '\n') {
          fputc('$', stdout);
        }
      }
      if (options.s) {
        if (prev_symbol == '\n' && ch == '\n') {
          blank_line_count++;
          if (blank_line_count > 1) {
            continue;
          }
        } else {
          blank_line_count = 0;
        }
      }
      if (options.t) {
        if (ch == '\t') {
          fputc('^', stdout);
          ch = 'I';
        }
      }
      if (options.v) {
        if ((ch >= 0 && ch < 9) || (ch > 10 && ch < 32)) {
          fputc('^', stdout);
          ch += 64;
        } else if (ch == 127) {
          fputc('^', stdout);
          ch = 63;
        }
      }

      fputc((char)ch, stdout);
      prev_symbol = ch;
    }
    fclose(file);
  } else {
    fprintf(stderr, "s21_cat: %s: No such file or directory\n", filename);
  }
}