#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <ctime>

using namespace std;

// Constants for maximum array sizes
const int MAX_WORDS = 100;
const int MAX_LENGTH = 50;

// Function prototypes
void loadWordsFromFile(char words[][MAX_LENGTH], char definitions[][MAX_LENGTH], int& wordCount);
void guessTheWord(char words[][MAX_LENGTH], char definitions[][MAX_LENGTH], int wordCount, int& score);
void unscrambleTheWord(char words[][MAX_LENGTH], int wordCount, int& score);
void fillInTheBlankFromFile(const char* filename, int& score);
void displayMenu();

int main() {
    char words[MAX_WORDS][MAX_LENGTH];
    char definitions[MAX_WORDS][MAX_LENGTH];
    int wordCount = 0;
    int score = 0;  // Initialize the score

    loadWordsFromFile(words, definitions, wordCount);

    int choice;
    do {
        displayMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            guessTheWord(words, definitions, wordCount, score);
            break;
        case 2:
            unscrambleTheWord(words, wordCount, score);
            break;
        case 3:
            fillInTheBlankFromFile("sentences.txt", score);
            break;
        case 4:
            cout << "Exiting the program. Your total score is: " << score << " points. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);

    return 0;
}

// Function to load words and definitions from a file
void loadWordsFromFile(char words[][MAX_LENGTH], char definitions[][MAX_LENGTH], int& wordCount) {
    ifstream file("wordbank.txt");
    if (!file) {
        cout << "Error: Could not open word bank file.\n";
        exit(1);
    }

    while (file >> words[wordCount]) {
        file.ignore();
        file.getline(definitions[wordCount], MAX_LENGTH);
        wordCount++;
        if (wordCount >= MAX_WORDS) break;
    }

    file.close();
}

// Function for the "Guess the Word" mode
void guessTheWord(char words[][MAX_LENGTH], char definitions[][MAX_LENGTH], int wordCount, int& score) {
    srand(static_cast<unsigned int>(time(0)));
    int randomIndex = rand() % wordCount;

    cout << "Definition: " << definitions[randomIndex] << endl;
    cout << "Guess the word: ";

    char guess[MAX_LENGTH];
    cin >> guess;

    if (strcmp(guess, words[randomIndex]) == 0) {
        cout << "Correct! You earned 1 point.\n";
        score += 1;
    }
    else {
        cout << "Incorrect. The correct word was: " << words[randomIndex] << endl;
    }

    cout << "Your current score: " << score << " points.\n";
}

// Function for the "Unscramble the Word" mode
void unscrambleTheWord(char words[][MAX_LENGTH], int wordCount, int& score) {
    srand(static_cast<unsigned int>(time(0)));
    int randomIndex = rand() % wordCount;
    char scrambled[MAX_LENGTH];

    strcpy_s(scrambled, words[randomIndex]);
    int len = strlen(scrambled);

    for (int i = 0; i < len; i++) {
        int j = rand() % len;
        swap(scrambled[i], scrambled[j]);
    }

    cout << "Unscramble the word: " << scrambled << endl;

    char guess[MAX_LENGTH];
    cin >> guess;

    if (strcmp(guess, words[randomIndex]) == 0) {
        cout << "Correct! You earned 1 points.\n";
        score += 1;
    }
    else {
        cout << "Incorrect. The correct word was: " << words[randomIndex] << endl;
    }

    cout << "Your current score: " << score << " points.\n";
}

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string> // For std::string and std::getline

using namespace std;

void fillInTheBlankFromFile(const char* filename, int& score) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file.\n";
        return;
    }

    const int MAX_SENTENCES = 100;
    string sentences[MAX_SENTENCES];
    string blanks[MAX_SENTENCES];
    int sentenceCount = 0;

    string line;
    bool readingSentence = true;
    while (getline(file, line)) {
        if (line.empty()) continue; // Skip empty lines

        if (readingSentence) {
            sentences[sentenceCount] = line; // Read sentence
            readingSentence = false;
        }
        else {
            blanks[sentenceCount] = line; // Read corresponding blank word
            sentenceCount++;
            readingSentence = true; // Switch to reading the next sentence
        }

        if (sentenceCount >= MAX_SENTENCES) break; // Prevent exceeding the sentence limit
    }

    file.close();

    if (sentenceCount == 0) {
        cout << "No sentences loaded. Exiting...\n";
        return;
    }

    srand(static_cast<unsigned int>(time(0)));
    int randomIndex = rand() % sentenceCount;

    // Prepare the selected sentence and its blank word
    string sentence = sentences[randomIndex];
    string blankWord = blanks[randomIndex];

    // Replace the blank word with "____"
    size_t pos = sentence.find(blankWord);
    if (pos != string::npos) {
        sentence.replace(pos, blankWord.length(), "____");
    }

    cout << "Complete the sentence:\n";
    cout << sentence << endl;
    cout << "Your answer: ";

    string userAnswer;
    cin >> userAnswer;

    if (userAnswer == blankWord) {
        cout << "Correct! You earned 1 point.\n";
        score += 1;
    }
    else {
        cout << "Wrong. The correct word was: " << blankWord << endl;
    }

    cout << "Your current score: " << score << " points.\n";
}


// Function to display the main menu
void displayMenu() {
    cout << "\nVocabulary Builder Program\n";
    cout << "1. Guess the Word\n";
    cout << "2. Unscramble the Word\n";
    cout << "3. Fill in the Blank\n";
    cout << "4. Exit\n";
}
