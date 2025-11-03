#ifndef QUANTIFIER_H
#define QUANTIFIER_H

#include "matcher.hpp"
#include <memory>
#include <string>

enum Type { STAR, PLUS, QUESTION, COUNT, MIN_COUNT, RANGE_COUNT };
class QuantifierMatcher : public Matcher {
public:
  Type Qtype;
  int last_match_count;
  int max_count;
  int min_count;
  QuantifierMatcher(std::shared_ptr<Matcher> base, Type type, int count_, int range_max_);

  bool match(char c) override; // not used directly
  bool match_sequence(const std::string &input, size_t input_pos) override;
  void type() override;

private:
  std::shared_ptr<Matcher> base;
};

#endif
