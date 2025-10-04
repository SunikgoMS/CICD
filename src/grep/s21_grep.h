#ifndef SRC_CAT_S21_GREP_H_
#define SRC_CAT_S21_GREP_H_

#include <regex.h>
#include <stdio.h>

typedef struct {
  int e, i, v, c, l, n, h, s, f, o;
} options;

typedef struct {
  char *buffer;
  int buffer_size;
} templates;

int parse_arguments(int argc, char **argv, templates *templates,
                    options *options);
int template(char *string, templates *templates, options options);
int reg_expression_from_file(char *filename, templates *templates,
                             options options);
void print_file(options options, char *filename, regex_t *reg);
void templates_match(options options, regex_t *reg, char *line, char *filename,
                     int line_count);

#endif