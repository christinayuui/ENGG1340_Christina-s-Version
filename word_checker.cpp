#include "word_checker.h"
#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <algorithm>
#include <vector>

using namespace std;

static set<string> dictionary;  // Private to this file

void load_dictionary() {
    ifstream file("words.txt");
    if (!file) {
        cerr << "Error: Could not open dictionary file 'words.txt'\n";
        cerr << "Please ensure the file exists in the same directory.\n";
        exit(EXIT_FAILURE);
    }

    string word;
    while (file >> word) {
        // Convert to lowercase and remove non-alphabetic characters
        string clean_word;
        for (char c : word) {
            if (isalpha(c)) {
                clean_word += tolower(c);
            }
        }
        if (!clean_word.empty()) {
            dictionary.insert(clean_word);
        }
    }

    if (dictionary.empty()) {
        cerr << "Error: Dictionary file is empty or contains no valid words.\n";
        exit(EXIT_FAILURE);
    }
}

bool is_valid_word(const string& word) {
    if (word.length() < 2) return false;  // Minimum word length
    
    string lowercase_word;
    for (char c : word) {
        if (!isalpha(c)) return false;  // Only letters allowed
        lowercase_word += tolower(c);
    }
    
    return dictionary.find(lowercase_word) != dictionary.end();
}

string get_valid_word(const string& input_word, const vector<char>& starting_letters) {
    string word = input_word;
    transform(word.begin(), word.end(), word.begin(), ::tolower);

    while (true) {
        // Check if word exists in dictionary
        if (!is_valid_word(word)) {
            cout << "'" << word << "' is not a valid English word. Try again: ";
            cin >> word;
            continue;
        }

        // Check first letter against available starting letters
        char first_char = toupper(word[0]);
        bool valid_start = false;
        for (char c : starting_letters) {
            if (toupper(c) == first_char) {
                valid_start = true;
                break;
            }
        }

        if (valid_start) {
            return word;
        } else {
            cout << "Word must start with one of: ";
            for (char c : starting_letters) cout << c << " ";
            cout << "\nTry again: ";
            cin >> word;
        }
    }
}