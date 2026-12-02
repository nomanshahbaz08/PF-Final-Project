# PF-Final-Project
Programming Fundamentals Final Project -Wordle game in C++

# Console Wordle Game in C++
A console-based Wordle game written in C++ using arrays, functions, and file (words.txt). The player gets 6 attempts to guess a secret 5-letter word and receives letter-by-letter feedback after each valid guess.

# Project Objectives
Practice structured C++ programming by breaking a game into small, single-purpose helper functions.
Work with file input (ifstream), strings, character checks (isalpha, toupper), and random number generation (srand, rand).
Use plain arrays and dynamic heap allocation (new / delete[]) instead of standard containers like std::vector.
Handle edge cases like invalid inputs, duplicate letters in scoring, guess history display, and a test mode for debugging.
# Development Phases
Phase 1: Core Game Flow & Loop (Completed)
Load valid 5-letter words from words.txt into a word list array (maxsize = 1500).
Two game plays one normal where random word is selected from file and test mode where word is picked by user 
Read player guesses, convert them to uppercase, and validate them
Score each guess using two-pass logic 'G' for exact match, 'Y' for wrong position, '-' for no match
Run 6-attempt loop with win/loss checks and show previous guesses after the each attempt
Move the large word array onto the heap to keep stack usage small.
# How the Code Works
# 1. Loading Words (loadwords)
Opens words.txt using ifstream.
Reads the file line by line and strips a trailing \r if the file uses Windows line endings.
Checks that every character is an alphabetic letter and converts letters to uppercase using toupper.
Skips lines that are not 5 letters long or contain non-letters, and stops if wordcount reaches maxsize.
Returns false if the file cannot be opened or has 0 valid words.
# 2. Answer Selection & Validation (validanswer, answer_selection)
validanswer checks that a word is 5 characters long and exists in words[].
In Test Mode, the user enters a test answer, which is uppercased and checked with validanswer before starting.
In Normal Mode, answer_selection picks a random index using rand() % wordcount and returns words[number].
# 3. Reading & Validating Guesses (guessinput, validguess)
guessinput reads a word from cin and converts each character to uppercase.
validguess verifies that the guess has length 5 and matches a word in words[]. Invalid guesses print a message and do not use up an attempt.
# 4. Two-Pass Scoring (score)
Initializes all 5 feedback spots to '-' and tracks matched answer positions with answerUsed[5].
Pass 1 (Green 'G'): Finds letters in the exact same position in guess and answer, sets feedback[i] = 'G', and marks answerUsed[i] = true.
Pass 2 (Yellow 'Y'): For remaining guess letters, searches answer for an unused matching letter, marks feedback[i] = 'Y', locks answerUsed[j] = true, and breaks out of the inner loop so duplicate letters are scored accurately.
# 5 Guess History & Game Loop (showHistory, gameLoop)
Tracks up to 6 guesses and their feedback strings in guesses[6] and feedback[6] using count.
Calls showHistory only when count > 0, so nothing is shown before the first valid guess.
Ends immediately with a win message if guess == answer, or prints the secret answer when all 6 attempts are used.
# How to Run
Run the program:
Choose 1 for Normal Game (random secret word).
Choose 2 for Test Mode and enter a valid 5-letter word from words.txt.
Type 5-letter guesses until you win or run out of 6 attempts.
# Sample Gameplay Flow
Plaintext
WORDLE GAME

1. Normal Game

2. Test Mode

Enter choice: 1

Enter your guess: crane

Feedback:--Y--

Previous Guesses:

CRANE

--Y--

Enter your guess: ...

