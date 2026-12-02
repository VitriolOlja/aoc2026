#include <stdio.h>
#include <stdint.h>
#include <string.h>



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



uint32_t numberOfInstructions[6] = {0};


char letters[6] = {'r', 'o', 'y', 'g', 'b', 'v'};




int main() {
  char input[2000];
  
  fgets(input, sizeof input, stdin);                              
  uint32_t length = strcspn(input, "\n"); 

  uint32_t current = 0;
  uint32_t distance = 0;

  for (uint32_t i = 0; i < length; ++i) {
    numberOfInstructions[fromChar(input[i])] += 1;
  }

  // for (uint32_t i = 0; i < length; ++i) {
  //   printf(" %d ", numberOfInstructions[i]);
  // }
  // printf("\n");


  while(1) {
    // longest distance to travel is always from a color to the next of the same color. 
    // which would be a distance of 6.
    uint8_t found = 0;
    for (uint32_t i = 6; i > 0; --i) {

      uint32_t next = (current + i) % 6;

      if (numberOfInstructions[next] > 0) {
        // printf("robot travels distance %d from %c to next %c waypoint.\n", i, letters[current], letters[next]);
        numberOfInstructions[next] -= 1;
        
        distance += i;

        current = next;

        found = 1;
        break;
      }
    }

    if (!found){
      //no more instructions left.
      break;
    }
  }

  printf("distance: %d\n", distance); 

  return 0;

}
