#ifndef INCLUDE_LINDENMAYER_PARSER
#define INCLUDE_LINDENMAYER_PARSER

#include <stdio.h> // FILE
#include <stdlib.h> // malloc
#include <string.h> // strlen

typedef struct {
    char axiom;
    size_t n_rules;
    char **rules;
    size_t *l_rules;
    int deg;
    char *alpha;
    int n_alpha;
    char *constants;
    int n_constants;
    int max_n_rules;
    int max_n_constants;
    
} input; 

extern void allocate_inp(input* inp, int max_l_rules, int max_n_rules, int max_n_constants) {
   inp->rules = (char**)malloc(max_n_rules * sizeof(char*));
   inp->l_rules = (size_t*)malloc(max_l_rules * sizeof(char));
   for (int i = 0; i < max_n_rules; i++) {
       inp->rules[i] = (char*) malloc(sizeof(char) * max_l_rules);
   }
   inp->max_n_rules = max_n_rules;
   inp->alpha = malloc(sizeof(char) * max_n_rules);
   inp->constants = malloc(sizeof(char) * max_n_constants);
   inp->max_n_constants = max_n_constants; 
}

extern void deallocate_inp(input* inp) {
    free(inp->l_rules);
    for (int i = 0; i < inp->max_n_rules; i++) {
        free(inp->rules[i]);
    }
    free(inp->rules);
    free(inp->alpha);
    free(inp->constants);
}


void __compute_n_constants(input *inp){
    int n_constants = 'a';
    for (int i = 0; (size_t)i < inp->n_rules; i++) {
        for (int j = 0; j < inp->l_rules[i]; j++) {
            n_constants = (n_constants < inp->rules[i][j]) ? inp->rules[i][j] : n_constants;
        }
    }
    inp->n_constants = n_constants - 'a' + 1;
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
          for (int i = 0; i < inp->n_alpha; i++) {
              inp->alpha[i] = i + 'A';
          } 
          for(int i = 0; (size_t)i < inp->n_rules; i++){
             fscanf(fp, " %s\n", inp->rules[i]);
             inp->l_rules[i] = strlen(inp->rules[i]);
          }
          
          __compute_n_constants(inp); 
          for (int i = 0; i < inp->n_constants; i++) {
              inp->constants[i] = i + 'a'; 
          } 
          break;
      case 'T':
           fscanf(fp, "%d \n", &(inp->deg));
           break;
      default:
          fprintf(stderr, "Error undefined rule %c\n", type);
  }
}


extern void print_input(input* inp) {
    printf("axiom: %c \n", inp->axiom);
    printf("n_rules: %zu \n", inp->n_rules);
    for (int i = 0; i < inp->n_rules; i++) {
        printf("\t %s (len = %zu)\n", inp->rules[i], inp->l_rules[i]);
    }
    printf("deg: %d\n", inp->deg);
    printf("n_alpha: %d \n", inp->n_alpha);
    for (int i = 0; i < inp->n_alpha; i++) {
        printf(" %c \t", inp->alpha[i]);
    }

    printf("\nn_constants: %d \n", inp->n_constants);
    for (int i = 0; i < inp->n_constants; i++) {
        printf(" %c \t", inp->constants[i]);
    }
}

#endif
