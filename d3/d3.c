//pseudocode
//search string (excludeing last place) for highest number for the first 
//search rest of string (BEHIND the index of the first number) for second number
//atoi(tens) * 10 + atoi(ones)
//peaaaak

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "ctype.h"


 typedef struct number{
   int index;
   int value;
 } number;

//ja ja, geklaut
void striptrailspace( char *line ) {
    int i = strlen(line) - 1;
    while ( i > 0 ) {
        if ( isspace(line[i]) ) {
            line[i] = '\0';
        } else {
            break;
        }
        i--;
    }
}

int main(int c, char** v){
  FILE* file = fopen(v[1], "r");
  char line[256];
  int totres = 0;
  while(fgets(line, sizeof(line), file)){
    printf("line!: %s\n", line);
    number highest = {.index = 0, .value = 0};
    striptrailspace(line);
    for(int i = 0; i<(strlen(line)-1); i++){
      int val = (int)line[i]-'0';
      if(val > highest.value){
        highest.value = val;
        highest.index = i;
      }

    }

    //printf("found highest value %d at %d!\n", highest.value, highest.index);
    int lowest = 0;
    for(int i = highest.index+1; i < strlen(line); i++){
      int val = line[i]-'0';
      if(val > lowest) lowest = val;
    }

    int lineres = (highest.value * 10) + lowest;

    printf("\tbatteries found: %d %d (ergo: %d)\n", highest.value, lowest, lineres);

    totres += lineres;
  }
  
  printf("result part 1: %d\n", totres);
}
