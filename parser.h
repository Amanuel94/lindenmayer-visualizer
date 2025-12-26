#ifndef INCLUDE_LINDENMAYER_PARSER
#define INCLUDE_LINDENMAYER_PARSER

#include <stdio.h> // FILE

typedef struct input{
 char axiom;
 size_t n_rules;
} Input; 


static void read_line(FILE *fp, Input *inp){
  
  char type;
  fscanf(fp, "%[A-Z]:", &type);
  switch (type) {
    case 'A': int x; fscanf(fp, "%d\n", &x);
              inp->axiom = (char)(x + 'A' - 1); 
              break;
    case 'N': char *y; fscanf(fp, "%s\n", y);
  }
  
}

#endif
