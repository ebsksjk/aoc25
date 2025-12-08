#include "stdio.h"
#include "stdlib.h"
#include "string.h"

long counter = 0;

void process(char* seq){
  if(seq[0] == '\n') seq = &seq[1];
  printf("sequence: %s\n", seq);

  char* lower;
  char* upper;

  lower = strsep(&seq, "-");
  upper = strsep(&seq, "-");

  //printf("lower: %s - upper: %s\n", lower, upper);

  long lowi = atol(lower);
  long uppi = atol(upper);
  
  //printf("%s -> %ld; %s -> %ld\n", lower, lowi, upper, uppi);

  for(; lowi <= uppi; lowi++){
    char* current = calloc(strlen(upper), sizeof(char));
    sprintf(current, "%ld", lowi);
    int len = strlen(current);

    if(len % 2 == 0){
      //printf("current: %s\n", current);
      int middle = len/2;
      char* uhalf = &current[middle];
      char* lhalf = calloc(middle+1, sizeof(char));
      memcpy(lhalf, current, middle);
      lhalf[len+1] = '\0';
      if(lhalf[0] == '0') continue;
      //printf("lower: %s, upper: %s\n", lhalf, uhalf);
      if(strcmp(lhalf, uhalf) == 0){
        printf("\t%s(%ld) is invalid!!!\n", current, lowi);
        //printf("%s\n", current);
        counter += lowi;
      }
    }
  }
}

int main(int c, char** v){
  FILE* file = fopen(v[1], "r");
  char * buffer = 0;
  long length;
  char* token;

  if (file) {
    fseek (file, 0, SEEK_END);
    length = ftell (file);
    fseek (file, 0, SEEK_SET);
    buffer = calloc (length, sizeof(char));
    if (buffer)
    {
      fread (buffer, 1, length, file);
    }
    fclose (file);
  }

  while ((token = strsep(&buffer, ","))) process(token);

  printf("total of all invalid ids: %ld\n", counter);
  free(token);
  free(buffer);
}
