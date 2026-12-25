#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "colors.h"
#include "dictionary.h"

static int cmp_str(const void *a, const void *b) {
    const char *str_a = *(const char * const *)a;
    const char *str_b = *(const char * const *)b;
    return strcmp(str_a, str_b);
}


int in_dictionary(const char *word) {
    if (!word) return 0;
    const char **found = (const char **)bsearch(
        &word,
        DICTIONARY,
        DICTIONARY_SIZE,
        sizeof(DICTIONARY[0]),
        cmp_str
    );
    return found != NULL;
}

int count_target(const char *str, char target) {
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == target) {
            count++;
        }
    }
    return count;
}

char toLower(char c){
    if(c>='A' && c<='Z') return c - 'A' + 'a';
    if(c>='a' && c<='z') return c;
    return -1;
}
int main(){
    srand(time(NULL));

    printf(FG_YELLOW BOLD ITALIC UNDERLINE  "W O R D L E\n" RESET);
    printf(FG_RED BOLD "Start guessing!\n" RESET);

    const char* word = DICTIONARY[rand() % DICTIONARY_SIZE];
    int guesses = 0;
    while(1){
        if(guesses>=6){
            printf(FG_RED "You couldn't guess the word!\n");
            printf(FG_CYAN "The word was: " RESET BG_YELLOW BOLD ITALIC "%s\n" RESET, word);
            break;
        }
        char buffer[100];
        printf(FG_BRIGHT_CYAN "Guess: " RESET);
        scanf("%s", buffer);
        int l = strlen(buffer);
        if(l!=5){
            printf(BG_BRIGHT_RED "Wrong amount of letters!\n" RESET);
            continue;
        }
        int flag = 0;
        for(int i=0;i<5;i++){
            buffer[i] = toLower(buffer[i]);
            if(buffer[i] < 0){
                printf(BG_BRIGHT_RED "Invalid word!\n" RESET);
                flag = 1;
            }
        }
        if(flag) continue;
        if(!in_dictionary(buffer)){
            printf(BG_BRIGHT_RED "Word not in dictionary!\n" RESET);
            continue;
        }
        int correct = 0;
        for(int i=0;i<5;i++){
            if(buffer[i]==word[i]){
                correct++;
                printf(BG_BRIGHT_GREEN "%c" RESET, buffer[i]);
            }
            else{
                int count = count_target(word, buffer[i]);
                if(count==0) printf(BG_BRIGHT_RED "%c" RESET, buffer[i]);
                if(count==1) printf(BG_YELLOW "%c" RESET, buffer[i]);
            }
        }
        putchar('\n');
        if(correct==5){
            printf(BG_BRIGHT_GREEN BOLD ITALIC UNDERLINE "Correct!\n" RESET);
            break;
        }
        guesses++;
    }

}
