#include "word_checker.h"    // For word validation functions
#include "win_animation.h"   // For victory animation
#include <iostream>          // For input/output operations
#include <vector>           // For dynamic arrays
#include <string>           // For string operations
#include <map>              // For key-value pairs (letter weights)
#include <set>              // For unique collections
#include <cstdlib>          // For rand() and srand()
#include <ctime>            // For time()
#include <functional>       // For std::function
#include <algorithm>        // For transform(), find(), etc.
#include <iomanip>          // For setw() formatting
#include <thread>           // For sleep (animation)
#include <chrono>           // For timing
#include <limits>           // For numeric_limits
#include <memory>           // For unique_ptr
#include <fstream>          // For file operations
#include <sstream>          // For string streams

using namespace std;
using std::cout;

// ANSI color codes for terminal output
const string RESET = "\033[0m";
const vector<string> COLORS = {
    "\033[91m", // Red
    "\033[92m", // Green
    "\033[93m", // Yellow
    "\033[94m", // Blue
    "\033[95m", // Magenta
    "\033[96m"  // Cyan
};

// Letter weights for random generation (based on Scrabble letter distribution)
const map<char, double> weight_of_letters = {
    {'A', 5.93}, {'B', 5.66}, {'C', 9.23}, {'D', 5.84}, {'E', 3.96}, {'F', 3.96}, {'G', 3.3},
    {'H', 3.62}, {'I', 3.64}, {'J', 0.84}, {'K', 1.08}, {'L', 2.99}, {'M', 5.63}, {'N', 2.56},
    {'O', 3.33}, {'P', 8.43}, {'Q', 0.47}, {'R', 5.83}, {'S', 11.12}, {'T', 5.08}, {'U', 2.92},
    {'V', 1.61}, {'W', 2.21}, {'X', 0.08}, {'Y', 0.34}, {'Z', 0.34}
};

/**
 * Strips ANSI color codes from a string
 * Input: String potentially containing ANSI codes
 * Output: Clean string without ANSI codes
 */
string strip_ansi_codes(const string& s) {
    string result = s;
    for (const string& color : COLORS) {
        size_t pos = 0;
        while ((pos = result.find(color)) != string::npos) {
            result.erase(pos, color.length());
        }
    }
    size_t reset_pos;
    while ((reset_pos = result.find(RESET)) != string::npos) {
        result.erase(reset_pos, RESET.length());
    }
    return result;
}

/**
 * Gets ANSI color code by index
 * Input: Color index
 * Output: ANSI color code string
 */
string get_color_code(int index) {
    return COLORS[index % COLORS.size()];
}

/**
 * Generates random letters based on weighted distribution
 * Input: Number of letters to generate
 * Output: Vector of random letters
 */
vector<char> generate_random_letters(int num_letter) {
    vector<char> letters;
    vector<char> alphabet;
    vector<double> weights;

    // Prepare alphabet and weights from the map
    for (const auto& pair : weight_of_letters) {
        alphabet.push_back(pair.first);
        weights.push_back(pair.second);
    }

    // Weighted random selection
    for (int i = 0; i < num_letter; ++i) {
        double total_weight = 0;
        for (double weight : weights) {
            total_weight += weight;
        }

        double rand_weight = ((double)rand() / RAND_MAX) * total_weight;
        double cumulative_weight = 0;

        size_t j = 0;
        for (double weight : weights) {
            cumulative_weight += weight;
            if (rand_weight <= cumulative_weight) {
                letters.push_back(alphabet[j]);
                break;
            }
            j++;
        }
    }
    return letters;
}

/**
 * Generates random coordinates within grid bounds
 * Input: Number of coordinates, grid size limit
 * Output: Vector of coordinate pairs
 */
vector<pair<int, int> > generate_random_coordinates(int num_coords, int size_limit) {
    vector<pair<int, int> > coordinates;
    for (int i = 0; i < num_coords; ++i) {
        int x = rand() % size_limit;
        int y = rand() % size_limit;
        coordinates.push_back({x, y});
    }
    return coordinates;
}

/**
 * Prints the game grid with score and coordinates
 * Input: Grid size, grid pointer, current score
 * Output: Prints formatted grid to console
 */
