//pseudocode
//search string (excludeing last place) for highest number for the first 
//search rest of string (BEHIND the index of the first number) for second number
//atoi(tens) * 10 + atoi(ones)
//peaaaak

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "ctype.h"

typedef struct num{
  int val;
  int idx;
}num;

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

num getHighestSubStr(char* str, int idx, int curin){
  int value = 0;
  int index = 0;
  if(strlen(str)==1){
    num ret = {.val=(int)str[0]-'0', .idx=0};
    return ret;
  }

  printf("starting @ %d\n", curin);
  for(int i = curin; i<strlen(str)-idx;i++){
    int val = (int)str[i]-'0';
    if(val > value){
      value = val;
      index = i;
    }
  }
  
  num ret = {.val=value, .idx=index+1};
  return ret;
}

int main(int c, char** v){
  FILE* file = fopen(v[1], "r");
  char* line = calloc(256, sizeof(char));
  int totres = 0;
  while(fgets(line, 256, file)){
    printf("line!: %s\n", line);
    
    int curin = 0;
    striptrailspace(line);
    for(int i = 0; i<12; i++){
      num hey = getHighestSubStr(line, 12-i, curin);
      curin += hey.idx;
      printf("highest nr. %d: %d (rest: %s)\n", i, hey.val, line);
    }
  }
  
  printf("result part 1: %d\n", totres);
}
