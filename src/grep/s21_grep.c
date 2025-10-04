#define _GNU_SOURCE
#include "s21_grep.h"

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
  int error = 0;
  templates templates = {};
  options options = {};
  regex_t reg;
  error = parse_arguments(argc, argv, &templates, &options);
  if (argc - optind == 1) {
    options.h = 1;
  }
  if (!error) {
    if (options.i) {
      error = regcomp(&reg, templates.buffer, REG_EXTENDED | REG_ICASE);
    } else {
      error = regcomp(&reg, templates.buffer, REG_EXTENDED);
    }
  }
  if (!error) {
    for (int i = optind; i < argc; i++) {
      print_file(options, argv[i], &reg);
    }
    regfree(&reg);
  }
  if (templates.buffer) {
    free(templates.buffer);
  }
  return error;
}

int parse_arguments(int argc, char **argv, templates *templates,
                    options *options) {
  int option, error = 0;
  while ((option = getopt(argc, argv, "e:ivclnhsf:o")) != -1 && !error) {
    switch (option) {
      case 'e':
        options->e = 1;
        error = template(optarg, templates, *options);
        break;
      case 'i':
        options->i = 1;
        break;
      case 'v':
        options->v = 1;
        break;
      case 'c':
        options->c = 1;
        break;
      case 'l':
        options->l = 1;
        break;
      case 'n':
        options->n = 1;
        break;
      case 'h':
        options->h = 1;
        break;
      case 's':
        options->s = 1;
        break;
      case 'f':
        options->f = 1;
        error = reg_expression_from_file(optarg, templates, *options);
        break;
      case 'o':
        options->o = 1;
        break;
      default:
        break;
    }
  }
  if (!error) {
    if (templates->buffer_size == 0 && argv[optind] != NULL) {
      template(argv[optind], templates, *options);
      optind++;
    }
  }
  if (optind >= argc) {
    error = 1;
    if (!options->s) {
      fprintf(stderr, "s21_grep: Provide filename\n");
    }
  }
  return error;
}

int template(char *string, templates *templates, options options) {
  int error = 0, string_len = 0;

  if (string) {
    string_len = strlen(string);
  }
  if (templates->buffer_size == 0) {
    templates->buffer = malloc((string_len + 3) * sizeof(char));

    if (templates->buffer != NULL) {
      templates->buffer_size = string_len + 3;
      templates->buffer[0] = '\0';
      strcat(templates->buffer, "(");
      strcat(templates->buffer, string);
      strcat(templates->buffer, ")");
    } else {
      error = 1;
      if (!options.s) {
        fprintf(stderr, "Failed to allocate memory\n");
      }
    }
  } else {
    templates->buffer =
        realloc(templates->buffer, templates->buffer_size + string_len + 3);
    if (templates->buffer != NULL) {
      strcat(templates->buffer, "|(");
      strcat(templates->buffer, string);
      strcat(templates->buffer, ")");
    } else {
      error = 1;
      if (!options.s) {
        fprintf(stderr, "Failed to allocate memory\n");
      }
    }
  }
  return error;
}

int reg_expression_from_file(char *filename, templates *templates,
                             options options) {
  int error = 0, read_line = 0;
  char *line = NULL;
  size_t n = 0;
  FILE *file;

  file = fopen(filename, "r");
  if (file != NULL) {
    while ((read_line = getline(&line, &n, file)) != -1) {
      if (line) {
        template(line, templates, options);
      }
    }
    if (line) {
      free(line);
    }
    fclose(file);
  } else {
    error = 1;
    if (!options.s) {
      fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
    }
  }
  return error;
}

void print_file(options options, char *filename, regex_t *reg) {
  char *line = NULL;
  int line_len = 0, line_count = 0, num_matches = 0, result = 0;
  FILE *file = NULL;
  size_t n = 0;

  file = fopen(filename, "r");

  if (file == NULL) {
    if (!options.s) {
      fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
    }
  } else {
    while ((line_len = getline(&line, &n, file)) != -1) {
      result = !regexec(reg, line, 0, NULL, 0);
      line_count++;
      num_matches += (result + options.v) % 2;

      if ((result && !options.v) || (!result && options.v)) {
        if (!options.c && !options.l) {
          if (options.o) {
            templates_match(options, reg, line, filename, line_count);
          } else {
            if (!options.h) {
              printf("%s:", filename);
            }
            if (options.n) {
              printf("%d:", line_count);
            }
            printf("%s", line);
            if (line[line_len - 1] != '\n') {
              printf("\n");
            }
          }
        }
      }
    }
    if (options.l && num_matches > 0) {
      printf("%s\n", filename);
    }
    if (options.c && !options.l) {
      if (!options.h) {
        printf("%s:", filename);
      }
      printf("%d\n", num_matches);
    }
    if (line) {
      free(line);
    }
    fclose(file);
  }
}

void templates_match(options options, regex_t *reg, char *line, char *filename,
                     int line_count) {
  regmatch_t match;
  int offset = 0;

  if (line[strlen(line) - 1] == '\n' && line[strlen(line) - 1] == EOF) {
    line[strlen(line) - 1] = '\0';
  }
  while (1) {
    if ((long unsigned int)offset > strlen(line)) {
      break;
    }
    int result = regexec(reg, line + offset, 1, &match, 0);
    if (result != 0) {
      break;
    }
    if (match.rm_eo != 0) {
      if (options.n) {
        printf("%d:", line_count);
      }
      if (!options.h) {
        printf("%s:", filename);
      }
      for (int i = match.rm_so; i < match.rm_eo; i++) {
        putchar(line[offset + i]);
      }
      putchar('\n');
      offset += match.rm_eo;
    } else {
      offset++;
    }
  }
}