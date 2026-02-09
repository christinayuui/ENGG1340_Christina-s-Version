// word_checker.h
#pragma once
#include <string>
#include <vector>

// Load dictionary once at program start
void load_dictionary();

// Word validation functions
bool is_valid_word(const std::string& word);
std::string get_valid_word(const std::string& word, const std::vector<char>& letters);