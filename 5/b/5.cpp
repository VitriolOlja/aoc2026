#include <iostream>
#include <cstdint>
#include <string>
#include <cstring>
#include <regex>
#include <vector>
#include <array>
#include <bitset>
#include <stack> 


//every button is a function from a screen to a screen
//a screen is just an integer. 
// although might be easier to represent as characters? 


const std::regex pattern(R"((\[(\d)\])|(\[\*(\d)\])|(\[/(\d)\])|(\[(\d)->(\d)\])|(\[oct\])|(\[bksp\]))");



int main() {
  char input[100]; // = "Data: [1][*2] and another [5][*9] here.";

  std::cin.getline(input, sizeof(input));
   
  //printf("%s\n", input); 
  
  //parse everything betwee  []
  //
  //
  //std::cout << input << std::endl;
  
  
  const std::vector<std::cmatch> matches(
    std::cregex_iterator{input,input + std::strlen(input), pattern},
    std::cregex_iterator{}
  );
  

  std::vector<std::function<uint32_t(uint32_t)>> functions;

  
  for (const auto& match : matches) {

    if (match[2].matched) {
        // [8]
      std::cout << "[a] " << match[2] << std::endl;
      uint32_t a = static_cast<uint32_t>(std::stoul(match[2]));
      functions.push_back([a](uint32_t x) { return x * 10 + a; }); 
    }
    else if (match[4].matched) {
        // [*8]
      std::cout << "[*a] " << match[4] << std::endl;
      uint32_t a = static_cast<uint32_t>(std::stoul(match[4]));

      functions.push_back([a](uint32_t x) { return x * a; });
    }
    else if (match[6].matched) {
        // [/8]
      std::cout << "[/a] " << match[6] << std::endl;
      uint32_t a = static_cast<uint32_t>(std::stoul(match[6]));

      functions.push_back([a](uint32_t x) { return x / a; });
    }
    else if (match[7].matched) {
        // [8->9]
      std::cout << "[a->b] " << match[8] << " -> " <<  match[9] << std::endl;
      uint32_t a = static_cast<uint32_t>(std::stoul(match[8]));
      uint32_t b = static_cast<uint32_t>(std::stoul(match[9]));

      functions.push_back([a , b](uint32_t x) {
              if (x == 0) {
                if (a == 0) {
                  return b;
                }
                else 
                { 
                  return x;
                }
              }
              uint32_t result = 0;
              uint32_t mult = 1;
              uint32_t temp;
              while(x > 0){
                temp = x % 10;

                if (temp == a) {
                  temp = b;
                }


                result += temp * mult;
                x /= 10;
                mult *= 10;
              }
              return result;
          });
    }
    else if (match[10].matched) {
        // [oct]
        std::cout << "oct" << match[10] << std::endl;

        functions.push_back([](uint32_t x) {
              uint32_t result = 0;
              //repeatedly divide by 8 and add the remainder
              uint32_t mult = 1;
              while (x > 0) {
                result += (x % 8) * mult;
                x /= 8;
                mult *= 10;
              }
              return result;
            });
    }
    else if (match[11].matched) {
        // [bksp]
      std::cout << "bkspc" << match[11] << std::endl;

      functions.push_back([](uint32_t x)  {
            return x /= 10;

          });
    } 
  }
  
  functions.push_back([](uint32_t x) {return x;});




  //we need to dfs and keep a stack of values. 
  // we add to the stack if we havent seen the value before. 
  //

  std::bitset<10000> seen;

  std::stack<uint32_t> vals; 
  vals.push(0);
  seen.set(0);



  while(!vals.empty()) {
    uint32_t value = vals.top();
    vals.pop();
    
    for (std::size_t i = 0; i < functions.size(); i++) {
      uint32_t result = functions[i](value);
      if (result >= 10000) {
        continue;
      }
      if (!seen.test(result)) {
        vals.push(result);
        seen.set(result);
      }
    }

  }

  uint32_t result = 0;

  for (uint32_t i = 0; i < 10000; i++) {
    if (seen.test(i) ) {
      result += i;
    }
  }
  

  
  std::cout << result << std::endl;

  return 0;

}
