#include "include/regex.hpp"
#include "include/alternation.hpp"
#include "include/backref.hpp"
#include "include/capture.hpp"
#include "include/captureContext.hpp"
#include "include/char.hpp"
#include "include/char_group.hpp"
#include "include/digit.hpp"
#include "include/dot.hpp"
#include "include/matcher.hpp"
#include "include/quantifier.hpp"
#include "include/word.hpp"
#include <cstddef>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <vector>

RegexBuilder::RegexBuilder(const std::string &regex_)
		: regex(regex_), start_anchor(false), end_anchor(false), match_end_pos(0) {};

bool RegexBuilder::compile()
{
	// std::cerr << "Pattern: " << regex << std::endl;
	size_t i = 0;

	// Handle start anchor ^
	if (!regex.empty() && regex[i] == '^')
	{
		start_anchor = true;
		i++;
	}

	// Handle end anchor $
	size_t end = regex.size();
	if (end > 0 && regex[end - 1] == '$')
	{
		end_anchor = true;
		end--;
	}

	// Compile the middle part (actual regex)
	for (; i < end; ++i)
	{
		char c = regex[i];
		// std::cerr << "Start: regex[" << i << "]: " << c << std::endl;
		std::shared_ptr<Matcher> m;
		if (c == '\\' && i + 1 < end)
		{
			char next = regex[++i];
			// std::cerr << "regex[" << i << "]: " << next << std::endl;
			if (next == 'd')
			{
				m = std::make_shared<DigitMatcher>();
			}
			else if (next == 'w')
			{
				m = std::make_shared<WordMatcher>();
			}
			else if (next >= '1' && next <= '9')
			{
				int pos = next - '0';
				// std::cerr << "backref: " << pos << std::endl;
				m = std::make_shared<BackRefMatcher>(pos);
			}
			else
			{
				m = std::make_shared<CharMatcher>(next);
			}
		}
		else if (c == '[' && i + 2 < end)
		{
			size_t idx = ++i;
			std::stringstream ss;
			while (i < end && regex[i] != ']')
			{
				ss << regex[i++];
			}
			// std::cerr << "i: " << i << " regex[" << i << "]: " << regex[i]
			//					<< " end: " << end << std::endl;
			if (i < end)
			{
				m = std::make_shared<CharGroupMatcher>(ss.str());
			}
			else
			{
				std::runtime_error("Invalid end of Char group reached!");
			}
		}
		else if (c == '(')
		{
			int c = 0;
			i++;
			int groupId = ++captureCtx.groupCount;
			bool alternation = false;
			std::stringstream ss;
			while (i < end)
			{
				if (regex[i] == '(')
				{
					c += 1;
					// std::cerr << "c++: " << c << std::endl;
				}
				if (regex[i] == ')')
				{
					if (c == 0)
					{
						// std::cerr << "break" << std::endl;
						break;
					}
					c -= 1;
					// std::cerr << "c--: " << c << std::endl;
				}
				if (regex[i] == '|' && c == 0)
				{
					alternation = true;
				}
				ss << regex[i++];
			}

			size_t idx = compiled_patterns.size();
			/* std::cerr << "Start\nidx: " << idx
								<< " compiled_patterns.size(): " << compiled_patterns.size()
								<< std::endl; */
			// std::cerr << "Inner regex: " << ss.str() << "\n";
			std::vector<std::shared_ptr<Matcher>> inner_pattern;
			RegexBuilder innerRegex(ss.str());
			innerRegex.compile();
			if (alternation)
			{
				std::vector<std::vector<std::shared_ptr<Matcher>>> branches;
				std::vector<std::shared_ptr<Matcher>> branch;
				for (auto &innerPattern : innerRegex.get_compiled_patterns())
				{
					auto *q = dynamic_cast<CharMatcher *>(innerPattern.get());
					if (q)
					{
						if (q->ch == '|')
						{
							// std::cerr << "Ignoring | CharMatcher" << std::endl;
							branches.push_back(branch);
							branch.clear();
						}
						else
						{
							branch.push_back(innerPattern);
						}
					}
					else
					{
						branch.push_back(innerPattern);
					}
				}
				branches.push_back(branch);
				// std::cerr << "Branches count: " << branches.size() << std::endl;
				branch.clear();
				m = std::make_shared<AlternationMatcher>(branches);
				inner_pattern.push_back(m);
			}
			else
			{
				inner_pattern = innerRegex.get_compiled_patterns();

				/* std::cerr << "idx: " << idx
									<< " innerRegex.get_compiled_patterns().size(): "
									<< inner_pattern.size()
									<< " compiled_patterns.size(): " << compiled_patterns.size()
									<< std::endl; */
			}
			m = std::make_shared<CaptureMatcher>(inner_pattern, groupId);
			backrefrence.push_back(idx);
		}
		else
		{
			if (c == '.')
			{
				m = std::make_shared<DotMatcher>();
			}
			else
			{
				m = std::make_shared<CharMatcher>(c);
			}
		}

		if (i + 1 < end)
		{
			char next = regex[i + 1];
			if (next == '*')
			{
				compiled_patterns.push_back(
						std::make_shared<QuantifierMatcher>(m, STAR, 0, 0));
				++i;
				continue;
			}
			else if (next == '+')
			{
				compiled_patterns.push_back(
						std::make_shared<QuantifierMatcher>(m, PLUS, 0, 0));
				++i;
				continue;
			}
			else if (next == '?')
			{
				compiled_patterns.push_back(
						std::make_shared<QuantifierMatcher>(m, QUESTION, 0, 0));
				++i;
				continue;
			}
			else if (next == '{')
			{
				++i;
				next = regex[i + 1];
				// std::cerr << "{" << next - '0';
				if (regex[i + 2] == ',')
				{
					i += 2;
					// std::cerr << regex[i + 1] << std::endl;
					if (regex[i + 1] == '}')
					{
						compiled_patterns.push_back(std::make_shared<QuantifierMatcher>(
								m, MIN_COUNT, next - '0', 0));
						i++;
					}
					else
					{
						compiled_patterns.push_back(std::make_shared<QuantifierMatcher>(
								m, RANGE_COUNT, next - '0', regex[i + 1] - '0'));
						i += 2;
					}
				}
				else
				{
					compiled_patterns.push_back(
							std::make_shared<QuantifierMatcher>(m, COUNT, 0, next - '0'));
					i += 2;
				}
				continue;
			}
		}

		compiled_patterns.push_back(m);
	}

	// std::cerr << "Compiled " << compiled_patterns.size() << " matchers"
	//					<< std::endl;
	for (const auto &p : compiled_patterns)
	{
		p->type();
	}
	return true;
}

