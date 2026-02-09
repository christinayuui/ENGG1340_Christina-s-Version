# ENGG1340_Group_Project (Group 34)
Team member list:  
CHAN Yuen Kiu (3036388991)   
CHU Christina Yuui (3036448911)  
YIM Sie Lam (3036389359)  

## **Description of the game**
The player's goal is to connect all the randomly generated letters arranged in a square grid. They strive to achieve a higher score by utilizing rare letters and connecting multiple existing letters within the grid. The game encourages players to create longer, more complex words to maximize their point potential. The more intricate the player's network of connected words, the higher their score will climb.
  
## **List of features**  
**Basic rundown of the game**
1. Players could choose the level of difficulty before the start of the game 
   - Size of the grid can be choosen. (From 10x10 to 15x15)
       - Smart pointer `grid_ptr` is used to create the grid, allowing runtime grid resizing while preventing memory leakage. [coding element 3]
   - There are 3 levels of difficulty for the placement of letters and blocks: Easy (E), Medium (M), and Hard (H)
       > The more initial letters and blocks present, the harder the game becomes. 
   
2. Random letters and blocks are placed in the grid
   - Random coordinates are generated in the function `generate_random_coordinates()`. [coding element 1]
   - Random letters are generated in the function `generate_random_letters()`. [coding element 1]
   - The data structure `map` is used to store the weights of letters for generation. [coding element 2]
       > Since some letters, such as vowels, appear more frequently, this reflects real-world letter frequencies in English.
   - Letters generated and blocks are placed randomly on the coordinates generated.
   - Blocks (# in the grid) act as obstacles; no letters can be placed on them during the game.
  
4. Players have to think of suitable word to connect the given letters and then input the word.
   
5. Player's input will be validated
   - An additional file `word_checker.cpp` is structured to maintain a clean and organized main file. [coding element 5]
   - A document `word.txt` is loaded as the database containing the valid words for validation. [coding element 4]
   - The functions `get_valid_word()` and `is_valid_word()` check the player's input.
     
6. If the word is valid, players can choose the position of the word to be placed
   - The function `find_start_position()` finds the available squares and stores the coordinate of those squares in a vector. [coding element 2]
   - The vector `start_position` returned is used to further validate player's choice.

7. If the position is valid, players can choose the direction in which the word will be placed
   - Horizontal(H) or Vertical(V)
   - The function `can_place_word()` checks if the word can be successfully placed in the selected direction.
  
8. An updated grid with the word placed accordingly will be printed
   - The function `update_grid_with_word()` places the word and updates the availability of the squares.
   - The function `print_grid()` then print the updated grid out.
     - The smart pointer `grid_ptr` guarantees valid grid memory during display while allocating memory only when needed. [coding element 3]

9. The game is completed when all the randomly given letters are connected, and a winning animation will be played.
   - Another file `win_animation.cpp` is structured to maintain a clean and organized main file. [coding element 5]
   - The function `play_animation()` will play the winning animation for 10 seconds.  

**Additional Rules**
- Players cannot form new words by merging 2 words.
    > For example, merging 'LOLIPOP' and 'POP' to form a long horizontal 'LOLIPOPOP' is not allowed.  

**Special features**
- Save and load the game progress
  - Player can input "save" to save the current grid to the file `savegame.txt`. [coding element 4]
  - By inputting "load", the grid saved will be retrived from `savegame.txt` and displayed.

- Score system 
  - The function `calculate_word_score()` counts the score earned from each valid input.
  - Rules:
    - Base point
      - +1 point for valid word submitted.
    - Difficulty multiplier
      - Esay(x 1.0); Medium(x 1.5); Hard(x 2.0)
    - Bonus points
      - +2 points for using one rare letter (QWZXYU).
      - +3 points for connecting to ≥2 existing letters on the grid.
  - Exmaple: "Jazz" (Hard mode) : 1 x 2.0 + 2 x 2 = 6 points
    > Base point + using rare letters twice
  - Score will also be saved in the save and load system.  

- ANSI Escape Code
  - The game uses standard ANSI escape codes to display colored text in:
      - Words in the grid and;
      - Winning animation.
  - For the words in the grid, each valid word will be placed with a random color. Adjacent words will not share the same color.This improves game clarity as words in different colours are easier to distinguished.
  - For the winning animation, ANSI was first used to clear the screen, and the "YOU WIN!" message will be displayed.
 
- Leaderboard
  - After completing the game, the player can choose whether or not to save their score to the leaderboard. [coding element 4]
  - The leaderboard function allows players to compete for the highest score and see their ranking against others. It works by:
      - Recording player names and scores
      - Storing the above data to the file `leaderboard.txt`
      - Sorting the scores to determine the top players
      - Display the scores and the associated names in descending order

## **List of non-standard libraries**
No non-standard libraries are used in the game.
   
## **Compilation and execution instructions**
1. Download all required files, including:
   - main.cpp
   - word_checker.cpp
   - word_checker.h
   - win_animation.cpp
   - win_animation.h
   - word.txt
   - Makefile
2. Open the terminal and ensure the file directory is correct
3. Compilation and Execution
   ### Makefile approach
     - Make sure C++ compiler(like g++), Make are available in your computer
     - Open a terminal in the project directory (the directory containing Makefile)
     - Run the `make` command
     - The exectable file `scrabble` will be created in the project directory
     - To remove all compiled files, run `make clean`.
   ### Direct compilation approach
     - Make sure C++ compiler(like g++) is available in your computer
     - Open a terminal in the project directory
     - Run `g++ main.cpp word_checker.cpp win_animation.cpp -o main.exe`
     - Run `.\main.exe` to run the game

