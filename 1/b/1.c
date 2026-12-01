#include <stdio.h>
#include <string.h>
#include <stdint.h>



void solve() {
  char input[1000];
  
  
  uint32_t hash_map[10000] = {0}; 
  
  
  while (1) {
    fgets(input, sizeof input, stdin);
    uint32_t length = strcspn(input, "\n");

    if (length == 0) {
      //EOF
      break;
    }

    uint32_t val = 0; 
    for (uint32_t i = 0; i < length; ++i) {
      val *= 10;
      val += input[i] - '0';
    }

    //printf("%d\n", val);


    hash_map[val] += 1;
    
  }

  //run through hash_map and find 3 least occuring ids occurences. 
  uint32_t occurences[3] = {1000, 1000, 1000}; //number of occurences 
  uint32_t numbers[3] = {0}; // the actual number itself
  uint32_t current_greatest, current_occurences, temp;
                                      //
  for (uint32_t i = 0; i < 1000; ++i) {
    // printf("%d\n", hash_map[i]); 
    if (hash_map[i] == 0) {
      //this number never occurs
      continue;
    }
    current_greatest = i;
    current_occurences = hash_map[i];
    for (uint32_t j = 0; j < 3; ++j) {
      
      if (current_occurences > occurences[j]){
          continue;
      }
      
      temp = numbers[j];
      numbers[j] = current_greatest;
      current_greatest = temp;

      temp = occurences[j];
      occurences[j] = current_occurences;
      current_occurences = temp;
    }
  }

  for (uint32_t i = 0; i < 3; ++i) {
     printf("%d \n", numbers[i]);
  }
  uint32_t product = 1;
  for (uint32_t i = 0; i < 3; ++i) {
    product *= numbers[i];
  }
  printf("%d\n", product);

}

int main() {

  solve();  
   
  return 0;
}