std::vector<std::shared_ptr<Matcher>> &RegexBuilder::get_compiled_patterns()
{
	return compiled_patterns;
}

bool RegexBuilder::match(const std::string &input)
{
	if (compiled_patterns.empty())
		return false;

	if (start_anchor)
	{
		// Must start at beginning
		return match_at(input, 0);
	}

	for (size_t pos = 0; pos < input.size(); ++pos)
	{
		if (match_at(input, pos))
			return true;
	}

	return areAllRemainingMatchersOptional(0);
}

bool RegexBuilder::match_at(const std::string &input, size_t start_pos)
{
	return match_from(0, start_pos, input);
}

bool RegexBuilder::match_from(size_t idx, size_t input_pos,
															const std::string &input)
{
	// If we've matched all patterns, we're done
	if (idx == compiled_patterns.size())
	{
		if (end_anchor)
		{
			if (input_pos == input.size())
			{
				match_end_pos = input_pos;
				return true;
			}
			return false;
		}
		else
		{
			match_end_pos = input_pos;
			return true;
		}
	}

	/* Stop if we run past the input, we should return false
	   However if rest of the patterns are all STAR or QUESTION we can return true */
	if (input_pos > input.size())
	{
		return areAllRemainingMatchersOptional(idx);
	}

	// Try to match the current pattern
	if (auto *q =
					dynamic_cast<AlternationMatcher *>(compiled_patterns[idx].get()))
	{
		if (!q->match_sequence(input, input_pos))
		{
			return false;
		}
		/* std::cerr << "idx+1: " << idx + 1
							<< " compiled_patterns.size(): " << compiled_patterns.size()
							<< std::endl;
			std::cerr << "q->lastpos: " << q->lastpos
							<< " input.size(): " << input.size() << std::endl; */
		return match_from(idx + 1, q->lastpos, input);
	}
	if (auto *q = dynamic_cast<QuantifierMatcher *>(compiled_patterns[idx].get()))
	{
		size_t original_pos = input_pos;

		if (!q->match_sequence(input, input_pos))
			return false;

		size_t max_count = q->last_match_count;

		// Backtrack from greedy → minimal
		for (size_t consumed = max_count; consumed + 1 > 0; consumed--)
		{
			size_t new_pos = original_pos + consumed;
			if (match_from(idx + 1, new_pos, input))
				return true;
			if (consumed == 0)
				break; // prevent underflow
		}

		return false;
	}

	if (auto *q = dynamic_cast<CaptureMatcher *>(compiled_patterns[idx].get()))
	{
		if (!q->match_sequence(input, input_pos))
		{
			/* std::cerr << "Capture Matcher returned false (input_pos: " << input_pos
								<< ")" << std::endl; */
			return false;
		}
		// std::cerr << "Capture Matcher returned true" << std::endl;
		if (q->quantifier_end)
		{
			for (int consumed = q->quantifier_count; consumed + 1 > 0; consumed--)
			{
				size_t new_pos = q->last_matched_pos - q->quantifier_count + consumed;
				if (match_from(idx + 1, new_pos, input))
					return true;
				if (consumed == 0)
				{
					break;
				}
			}

			return false;
		}
		return match_from(idx + 1, q->last_matched_pos, input);
	}

	if (auto *q = dynamic_cast<BackRefMatcher *>(compiled_patterns[idx].get()))
	{
		if (!q->match_sequence(input, input_pos))
			return false;
		// std::cerr << "BackRef matcher returned true" << std::endl;
		return match_from(
				idx + 1, input_pos + captureCtx.groups[q->captureGrpId].size(), input);
	}

	// Handle a normal matcher
	if (input_pos < input.size() &&
			compiled_patterns[idx]->match(input[input_pos]))
	{
		return match_from(idx + 1, input_pos + 1, input);
	}

	return false;
}

