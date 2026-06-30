#ifndef INCLUDE_LINDENMAYER_PARSER
#define INCLUDE_LINDENMAYER_PARSER

#include <stdio.h> // FILE
#include <stdlib.h> // malloc
#include <string.h> // strlen

typedef struct {
 char axiom;
 size_t n_rules;
 char **rules;
 int *l_rules;
 int deg;
 int n_alpha;
 int n_constants;
 int max_n_rules;
} input; 

extern void allocate_inp(input* inp, int max_l_rules, int max_n_rules) {
   inp->rules = (char**)malloc(max_n_rules * sizeof(char*));
   inp->l_rules = (int*)malloc(max_l_rules * sizeof(char));
   for (int i = 0; i < max_n_rules; i++) {
       inp->rules[i] = (char*) malloc(sizeof(char) * max_l_rules);
   }
   inp->max_n_rules = max_n_rules;
}

extern void deallocate_inp(input* inp) {
    free(inp->l_rules);
    for (int i = 0; i < inp->max_n_rules; i++) {
        free(inp->rules[i]);
    }
    free(inp->rules);
}

extern void readline(FILE *fp, input *inp){
  
  char type;
  int res = fscanf(fp, "%c: ", &type);
  if(res != 1){
      fprintf(stderr, "Error matching rule name from file\n");
  }
  int n;
  switch (type) {
      case 'A':
          fscanf(fp, "%d \n", &n);
          inp->axiom = (n + 'A' - 1);
          break;
      case 'N':
          fscanf(fp, " %zu \n", &(inp->n_rules));
          inp->n_alpha = inp->n_rules;
          for(int i = 0; (size_t)i < inp->n_rules; i++){
             fscanf(fp, " %s\n", inp->rules[i]);
             inp->l_rules[i] = strlen(inp->rules[i]);
          }
          break;
      case 'T':
           fscanf(fp, "%d \n", &(inp->deg));
           break;
      default:
          fprintf(stderr, "Error undefined rule %c\n", type);
          
  }
}

extern void print_input(input* inp){
    printf("axiom: %c \n", inp->axiom);
    printf("n_rules: %zu \n", inp->n_rules);
    for (int i = 0; i < inp->n_rules; i++) {
        printf("\t %s (len = %d)\n", inp->rules[i], inp->l_rules[i]);
    }
    printf("deg: %d\n", inp->deg);
}

#endif