void print_grid(int size, unique_ptr<vector<vector<string>>>& grid_ptr, int score = 0) {
    vector<vector<string>>& grid = *grid_ptr;

    // Print score and column headers
    cout << "Score: " << score << endl;
    cout << "   ";
    for (int k = 0; k < size; ++k) {
        cout << setw(4) << k;
    }
    cout << endl;

    // Print grid with borders
    cout << "   ";
    for (int i = 0; i < size; ++i) {
        cout << "+---";
    }
    cout << "+" << endl;

    for (int i = 0; i < size; ++i) {
        cout << setw(2) << i << " ";
        for (int j = 0; j < size; ++j) {
            string char_display = grid[i][j];
            if (char_display == " # ") {
                cout << "|" << char_display;
            } else if (char_display != " ") {
                cout << "| " << char_display << " ";
            } else {
                cout << "|   ";
            }
        }
        cout << "|" << endl;

        cout << "   ";
        for (int k = 0; k < size; ++k) {
            cout << "+---";
        }
        cout << "+" << endl;
    }
}

/**
 * Checks if a word can be placed at given position
 * Input: Grid pointer, word, start coordinates, direction
 * Output: Boolean indicating placement validity
 */
bool can_place_word(unique_ptr<vector<vector<string>>>& grid_ptr, const string& word, int start_x_int, int start_y_int, char direction) {
    vector<vector<string>>& grid = *grid_ptr;
    size_t start_x = static_cast<size_t>(start_x_int);
    size_t start_y = static_cast<size_t>(start_y_int);

    for (size_t index = 0; index < word.size(); ++index) {
        size_t x = start_x, y = start_y;
        if (direction == 'H') {
            x += index;
        } else if (direction == 'V') {
            y += index;
        }

        // Boundary checks
        if (x >= grid[0].size() || y >= grid.size()) {
            return false;
        }

        string grid_char = strip_ansi_codes(grid[y][x]);
        if (grid_char == "#") {
            return false;
        }
        if (grid_char != " " && grid_char != string(1, word[index])) {
            return false;
        }
    }
    return true;
}

/**
 * Updates grid with a new word at given position
 * Input: Grid pointer, word, start coordinates, direction, color index
 * Output: Modifies grid in place
 */
void update_grid_with_word(unique_ptr<vector<vector<string>>>& grid_ptr, const string& word, int start_x, int start_y, char direction, int color_index) {
    vector<vector<string>>& grid = *grid_ptr;
    for (size_t index = 0; index < word.size(); ++index) {
        int x = start_x, y = start_y;
        if (direction == 'H') {
            x += index;
        } else if (direction == 'V') {
            y += index;
        }

        grid[y][x] = get_color_code(color_index) + string(1, word[index]) + RESET;
    }
}

/**
 * Checks if all letter coordinates are connected
 * Input: Letter coordinates, grid pointer
 * Output: Boolean indicating connectivity
 */
bool is_connected(const vector<pair<int, int>>& letter_coordinates, unique_ptr<vector<vector<string>>>& grid_ptr) {
    vector<vector<string>>& grid = *grid_ptr;
    if (letter_coordinates.empty()) return false;

    // Depth-first search implementation
    int rows = grid.size();
    int cols = grid[0].size();
    set<pair<int, int>> visited;

    function<void(int, int)> dfs = [&](int x, int y) {
        if (x < 0 || x >= cols || y < 0 || y >= rows) return;
        pair<int, int> current(x, y);

        if (visited.count(current)) return;

        if (find(letter_coordinates.begin(), letter_coordinates.end(), current) == letter_coordinates.end()) return;

        string cell = strip_ansi_codes(grid[y][x]);
        if (cell == " " || cell == "#") return;

        visited.insert(current);

        // Explore neighbors
        dfs(x + 1, y);
        dfs(x - 1, y);
        dfs(x, y + 1);
        dfs(x, y - 1);
    };

    // Find starting point
    bool found_start = false;
    for (const auto& coord : letter_coordinates) {
        int x = coord.first;
        int y = coord.second;
        string cell = strip_ansi_codes(grid[y][x]);
        if (!cell.empty() && cell != "#" && cell != " ") {
            dfs(x, y);
            found_start = true;
            break;
        }
    }

    if (!found_start) return false;

    return visited.size() == letter_coordinates.size();
}

/**
 * Finds valid starting positions for a word
 * Input: Grid pointer, all letter coordinates, first letter of word
 * Output: Vector of valid starting positions
 */
