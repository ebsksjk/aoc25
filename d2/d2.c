#include "stdio.h"
#include "stdlib.h"
#include "string.h"

int counter = 0;

void process(char* seq){
  if(seq[0] == '\n') seq = &seq[1];
  printf("sequence: %s\n", seq);

  char* lower;
  char* upper;

  lower = strsep(&seq, "-");
  upper = strsep(&seq, "-");

  //printf("lower: %s - upper: %s\n", lower, upper);

  int lowi = atoi(lower);
  int uppi = atoi(upper);

  for(; lowi <= uppi; lowi++){
    char* current = calloc(strlen(upper), sizeof(char));
    sprintf(current, "%d", lowi);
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
        printf("\t%s(%d) is invalid!!!\n", current, lowi);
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

  printf("total of all invalid ids: %d\n", counter);
  free(token);
  free(buffer);
}
