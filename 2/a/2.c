#include <stdio.h>
#include <stdint.h>
#include <string.h>



// roygbv
// thinking a statemachine.


// perhaps a graph would be best. 
// cost of edge from (o - r) = 5 is the distance traveled. 
// saved as an edge matrix. 


//c++ template meta programming would be nice here. 
uint32_t weights[6][6] = {
  [0][0] = 6,
  [1][1] = 6,
  [2][2] = 6,
  [3][3] = 6,
  [4][4] = 6,
  [5][5] = 6,

  [0][1] = 1,
  [1][2] = 1,
  [2][3] = 1,
  [3][4] = 1,
  [4][5] = 1,
  [5][0] = 1,

  [0][2] = 2,
  [1][3] = 2,
  [2][4] = 2,
  [3][5] = 2,
  [4][0] = 2,
  [5][1] = 2,

  [0][3] = 3,
  [1][4] = 3,
  [2][5] = 3,
  [3][0] = 3,
  [4][1] = 3,
  [5][2] = 3,

  [0][4] = 4,
  [1][5] = 4,
  [2][0] = 4,
  [3][1] = 4,
  [4][2] = 4,
  [5][3] = 4,

  [0][5] = 5,
  [1][0] = 5,
  [2][1] = 5,
  [3][2] = 5,
  [4][3] = 5,
  [5][4] = 5
};

// roygbv
uint32_t fromChar(char a) {
  switch (a) {
    case 'r':
      return 0;
    case 'o':
      return 1;
    case 'y':
      return 2;
    case 'g':
      return 3;
    case 'b':
      return 4;
    case 'v':
      return 5;
    default:
      return 0; //maybe error here, send uint max or something. 
  }
}


int main() {
  char input[2000];
  
  fgets(input, sizeof input, stdin);                              
  uint32_t length = strcspn(input, "\n"); 

  char current = 'r';
  uint32_t distance = 0;
  for (uint32_t i = 0; i < length; ++i) {

    
    uint32_t delta = weights[fromChar(current)][fromChar(input[i])];
    printf("robot travels distance %d from %c to next %c waypoint.\n", delta, current, input[i]);
    distance += delta;
    current = input[i];
  }

  printf("distance: %d\n", distance); 

  return 0;
}
