#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

//Create Word Node Struct, use linked list
typedef struct WordNode{
    char* word;
    struct WordNode* next;
}WordNode;


//----------Function Prototypes------------//
WordNode* loadWords(char *filename);
void freeWordList(WordNode *head);
char* selectRandomWord(WordNode *head,int targetLength);
void playGame(char *word, int maxMisses);
int alreadyGussed(char c, char *guesses);
int chooseDifficulty();


//Main function for program to work
int main(){

    printf("===========================================\n");
    printf("     W E L C O M E   T O   H A N G M A N\n");
    printf("===========================================\n\n");
    printf("Rules:\n");
    printf("- You can only guess one letter at a time.\n");
    printf("- Repeated guesses won't be forgiven.\n");
    printf("- Too many wrong guesses, game over.\n\n");

    printf("Good Luck! Let the game begin!\n");
    printf("-------------------------------------\n");

    int maxMisses = chooseDifficulty();
     char filename[] = "words.txt";
    int targetLength;
   

    printf("\nEnter desired word length: ");
    scanf("%d",&targetLength);


    WordNode* wordList = loadWords(filename);

    if(!wordList){
        printf("No words of given length found.\n");
        return 1;
    }

    char* word = selectRandomWord(wordList,targetLength); // select random word based on target length

    if(!word){
        printf("Word can't be selected.\n");
        freeWordList(wordList); // free the memory
        return 1;
    }

    playGame(word,maxMisses); // call core function for game logic

    free(word); //word is dynamically allocated so free 
    freeWordList(wordList); // same for word list

  return 0;
}



//Function to read words from a file but just once.
WordNode* loadWords(char* filename){
    FILE* file = fopen(filename,"r");

    if(!file){
        printf("File can't be opened.\n");
        return NULL;
    }

    WordNode* head = NULL;
    WordNode* tail = NULL;
    char buffer[256];

    while(fscanf(file,"%255s",buffer) == 1){
        WordNode* newWord = (WordNode*)malloc(sizeof(WordNode));

        newWord->word = strdup(buffer);
        newWord->next = NULL;

        if(head == NULL){
            head = newWord;
        }else{
            tail->next = newWord;
        }

        tail = newWord; 
    }

    fclose(file);
    return head;
}

//Function to free the allocated memory, so that memory leakage won't happen
void freeWordList(WordNode* head){
    WordNode* temp;
    while(head){
        temp = head;
        head = head->next;
        free(temp->word); // word is also dynamically allocated (strdup) so free.
        free(temp);
    }
}

//Function to select a random word from a file based on desired length
char* selectRandomWord(WordNode* head,int targetLength){
    int count = 0;
    WordNode* temp = head;
    while(temp){
        if(strlen(temp->word) == targetLength){
            count++; // see how many words are there with desired target length
        }
        temp = temp->next;
    }

    if(count == 0){
        return NULL;
    }

    srand((unsigned int)time(NULL));
    int index = rand() % count; // generate random index 

    temp = head;
    int matchIndex = 0;

    //Loop again, if we found a word with desired length, check again if matchIndex is equal to index
    //if index = 14, and targetLength = 3, when we find word of length 3, we matchIndex++ so that eventually it will find 14's word with length of 3
    while(temp){
        if((int)strlen(temp->word) == targetLength){
            if(matchIndex == index){
                return strdup(temp->word);
            }
            matchIndex++;
        }
        temp = temp -> next;
    }

    return NULL;
}

//A function for checking if the user guessed same letter already
int alreadyGussed(char c, char *guesses){
    for(int i = 0; i< strlen(guesses); i++){
        if(guesses[i] == c){
            return 1;
        }
    }

    return 0;
}


//Core function of Game logic
void playGame(char* word, int maxMisses){

    int len = (int)strlen(word);

    char* display = (char*)malloc(len + 1); //output display like _____

    char guesses[256] = ""; //User's guesses 

    int misses = 0;


    for(int i = 0; i < len; i++){
        display[i] = '_';
    }

    display[len] = '\0';

    while(misses < maxMisses && strcmp(display,word) != 0){
        
        printf("\nWord: %s\n",display);
        
        printf("Misses (%d/%d): Guessed letters: %s\n",misses,maxMisses,guesses); 
        
        printf("Enter a letter: ");

        char guess;
        scanf(" %c",&guess);
        guess = (char)tolower(guess);
        
        //Check if the letter is alphabetic.
        if(!isalpha(guess)){
            printf("Please enter a valid letter.\n");
            continue;
        }

        //Check if the letter is already guessed or not.
        if(alreadyGussed(guess,guesses)){
            printf("You already guessed '%c'. Try a different letter.\n",guess);
            continue;
        }

        strncat(guesses,&guess,1); //Concatenate the guess with guesses string.

        //Loop for displaying the guessed letters, all of them.
        int found = 0;
        for(int i = 0; i < len; i++){
            if(word[i] == guess){
                display[i] = guess;
                found = 1;
            }
        }

        if(!found){
            misses++;
        }
    }

    if(strcmp(display,word) == 0){
        printf("\nCongratulations! You guessed the word: %s\n",word);
    }
    else{
        printf("\nGame Over! The correct word was: %s\n",word);
    }

}

int chooseDifficulty() {
    int maxMisses = 10;  // default
    int choice;

    while (1) {
        printf("\nChoose the allowed number of misses (DIFFICULTY):\n");
        printf("  1. Easy       (10 guesses)\n");
        printf("  2. Moderate   (8 guesses)\n");
        printf("  3. Hard       (5 guesses)\n");
        printf("  4. Fatality   (3 guesses)\n");
        printf("  5. Impossible (1 guess)\n");
        printf("  6. Custom number of guesses\n");
        printf("  Enter your choice (1-6): ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); 
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                maxMisses = 10;
                break;
            case 2:
                maxMisses = 8;
                break;
            case 3:
                maxMisses = 5;
                break;
            case 4:
                maxMisses = 3;
                break;
            case 5:
                maxMisses = 1;
                break;
            case 6:
                printf("Enter custom number of guesses (1-50): ");
                if (scanf("%d", &maxMisses) != 1 || maxMisses < 1 || maxMisses > 50) {
                    while (getchar() != '\n');
                    printf("Invalid number. Using default (10).\n");
                    maxMisses = 10;
                }
                break;
            default:
                printf("Invalid choice. Please enter a number from 1 to 6.\n");
                continue;
        }

        break; 
    }

    return maxMisses;
}