vector<pair<int, int> > find_start_positions(unique_ptr<vector<vector<string>>>& grid_ptr, const vector<pair<int, int> >& all_letter_coords, char first_letter) {
    vector<vector<string>>& grid = *grid_ptr;
    vector<pair<int, int> > positions;
    for (const auto& coord : all_letter_coords) {
        string cell = strip_ansi_codes(grid[coord.second][coord.first]);
        if (!cell.empty() && toupper(cell[0]) == toupper(first_letter)) {
            positions.push_back(coord);
        }
    }
    return positions;
}

/**
 * Gets current letters on the grid
 * Input: Grid pointer, letter coordinates
 * Output: Vector of current letters
 */
vector<char> get_current_letters(unique_ptr<vector<vector<string>>>& grid_ptr, const vector<pair<int, int> >& letter_coords) {
    vector<vector<string>>& grid = *grid_ptr;
    vector<char> letters;
    for (const auto& coord : letter_coords) {
        string cell = strip_ansi_codes(grid[coord.second][coord.first]);
        if (!cell.empty() && cell != "#") {
            letters.push_back(toupper(cell[0]));
        }
    }
    return letters;
}

/**
 * Saves game state to file
 * Input: Filename, game state variables
 * Output: Creates/overwrites save file
 */
void save_game(const string& filename, int size_grid, const unique_ptr<vector<vector<string>>>& grid_ptr,
               const vector<pair<int, int>>& block_coordinates, const vector<pair<int, int>>& letter_coordinates,
               int score, int color_index, char difficulty, int num_square, int num_letter) {
    ofstream file(filename);
    if (file.is_open()) {
        file << size_grid << endl;
        file << difficulty << endl;
        file << num_square << endl;
        file << num_letter << endl;
        file << score << endl;
        file << color_index << endl;

        // Save grid contents
        for (int i = 0; i < size_grid; ++i) {
            for (int j = 0; j < size_grid; ++j) {
                file << (*grid_ptr)[i][j] << endl;
            }
        }

        // Save coordinates
        file << block_coordinates.size() << endl;
        for (const auto& coord : block_coordinates) {
            file << coord.first << " " << coord.second << endl;
        }

        file << letter_coordinates.size() << endl;
        for (const auto& coord : letter_coordinates) {
            file << coord.first << " " << coord.second << endl;
        }

        file.close();
        cout << "Game saved to " << filename << endl;
    } else {
        cout << "Unable to open file for saving." << endl;
    }
}

/**
 * Loads game state from file
 * Input: Filename, references to game state variables
 * Output: Returns true if successful, restores game state
 */
bool load_game(const string& filename, int& size_grid, unique_ptr<vector<vector<string>>>& grid_ptr,
               vector<pair<int, int>>& block_coordinates, vector<pair<int, int>>& letter_coordinates,
               int& score, int& color_index, char& difficulty, int& num_square, int& num_letter) {
    ifstream file(filename);
    if (file.is_open()) {
        file >> size_grid; file.ignore();
        file >> difficulty; file.ignore();
        file >> num_square; file.ignore();
        file >> num_letter; file.ignore();
        file >> score; file.ignore();
        file >> color_index; file.ignore();

        // Recreate grid
        grid_ptr.reset(new vector<vector<string>>(size_grid, vector<string>(size_grid, " ")));

        // Load grid contents
        for (int i = 0; i < size_grid; ++i) {
            for (int j = 0; j < size_grid; ++j) {
                getline(file, (*grid_ptr)[i][j]);
            }
        }

        // Load coordinates
        int num_blocks;
        file >> num_blocks; file.ignore();
        block_coordinates.clear();
        for (int i = 0; i < num_blocks; ++i) {
            int x, y;
            file >> x >> y; file.ignore();
            block_coordinates.push_back({x, y});
        }

        int num_letters;
        file >> num_letters; file.ignore();
        letter_coordinates.clear();
        for (int i = 0; i < num_letters; ++i) {
            int x, y;
            file >> x >> y; file.ignore();
            letter_coordinates.push_back({x, y});
        }

        file.close();
        cout << "Game loaded from " << filename << endl;
        return true;
    } else {
        cout << "Unable to open file for loading." << endl;
        return false;
    }
}

/**
 * Calculates score for a word based on difficulty and connections
 * Input: Word, difficulty, connection status
 * Output: Score value
 */
