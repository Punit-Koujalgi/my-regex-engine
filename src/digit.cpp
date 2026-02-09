#include "include/digit.hpp"
#include <iostream>

DigitMatcher::DigitMatcher(){
  // // std::cerr<<"Digit matcher"<<std::endl;
}

bool DigitMatcher::match(char c) {
  // // std::cerr << "Digit matcher: " << c << "\n";
  return (c >= '0' && c <= '9');
}

bool DigitMatcher::match_sequence(const std::string &input, size_t input_pos){
  return match(input[input_pos]);
}

void DigitMatcher::type(){
  // // std::cerr<< "DigitMatcher" <<std::endl;
}
