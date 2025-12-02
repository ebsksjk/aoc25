#include "stdio.h"

#define MAX 99
#define MIN 0

void turnr(int* val, int am){
  if(*val + am > 99){
    *val = am - (99 - val);
  }else{
    *val += am;
  }
}

void turnl(int* val, int am){
  if(*val - am < 0){
    *val = (99 - (am-*val));
  }else{
    *val -= am;
  }
}


int main(int argc, char** argv){
  int curN = 50;
  int nN = 0;
  
  char const* filen = argv[1];
  FILE* file = fopen(filen, "r");
  char line[256];

  while(fgets(line, sizeof(line), file)){
    printf("%s\n", line);
  }

  fclose(file);


}


