#include "include/regex.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct MatchResult {
	std::string matched_text;
	size_t start_pos;
	size_t end_pos;
	std::string filename;
	std::string line;
};

std::vector<MatchResult> find_all_matches(const std::string &input_line, const std::string &pattern, const std::string &filename = "")
{
	std::vector<MatchResult> results;
	RegexBuilder regex(pattern);
	if (!regex.compile())
		throw std::runtime_error("Error while parsing pattern");

	auto matches = regex.find_all_matches(input_line);
	for (const auto &match : matches)
	{
		MatchResult result;
		result.matched_text = match.text;
		result.start_pos = match.start;
		result.end_pos = match.end;
		result.filename = filename;
		result.line = input_line;
		results.push_back(result);
	}
	return results;
}

void write_results_to_file(const std::vector<MatchResult> &all_results)
{
	std::ofstream result_file("result.txt");
	if (!result_file.is_open())
	{
		std::cerr << "Could not open result.txt for writing" << std::endl;
		return;
	}
	
	for (const auto &result : all_results)
	{
		if (!result.filename.empty())
		{
			result_file << result.filename << ":" << result.matched_text << std::endl;
		}
		else
		{
			result_file << result.matched_text << std::endl;
		}
	}
	result_file.close();
}

int main(int argc, char *argv[])
{
	// Flush after every std::cout / std::cerr
	std::cout << std::unitbuf;
	std::cerr << std::unitbuf;

	if (argc < 3)
	{
		std::cerr << "Expected two or three arguments" << std::endl;
		return 1;
	}

	std::string flag = argv[1];
	std::string pattern = argv[2];

	if (flag != "-E" && flag != "-r")
	{
		std::cerr << "Expected first argument to be '-E' or '-r'" << std::endl;
		return 1;
	}

	std::vector<MatchResult> all_results;

	if (flag == "-E")
	{
		std::string input_line;
		if (argc > 4)
		{
			// Multiple files
			for (int i = 3; i < argc; i++)
			{
				std::string filename = argv[i];
				std::ifstream file(filename);
				if (!file.is_open())
				{
					std::cerr << "Could not open file:" << filename << std::endl;
					return 1;
				}
				while (std::getline(file, input_line))
				{
					try
					{
						auto matches = find_all_matches(input_line, pattern, filename);
						all_results.insert(all_results.end(), matches.begin(), matches.end());
					}
					catch (const std::runtime_error &e)
					{
						std::cerr << e.what() << std::endl;
						return 1;
					}
				}
				file.close();
			}
		}
		else if (argc == 4)
		{
			// Single file
			std::string filename = argv[3];
			std::ifstream file(filename);
			if (!file.is_open())
			{
				std::cerr << "Could not open file:" << filename << std::endl;
				return 1;
			}
			while (std::getline(file, input_line))
			{
				try
				{
					auto matches = find_all_matches(input_line, pattern);
					all_results.insert(all_results.end(), matches.begin(), matches.end());
				}
				catch (const std::runtime_error &e)
				{
					std::cerr << e.what() << std::endl;
					return 1;
				}
			}
			file.close();
		}
		else
		{
			// Read from stdin
			std::getline(std::cin, input_line);
			try
			{
				auto matches = find_all_matches(input_line, pattern);
				all_results.insert(all_results.end(), matches.begin(), matches.end());
			}
			catch (const std::runtime_error &e)
			{
				std::cerr << e.what() << std::endl;
				return 1;
			}
		}
	}
	else
	{
		// Recursive directory search
		std::string pattern = argv[3];
		std::string dir = argv[4];

		for (auto &entry : std::filesystem::recursive_directory_iterator(dir))
		{
			if (entry.is_regular_file())
			{
				std::ifstream in(entry.path());
				std::string input_line;
				while (std::getline(in, input_line))
				{
					try
					{
						auto matches = find_all_matches(input_line, pattern, entry.path().string());
						all_results.insert(all_results.end(), matches.begin(), matches.end());
					}
					catch (const std::runtime_error &e)
					{
						std::cerr << e.what() << std::endl;
						return 1;
					}
				}
			}
		}
	}

	// Write results to file
	write_results_to_file(all_results);
	
	// Also print to stdout for compatibility
	for (const auto &result : all_results)
	{
		if (!result.filename.empty())
		{
			std::cout << result.filename << ":" << result.matched_text << std::endl;
		}
		else
		{
			std::cout << result.matched_text << std::endl;
		}
	}

	return all_results.empty() ? 1 : 0;
}
