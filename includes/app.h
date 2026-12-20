#ifndef INVERTED_SEARCH_APPLICATION_H
#define INVERTED_SEARCH_APPLICATION_H

#include<stdbool.h>

#define WORD_SIZE 2048
#define FILENAME_SIZE 4096
#define EMPTY -1

// This struct is for a linked list of filenames in which a specific word occurs. It also
// holds the no. of occurrences of a word in that particular file.
typedef struct FList{
    char filename[FILENAME_SIZE]; // File name of each file in the list.
    long frequency; // The number of times a word appears in this file
    struct FList *next; // The subsequent file in the filelist.
}FList;

// This struct is for a linked list of words which share the same first alphabet.
// Each node consists of the word, ths list of files where the word occurs and a link
// to the subsequent word in the list of words.
typedef struct WList{
    char word[WORD_SIZE]; // The actual word.
    long no_of_files; // The number of files in which this word appears.
    FList *flist; // The list of files that has this word.
    struct WList *next; // The next word is wordlist.
}WList;

// This is a struct that holds a list of 27 linked lists :
// word[0] -> 'A' or 'a'
// word[1] -> 'B' or 'b'
// ......
// ......
// ......
// ......
// word[25] -> 'Z' or 'z'
// word[26] -> '1','2','3',...numbers.....,'@', '#', '$'....special characters....
typedef struct {
    WList *word_index[27]; // All words in alphabetical order and then numbers and special characters.
}SDBase;

void create_database(char filenames[][FILENAME_SIZE],int no_of_files,SDBase **db);
void display_database(SDBase *db);
void save_database(SDBase *db,char filename[FILENAME_SIZE]);
void update_database(char filename[FILENAME_SIZE],SDBase **db);
void search_database(SDBase *db,char search_key[WORD_SIZE]);
void delete_database(SDBase **db);

int hash_db(char word[WORD_SIZE]);
SDBase* create_db();

FList *new_fnode(char filename[FILENAME_SIZE],long frequency_of_word);
WList *new_wnode(char word[FILENAME_SIZE]);


// The error list functions
typedef struct EList {
    char message[500];
    struct EList *next;
}EList;


#endif //INVERTED_SEARCH_APPLICATION_H