bool RegexBuilder::areAllRemainingMatchersOptional(size_t idx)
{
	bool allAreStartOrQuestionMatchers = true;
	for (int remaining = idx; remaining < compiled_patterns.size(); remaining++)
	{
		auto *q = dynamic_cast<QuantifierMatcher *>(compiled_patterns[remaining].get());
		if (!q || (q && q->Qtype != STAR && q->Qtype != QUESTION))
		{
			allAreStartOrQuestionMatchers = false;
			break;
		}
	}
	return allAreStartOrQuestionMatchers;
}

std::vector<Match> RegexBuilder::find_all_matches(const std::string &input)
{
	std::vector<Match> matches;
	if (compiled_patterns.empty())
		return matches;

	if (start_anchor)
	{
		// Must start at beginning
		Match match = find_match_at(input, 0);
		if (match.start != std::string::npos)
		{
			matches.push_back(match);
		}
		return matches;
	}

	for (size_t pos = 0; pos < input.size(); ++pos)
	{
		Match match = find_match_at(input, pos);
		if (match.start != std::string::npos)
		{
			matches.push_back(match);
			// Skip past this match to avoid overlapping matches
			if (match.end > match.start)
			{
				pos = match.end - 1;
			}
		}
	}

	return matches;
}

Match RegexBuilder::find_match_at(const std::string &input, size_t start_pos)
{
	Match match;
	match.start = std::string::npos;
	match.end = std::string::npos;
	match.text = "";

	if (match_at(input, start_pos))
	{
		match.start = start_pos;
		match.end = match_end_pos;
		match.text = input.substr(start_pos, match_end_pos - start_pos);
	}

	return match;
}
