#include <stdio.h>
#include <stdio_ext.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>

#include "app.h"
#include "utils.h"



void println(const char *str) {
    printf("\n%s",str);
}

// A function to show menu.
int show_menu(char *menu_title,int list_size, ...)
{
    // menuTitle is the title of the menu.
    // listSize is the number of choices available.
    va_list args;
    va_start(args, list_size);
    char choice[100]; // A variable to store the choice entered by the user.
    int finalChoice = -1; // A variable to store the final choice determined from the choice that the user entered.

    printf("\n%s\n",menu_title); // Display the menu title.

    // List out the choices in the menu.
    for (int i = 0; i < list_size; i++)
    {
        printf("%d. %s\n", i + 1,va_arg(args, char*));
    }

    // Ask for the choice from the user.
    ask_choice:
        printf("Enter your choice: ");
    scanf("%s", choice);
    __fpurge(stdin);
    finalChoice = atoi(choice);

    // Check if the choice entered by the user is valid. If the choice is less than 1 or greater than the maximum available choices, it is invalid.
    // If the choice is invalid, ask the user to re-enter a correct choice.
    if (finalChoice < 1 || finalChoice > list_size)
    {
        printf("You have not selected a valid choice. Try again.\n");
        goto ask_choice;
    }

    va_end(args);

    // Return the choice to the caller.
    return finalChoice;
}

void get_filename(char *title_message,char *filename)
{
    char filename_local[FILENAME_SIZE];
    printf(title_message);
    scanf("%s[\n]",filename_local);
    __fpurge(stdin);
    strcpy(filename,filename_local);
}

// This function converts every word into a word as if it was a proper noun.
// For example, start -> Start.
void nounize_word(char *word)
{
    for (int i=0;word[i]!='\0';i++)
    {
        if (i==0)
            word[i] = toupper(word[i]);
        else
            word[i] = tolower(word[i]);
    }
}

// This function checks if two words are actually the same.
_Bool is_same_word(char *word1, char *word2)
{
    int i = 0;

    // Loop through each character in both words, if one of the character's don't match, then the words are not the same.
    for (;word1[i]!='\0';i++)
    {
        if (toupper(word1[i])!=toupper(word2[i]))
            return false;
    }

    // If word2 is longer than word1 but still all characters in word1 and word2 matched, then both words are not the same.
    if (word2[i]!='\0')
        return false;

    return true;
}

// This function shows to the user, if the application must continue or exit. Base on the user's input a
// boolean value will be returned.
_Bool y_or_n_choice()
{
    char user_choice = 'Y'; // Default choice.

    choice:
    println("Do you want to continue ?");
    println("Enter y/Y to continue and n/N to discontinue ");
    scanf("%c",&user_choice);
    __fpurge(stdin);

    // If the choices are 'Y' or 'y', then a true is returned.
    // If the choices are 'N' or 'n', then a false is returned.
    // If the user's choice is none of those inputs then, the function asks the user to enter a valid choice.
    // Until a valid choice is provided, this function will not return.
    switch (user_choice)
    {
        case 'Y':
        case 'y':
            return true;
        case 'N':
        case 'n':
            return false;
        default:
            println("You did not select a valid choice. Please try again...");
            goto choice;
    }
}

void clear_string(char *str)
{
    memset(str,'\0',WORD_SIZE);
}

_Bool is_empty(char *str)
{
    if (str == NULL || (strlen(str)==0))
        return 1;
    else
        return 0;
}

void show_error(const char *message,_Bool quit)
{
    if (!quit) {
        printf("ERROR : %s\n",message);
    }
    else {
        printf("ERROR : %s\n",message);
        printf("The application cannot proceed with this error and will exit.....");
        exit(1);
    }
}

void show_info(const char *message)
{
    printf("INFO: %s\n",message);
}