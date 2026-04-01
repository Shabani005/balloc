#include <stdio.h>
#include "./balloc.h"

#define LEN 20

int main(void){
  int *xs = b_malloc(sizeof(int) * LEN);

  for (size_t i=0; i<LEN; ++i)
    xs[i] = i*i;

  for (size_t i=0; i<LEN; ++i)
    printf("%d\n", xs[i]);

  return 0;
}
