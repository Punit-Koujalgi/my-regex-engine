#include "include/regex.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

bool match_pattern(const std::string &input_line, const std::string &pattern)
{
	RegexBuilder regex(pattern);
	if (regex.compile())
		return regex.match(input_line);
	throw std::runtime_error("Error while parsing pattern");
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

	if (flag == "-E")
	{
		std::string input_line;
		if (argc > 4)
		{
			bool found_match = false;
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
						if (match_pattern(input_line, pattern))
						{
							found_match = true;
							std::cout << filename << ":" << input_line << std::endl;
						}
					}
					catch (const std::runtime_error &e)
					{
						std::cerr << e.what() << std::endl;
						return 1;
					}
				}
				file.close();
			}
			return found_match ? 0 : 1;
		}
		if (argc == 4)
		{
			std::string filename = argv[3];
			std::ifstream file(filename);
			if (!file.is_open())
			{
				std::cerr << "Could not open file:" << filename << std::endl;
				return 1;
			}
			bool found_match = false;
			while (std::getline(file, input_line))
			{
				try
				{
					if (match_pattern(input_line, pattern))
					{
						found_match = true;
						std::cout << input_line << std::endl;
					}
				}
				catch (const std::runtime_error &e)
				{
					std::cerr << e.what() << std::endl;
					return 1;
				}
			}
			file.close();
			return found_match ? 0 : 1;
		}
		else
		{
			std::getline(std::cin, input_line);
		}

		try
		{
			if (match_pattern(input_line, pattern))
			{
				std::cout << input_line << std::endl;
				return 0;
			}
			else
			{
				return 1;
			}
		}
		catch (const std::runtime_error &e)
		{
			std::cerr << e.what() << std::endl;
			return 1;
		}
	}
	else
	{
		bool any_matched = false;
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
					if (match_pattern(input_line, pattern))
					{
						std::cout << entry.path().string() << ":" << input_line << std::endl;
						any_matched = true;
					}
				}
			}
		}
		return any_matched ? 0 : 1;
	}
}
