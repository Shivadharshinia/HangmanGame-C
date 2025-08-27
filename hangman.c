#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20
#define MAX_TRIES 6

// Array of words for the game
const char *word_list[MAX_WORDS] = {
    "programming", "computer", "algorithm", "function", "variable",
    "pointer", "memory", "software", "hardware", "database",
    "network", "security", "internet", "browser", "keyboard",
    "mouse", "monitor", "printer", "scanner", "server",
    "client", "router", "switch", "firewall", "encryption",
    "decryption", "password", "username", "email", "website",
    "download", "upload", "streaming", "gaming", "graphics",
    "sound", "video", "audio", "image", "text",
    "document", "spreadsheet", "presentation", "calculator", "calendar",
    "clock", "timer", "alarm", "reminder", "notification"
};

int word_count = MAX_WORDS;

// Function prototypes
void display_hangman(int wrong_guesses);
int choose_random_word(const char *words[], int count);
void display_word(const char *word, const char *guessed_letters);
int is_letter_guessed(char letter, const char *guessed_letters);
int check_win(const char *word, const char *guessed_letters);
void clear_input_buffer();

int main() {
    srand(time(NULL)); // Seed random number generator
    
    printf("=== HANGMAN GAME ===\n");
    printf("Guess the word letter by letter. You have %d wrong guesses allowed.\n", MAX_TRIES);
    
    // Game variables
    char guessed_letters[26] = {0}; // Track guessed letters
    int wrong_guesses = 0;
    int guessed_count = 0;
    
    // Choose random word
    int word_index = choose_random_word(word_list, word_count);
    const char *target_word = word_list[word_index];
    int word_length = strlen(target_word);
    
    // Main game loop
    while (wrong_guesses < MAX_TRIES) {
        printf("\n");
        display_hangman(wrong_guesses);
        printf("\n");
        
        display_word(target_word, guessed_letters);
        printf("\n");
        
        // Display guessed letters
        if (guessed_count > 0) {
            printf("Guessed letters: ");
            for (int i = 0; i < 26; i++) {
                if (guessed_letters[i] != 0) {
                    printf("%c ", guessed_letters[i]);
                }
            }
            printf("\n");
        }
        
        printf("Wrong guesses: %d/%d\n", wrong_guesses, MAX_TRIES);
        printf("Enter a letter: ");
        
        // Get user input
        char guess;
        scanf(" %c", &guess);
        clear_input_buffer(); // Clear any extra characters
        
        guess = tolower(guess); // Convert to lowercase
        
        // Validate input
        if (!isalpha(guess)) {
            printf("Please enter a valid letter (a-z).\n");
            continue;
        }
        
        // Check if letter was already guessed
        if (is_letter_guessed(guess, guessed_letters)) {
            printf("You already guessed '%c'. Try a different letter.\n", guess);
            continue;
        }
        
        // Add to guessed letters
        guessed_letters[guessed_count++] = guess;
        
        // Check if guess is correct
        int correct_guess = 0;
        for (int i = 0; i < word_length; i++) {
            if (target_word[i] == guess) {
                correct_guess = 1;
                break;
            }
        }
        
        if (!correct_guess) {
            wrong_guesses++;
            printf("Wrong guess! '%c' is not in the word.\n", guess);
        } else {
            printf("Good guess! '%c' is in the word.\n", guess);
        }
        
        // Check for win condition
        if (check_win(target_word, guessed_letters)) {
            printf("\n");
            display_word(target_word, guessed_letters);
            printf("\n\nCongratulations! You won! The word was: %s\n", target_word);
            break;
        }
    }
    
    // Check for loss condition
    if (wrong_guesses >= MAX_TRIES) {
        printf("\n");
        display_hangman(wrong_guesses);
        printf("\nGame over! You lost. The word was: %s\n", target_word);
    }
    
    return 0;
}

// Choose a random word from the list
int choose_random_word(const char *words[], int count) {
    return rand() % count;
}

// Display the word with guessed letters revealed
void display_word(const char *word, const char *guessed_letters) {
    int length = strlen(word);
    for (int i = 0; i < length; i++) {
        if (is_letter_guessed(word[i], guessed_letters)) {
            printf("%c ", word[i]);
        } else {
            printf("_ ");
        }
    }
    printf("\n");
}

// Check if a letter has been guessed
int is_letter_guessed(char letter, const char *guessed_letters) {
    for (int i = 0; i < 26; i++) {
        if (guessed_letters[i] == letter) {
            return 1;
        }
        if (guessed_letters[i] == 0) { // End of array
            break;
        }
    }
    return 0;
}

// Check if player has won
int check_win(const char *word, const char *guessed_letters) {
    int length = strlen(word);
    for (int i = 0; i < length; i++) {
        if (!is_letter_guessed(word[i], guessed_letters)) {
            return 0; // Not all letters guessed
        }
    }
    return 1; // All letters guessed
}

// Clear input buffer
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Display hangman based on wrong guesses
void display_hangman(int wrong_guesses) {
    switch (wrong_guesses) {
        case 0:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("      |\n");
            printf("      |\n");
            printf("      |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 1:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf("      |\n");
            printf("      |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 2:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf("  |   |\n");
            printf("      |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 3:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf(" /|   |\n");
            printf("      |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 4:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf(" /|\\  |\n");
            printf("      |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 5:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf(" /|\\  |\n");
            printf(" /    |\n");
            printf("      |\n");
            printf("=========\n");
            break;
        case 6:
            printf("  +---+\n");
            printf("  |   |\n");
            printf("  O   |\n");
            printf(" /|\\  |\n");
            printf(" / \\  |\n");
            printf("      |\n");
            printf("=========\n");
            break;
    }
}