#ifndef REGEX_HPP
#define REGEX_HPP

#include "matcher.hpp"
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

struct Match {
  size_t start;
  size_t end;
  std::string text;
};

class RegexBuilder {
private:
  std::vector<std::shared_ptr<Matcher>> compiled_patterns;
  const std::string regex;
  bool start_anchor;
  bool end_anchor;
  std::vector<size_t> backrefrence;
  size_t match_end_pos;

  bool areAllRemainingMatchersOptional(size_t idx);
public:
  RegexBuilder(const std::string &regex_);
  bool compile();
  bool match(const std::string &input_line);
  bool match_at(const std::string &input, size_t start_pos);
  bool match_from(size_t idx, size_t input_pos, const std::string &input);
  std::vector<std::shared_ptr<Matcher>>& get_compiled_patterns();
  std::vector<Match> find_all_matches(const std::string &input);
  Match find_match_at(const std::string &input, size_t start_pos);
};
#endif