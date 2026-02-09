#include "include/char.hpp"
#include <iostream>

CharMatcher::CharMatcher(char c) : ch{c} {}

bool CharMatcher::match(char c) {
  // // std::cerr << "CharMatcher: '" << c << "' " << ch << std::endl;
  return ch == c;
}

bool CharMatcher::match_sequence(const std::string &input, size_t input_pos){
  return match(input[input_pos]);
}

void CharMatcher::type(){
  // // std::cerr<< "CharMatcher: "<< ch <<std::endl;
}