int calculate_word_score(const string& word, char difficulty, bool connected_to_multiple) {
    int base_score = 1;
    double difficulty_multiplier = 1.0;
    
    if (difficulty == 'M') difficulty_multiplier = 1.5;
    else if (difficulty == 'H') difficulty_multiplier = 2.0;

    int connectivity_bonus = connected_to_multiple ? 3 : 0;

    int rare_letter_bonus = 0;
    string rare_letters = "QWZXYU";
    for (char c : word) {
        if (rare_letters.find(c) != string::npos) {
            rare_letter_bonus += 2;
        }
    }

    return static_cast<int>(base_score * difficulty_multiplier) + connectivity_bonus + rare_letter_bonus;
}

// Structure for leaderboard entries
struct LeaderboardEntry {
    string name;
    int score;
};

/**
 * Loads leaderboard from file
 * Input: Optional filename (defaults to leaderboard.txt)
 * Output: Vector of leaderboard entries
 */
vector<LeaderboardEntry> load_leaderboard(const string& filename = "leaderboard.txt") {
    vector<LeaderboardEntry> leaderboard;
    ifstream file(filename);
    if (file.is_open()) {
        string name;
        int score;
        while (getline(file, name) && file >> score) {
            file.ignore();
            leaderboard.push_back({name, score});
        }
        file.close();
    }
    return leaderboard;
}

/**
 * Saves leaderboard to file
 * Input: Leaderboard entries, optional filename
 * Output: Updates leaderboard file
 */
void save_leaderboard(const vector<LeaderboardEntry>& leaderboard, const string& filename = "leaderboard.txt") {
    ofstream file(filename);
    if (file.is_open()) {
        for (const auto& entry : leaderboard) {
            file << entry.name << endl;
            file << entry.score << endl;
        }
        file.close();
    }
}

/**
 * Updates leaderboard with new entry
 * Input: Leaderboard vector, player name, score, max entries to keep
 * Output: Modifies leaderboard vector
 */
void update_leaderboard(vector<LeaderboardEntry>& leaderboard, const string& name, int score, int max_entries = 5) {
    leaderboard.push_back({name, score});
    sort(leaderboard.begin(), leaderboard.end(), [](const LeaderboardEntry& a, const LeaderboardEntry& b) {
        return a.score > b.score;
    });

    if (leaderboard.size() > static_cast<size_t>(max_entries)) {
        leaderboard.resize(max_entries);
    }
}

/**
 * Displays leaderboard
 * Input: Leaderboard entries
 * Output: Prints formatted leaderboard to console
 */
void display_leaderboard(const vector<LeaderboardEntry>& leaderboard) {
    cout << "\n--- Leaderboard ---" << endl;
    if (leaderboard.empty()) {
        cout << "No scores yet!" << endl;
    } else {
        cout << setw(20) << left << "Name" << "Score" << endl;
        cout << "-------------------------" << endl;
        for (const auto& entry : leaderboard) {
            cout << setw(20) << left << entry.name << entry.score << endl;
        }
    }
    cout << "-------------------------\n" << endl;
}

/**
 * Main game function
 * Input: None (command line)
 * Output: Runs the game, returns 0 on exit
 */
