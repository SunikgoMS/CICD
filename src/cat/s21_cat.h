#ifndef SRC_CAT_S21_CAT_H_
#define SRC_CAT_S21_CAT_H_

#include <getopt.h>
#include <stdio.h>

typedef struct {
  int b, e, n, s, t, v;
} options;

static struct option long_options[] = {{"number-nonblank", 0, NULL, 'b'},
                                       {"number", 0, NULL, 'n'},
                                       {"squeeze-blank", 0, NULL, 's'},
                                       {NULL, 0, NULL, 0}};

int parse_arguments(int argc, char **argv, options *options);
void print_file(char *filename, options options);

#endif