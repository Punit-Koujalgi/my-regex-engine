#include "include/quantifier.hpp"
#include "include/alternation.hpp"
#include "include/capture.hpp"
#include <iostream>
#include <map>
#include <string>

std::map<Type, std::string> quantifierSymbols = {
	{STAR, "*"}, {PLUS, "+"}, {QUESTION, "?"}, {COUNT, "Count"}};

QuantifierMatcher::QuantifierMatcher(std::shared_ptr<Matcher> base_, Type type_,
									 int range_min_, int range_max_)
	: base(base_), Qtype(type_), min_count(range_min_), max_count(range_max_) {}

bool QuantifierMatcher::match(char c) { return base->match(c); }

bool QuantifierMatcher::match_sequence(const std::string &input, size_t pos)
{
  size_t temp_pos = pos;
  size_t count = 0;
  switch (Qtype)
  {
  case STAR:
  { // 0 or more
	while (temp_pos < input.size() && base->match(input[temp_pos]))
	{
	  temp_pos++;
	  count++;
	}
	break;
  }

  case PLUS:
  { // 1 or more
	if (temp_pos >= input.size() || !base->match(input[temp_pos]))
	{
	  last_match_count = 0;
	  return false;
	}
	temp_pos++;
	// std::cerr << "Plus count: " << temp_pos << std::endl;
	count = 1;
	while (temp_pos < input.size() && base->match(input[temp_pos]))
	{
	  temp_pos++;
	  count++;
	  // std::cerr << "Plus count: " << temp_pos << std::endl;
	}
	break;
  }

  case QUESTION:
  { // 0 or 1
	if (temp_pos < input.size() && base->match(input[temp_pos]))
	{
	  temp_pos++;
	  count = 1;
	}
	break;
  }

  case COUNT:
  {
	while (temp_pos < input.size() && base->match_sequence(input, temp_pos))
	{
	  if (auto *alt = dynamic_cast<AlternationMatcher *>(base.get()))
	  {
		temp_pos = alt->lastpos;
	  }
	  else if (auto *capt = dynamic_cast<CaptureMatcher *>(base.get()))
	  {
		/* std::cerr << "Capture matcher in Count quantifier: "
				  << capt->last_matched_pos << std::endl; */
		temp_pos = capt->last_matched_pos;
	  }
	  else
	  {
		temp_pos++;
	  }
	  // std::cerr << "temp_pos: " << temp_pos << std::endl;
	  count++;
	  if (count == max_count)
	  {
		/* std::cerr << "Equal count: " << count << " max count: " << max_count
				  << std::endl; */
		break;
	  }
	}
	if (count != max_count)
	  return false;
	break;
  }

  case MIN_COUNT:
  {
	while (temp_pos < input.size() && base->match_sequence(input, temp_pos))
	{
	  if (auto *alt = dynamic_cast<AlternationMatcher *>(base.get()))
	  {
		temp_pos = alt->lastpos;
	  }
	  else if (auto *capt = dynamic_cast<CaptureMatcher *>(base.get()))
	  {
		/* std::cerr << "Capture matcher in Count quantifier: "
				  << capt->last_matched_pos << std::endl; */
		temp_pos = capt->last_matched_pos;
	  }
	  else
	  {
		temp_pos++;
	  }
	  // std::cerr << "temp_pos: " << temp_pos << std::endl;
	  count++;
	}
	if (count < min_count)
	  return false;
	break;
  }
  case RANGE_COUNT:
  {
	while (temp_pos < input.size() && base->match_sequence(input, temp_pos))
	{
	  if (auto *alt = dynamic_cast<AlternationMatcher *>(base.get()))
	  {
		temp_pos = alt->lastpos;
	  }
	  else if (auto *capt = dynamic_cast<CaptureMatcher *>(base.get()))
	  {
		/* std::cerr << "Capture matcher in Count quantifier: "
				  << capt->last_matched_pos << std::endl; */
		temp_pos = capt->last_matched_pos;
	  }
	  else
	  {
		temp_pos++;
	  }
	  // std::cerr << "temp_pos: " << temp_pos << std::endl;
	  count++;
	  if (count == max_count)
	  {
		/* std::cerr << "Equal count: " << count << " max count: " << max_count
				  << std::endl; */
		break;
	  }
	}
	if (count < min_count)
	  return false;
	break;
  }
  }
  //// std::cerr << "count: " << count << " max count: " << max_count << std::endl;
  last_match_count = count;
  return true;
}

void QuantifierMatcher::type()
{
  // std::cerr << "QuantifierMatcher" << std::endl;
  // base->type();
  // std::cerr << "QuantifierMatcher type: " << quantifierSymbols[Qtype]
	//		<< " min: " << min_count << " max: " << max_count << std::endl;
}
