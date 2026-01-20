# Hangman Game in C

A **console-based Hangman game** implemented in standard C, using dynamic memory and linked lists for word storage.  
Players guess letters to reveal a hidden word within a limited number of incorrect attempts.

---

## Features

- Select word length for customized difficulty.
- Multiple difficulty levels (Easy, Moderate, Hard, Fatality, Impossible, or custom number of guesses).
- Words loaded dynamically from a file (`words.txt`) using a **linked list**.
- Tracks already guessed letters to prevent duplicates.
- Case-insensitive input.
- Displays the current state of the word and missed attempts.
- Clean memory management with proper freeing of dynamically allocated memory.

---

## How to Compile and Run

1. Ensure you have a `words.txt` file in the same directory. Each word should be on a separate line.

2. Compile the program:

```bash
gcc hangman.c -o hangman
Run the executable:

./hangman
Gameplay
Choose the difficulty level, which determines the number of allowed wrong guesses.

Enter the desired word length.

Guess one letter at a time to reveal the hidden word.

The game ends when either:

You reveal the entire word (you win), or

You exceed the maximum allowed misses (game over).

File Structure
hangman.c – Main program with game logic.

words.txt – Word list used for selecting random words.

WordNode struct – Stores words dynamically in a linked list.

Core Functions:

loadWords() – Load words from file into memory.

selectRandomWord() – Choose a random word matching the target length.

playGame() – Handles the main game loop.

alreadyGussed() – Checks if a letter has already been guessed.

chooseDifficulty() – Allows selecting difficulty and custom guesses.

freeWordList() – Frees dynamically allocated memory.

Rules
Guess one letter at a time.

Repeated guesses are not allowed.

Exceeding the allowed number of misses ends the game.

Correctly guessing all letters wins the game.

Notes
The program uses dynamic memory allocation for both the word list and the selected word.

Words are stored in a linked list to allow flexible addition and efficient memory usage.

The game is fully console-based and portable across systems supporting standard C.

License
This project is open-source and free to use. Feel free to modify or distribute as needed.
