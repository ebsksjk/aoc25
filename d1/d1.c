#include "stdio.h"
#include "stdlib.h"
#define MAX 99
#define MIN 0

int turnr(int* val, int am){
	int ret = 0;
	for(;am > 0; am--){
		if(*val + 1 > MAX){
			*val = 0;
		}else{
			*val = *val + 1;
		}

		if(*val == 0) ret++;

	}

	return ret;
}

int turnl(int* val, int am){
	int ret = 0;
	
	for(; am > 0; am--){
		if(*val - 1 < 0){
			*val = 99;
		}else{
			*val = *val - 1;
		}

		if(*val==0) ret++;
	}

	return ret;
}


int main(int argc, char** argv){
  int curN = 50;
  int nN = 0;
  int p2 = 0;
  int p2diff = 0;
  char const* filen = argv[1];
  FILE* file = fopen(filen, "r");
  char line[256];

  while(fgets(line, sizeof(line), file)){
    //printf("%s", line);
    char dir = line[0];
    char* cam = &line[1];
    int am = atoi(cam);
    int tmp = curN;
    printf(" -\t%c%d\n", dir, am);

    switch(dir){
	case 'L':
		p2diff += turnl(&curN, am);
		break;
	case 'R':
		p2diff = turnr(&curN, am);
		break;
    }
    printf("%d -> %c%d: %d (hit 0 %d times)\n", tmp, dir, am, curN, p2diff);
    if(curN == 0){
	    nN++;
	    printf("!!!!!!!!!!!!!!0!!!!!!!!!!!!!!!!!\n");
    }
    p2 += p2diff;
    p2diff = 0;
  }

  printf("part 1: %d\tpart 2: %d\n", nN, p2);
  fclose(file);


}