int main() {
    srand(time(0));
    load_dictionary(); // Initialize word dictionary

    // ASCII art title
    cout << R"(
        _____  _____ _____            ____  ____  _      ______ 
       / ____|/ ____|  __ \     /\   |  _ \|  _ \| |    |  ____|
      | (___ | |    | |__) |   /  \  | |_) | |_) | |    | |__   
       \___ \| |    |  _  /   / /\ \ |  _ <|  _ <| |    |  __|  
       ____) | |____| | \ \  / ____ \| |_) | |_) | |____| |____ 
      |_____/ \_____|_|  \_\/_/    \_\____/|____/|______|______|
    )" << endl;

    // Game state variables
    int size_grid = 0;
    unique_ptr<vector<vector<string>>> grid_ptr;
    vector<pair<int, int>> block_coordinates;
    vector<pair<int, int>> letter_coordinates;
    int score = 0;
    int color_index = COLORS.size();
    char difficulty = 'E';
    int num_square = 5;
    int num_letter = 5;

    // Load leaderboard
    vector<LeaderboardEntry> leaderboard = load_leaderboard();

    // Main menu loop
    bool start_new_game = false;
    bool load_saved_game = false;

    string start;
    while (true) {
        display_leaderboard(leaderboard);

        cout << "Enter 'start' to play a new game, 'load' to load a saved game, or 'quit' to exit: ";
        cin >> start;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (start == "quit") {
            cout << "Thanks for playing!" << endl;
            return 0;
        } else if (start == "load") {
            if (load_game("savegame.txt", size_grid, grid_ptr, block_coordinates, letter_coordinates, score, color_index, difficulty, num_square, num_letter)) {
                load_saved_game = true;
                break;
            } else {
                cout << "Failed to load the game. Please try again or start a new game.\n";
                continue;
            }
        } else if (start == "start") {
            start_new_game = true;
            break;
        } else {
            cout << "Invalid input. Please enter 'start', 'load', or 'quit'.\n";
        }
    }

    // Game setup
    if (start_new_game) {
        // Grid size input
        while (size_grid < 10 || size_grid > 15) {
            cout << "Size of grid (from 10x10 to 15x15): ";
            string input;
            cin >> input;

            size_t x_pos = input.find('x');
            if (x_pos != string::npos) {
                input = input.substr(0, x_pos);
            }

            bool valid = !input.empty();
            for (char c : input) {
                if (!isdigit(c)) {
                    valid = false;
                    break;
                }
            }

            if (!valid) {
                cout << "Please enter in format NxN (e.g., 10x10) or just N between 10-15.\n";
                continue;
            }

            try {
                size_grid = stoi(input);
                if (size_grid < 10 || size_grid > 15) {
                    cout << "Grid size must be between 10 and 15.\n";
                }
            }
            catch (...) {
                cout << "Invalid number format. Please enter between 10 and 15.\n";
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        // Difficulty selection
        while (true) {
            cout << "Select level of difficulty ('E'/'M'/'H'): ";
            string input;
            getline(cin, input);

            input.erase(remove_if(input.begin(), input.end(), ::isspace), input.end());
            transform(input.begin(), input.end(), input.begin(), ::toupper);

            if (input.length() == 1) {
                difficulty = input[0];

                if (difficulty == 'E') {
                    num_square = 5;
                    num_letter = 5;
                    break;
                } else if (difficulty == 'M') {
                    num_square = 10;
                    num_letter = 5;
                    break;
                } else if (difficulty == 'H') {
                    num_square = 15;
                    num_letter = 7;
                    break;
                }
            }
            cout << "Invalid input. Please enter E (Easy), M (Medium), or H (Hard).\n";
        }

        // Initialize game grid
        grid_ptr.reset(new vector<vector<string>>(size_grid, vector<string>(size_grid, " ")));

        // Generate game elements
        block_coordinates = generate_random_coordinates(num_square, size_grid);
        letter_coordinates = generate_random_coordinates(num_letter, size_grid);
        vector<char> letters = generate_random_letters(num_letter);

        // Place blocks and letters
        for (const auto& coord : block_coordinates) {
            (*grid_ptr)[coord.second][coord.first] = " # ";
        }
        for (size_t i = 0; i < letter_coordinates.size(); ++i) {
            auto coord = letter_coordinates[i];
            (*grid_ptr)[coord.second][coord.first] = get_color_code(i) + string(1, letters[i]) + RESET;
        }

        score = 0;
        color_index = COLORS.size();
    } else if (load_saved_game) {
        cout << "Resuming loaded game..." << endl;
    }

    // Main game loop
    print_grid(size_grid, grid_ptr, score);

    while (!is_connected(letter_coordinates, grid_ptr)) {
        vector<char> current_letters = get_current_letters(grid_ptr, letter_coordinates);

        string word;
        cout << "Enter a word (or 'save' to save and exit, or 'quit' to exit): ";
        cin >> word;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        transform(word.begin(), word.end(), word.begin(), ::toupper);

        if (word == "QUIT") {
            cout << "Thanks for playing!" << endl;
            return 0;
        } else if (word == "SAVE") {
            save_game("savegame.txt", size_grid, grid_ptr, block_coordinates, letter_coordinates, score, color_index, difficulty, num_square, num_letter);
            return 0;
        }

        if (!is_valid_word(word)) {
            cout << "Invalid word. Please try again." << endl;
            continue;
        }

        // Word placement logic
        char first_letter = word[0];
        vector<pair<int, int>> start_positions = find_start_positions(grid_ptr, letter_coordinates, first_letter);

        if (start_positions.empty()) {
            cout << "No valid starting position for this word. It must begin with one of: ";
            for (char c : current_letters) cout << c << " ";
            cout << endl;
            continue;
        }

        cout << "You can place \"" << word << "\" at these coordinates: ";
        for (const auto& pos : start_positions) {
            cout << "(" << pos.first << "," << pos.second << ") ";
        }
        cout << endl;

        // Coordinate input
        int chosen_x, chosen_y;
        bool valid_coordinates = false;

        while (!valid_coordinates) {
            cout << "Enter your chosen coordinates (x y): ";
            string input_line;
            getline(cin, input_line);
            stringstream ss(input_line);

            if (ss >> chosen_x >> chosen_y) {
                valid_coordinates = false;
                for (const auto& pos : start_positions) {
                    if (pos.first == chosen_x && pos.second == chosen_y) {
                        valid_coordinates = true;
                        break;
                    }
                }

                if (!valid_coordinates) {
                    cout << "Invalid coordinates. Please choose from the listed options." << endl;
                    for (const auto& pos : start_positions) {
                        cout << "(" << pos.first << "," << pos.second << ") ";
                    }
                    cout << endl;
                }
            } else {
                cout << "Invalid input. Please enter two numbers separated by a space." << endl;
                continue;
            }
        }

        // Direction input
        char direction;
        bool valid_direction = false;

        while (!valid_direction) {
            cout << "Enter direction (H for horizontal, V for vertical): ";
            string input;
            getline(cin, input);

            input.erase(remove_if(input.begin(), input.end(), ::isspace), input.end());
            transform(input.begin(), input.end(), input.begin(), ::tolower);

            if (input == "h") {
                direction = 'H';
                valid_direction = true;
            } else if (input == "v") {
                direction = 'V';
                valid_direction = true;
            } else {
                cout << "Invalid direction. Please enter H or V." << endl;
                continue;
            }
        }

        if (!can_place_word(grid_ptr, word, chosen_x, chosen_y, direction)) {
            cout << "Cannot place word here - path is blocked or conflicts with existing letters." << endl;
            continue;
        }

        // Calculate connections for scoring
        int connections = 0;
        for (size_t i = 0; i < word.length(); ++i) {
            int x = chosen_x, y = chosen_y;
            if (direction == 'H') x += i;
            else y += i;

            int dx[] = {0, 0, 1, -1};
            int dy[] = {1, -1, 0, 0};

            for (int j = 0; j < 4; ++j) {
                int nx = x + dx[j];
                int ny = y + dy[j];

                if (nx >= 0 && nx < size_grid && ny >= 0 && ny < size_grid) {
                    if (find(letter_coordinates.begin(), letter_coordinates.end(), make_pair(nx, ny)) != letter_coordinates.end()) {
                        connections++;
                    }
                }
            }
        }
        bool connected_to_multiple = (connections > 1);

        // Update score and grid
        int word_score = calculate_word_score(word, difficulty, connected_to_multiple);
        score += word_score;
        cout << "Word \"" << word << "\" placed for " << word_score << " points!" << endl;

        update_grid_with_word(grid_ptr, word, chosen_x, chosen_y, direction, color_index++);

        // Update letter coordinates
        for (size_t i = 0; i < word.size(); i++) {
            int x = chosen_x, y = chosen_y;
            if (direction == 'H') x += i;
            else y += i;

            pair<int, int> new_coord(x, y);
            if (find(letter_coordinates.begin(), letter_coordinates.end(), new_coord) == letter_coordinates.end()) {
                letter_coordinates.push_back(new_coord);
            }
        }

        print_grid(size_grid, grid_ptr, score);
    }

    // Game completion
    play_animation(10);
    cout << "Congratulations! You connected all the letters!" << endl;
    cout << "Final Score: " << score << endl;

    // Leaderboard handling
    cout << "Do you want to save your score to the leaderboard? (yes/no): ";
    string save_choice;
    cin >> save_choice;
    transform(save_choice.begin(), save_choice.end(), save_choice.begin(), ::tolower);

    if (save_choice == "yes") {
        string player_name;
        cout << "Enter your name: ";
        cin >> player_name;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        update_leaderboard(leaderboard, player_name, score);
        save_leaderboard(leaderboard);
        cout << "Score saved to leaderboard!" << endl;
    } else {
        cout << "Score not saved." << endl;
    }

    display_leaderboard(leaderboard);

    return 0;
}
