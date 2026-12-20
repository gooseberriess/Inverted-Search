#include<ctype.h>
#include <stdlib.h>
#include <string.h>

#include "app.h"
#include "string_resources.h"
#include "utils.h"

// Creates a new database with all the 27 word indices as NULL.
SDBase * create_db()
{
    SDBase *db = (SDBase *)calloc(1,sizeof(SDBase));

    for (int i=0;i<27;i++)
    {
        db->word_index[i] = NULL;
    }

    return db;
}

// Creates a new file node in the file list.
FList *new_fnode(char filename[FILENAME_SIZE],long frequency_of_word)
{
    FList *fnode = (FList *)calloc(1,sizeof(FList));

    if (fnode == NULL)
    {
        show_error(ERR_INSUF_MEM,true);
    }

    strcpy(fnode->filename,filename);
    fnode->frequency = frequency_of_word;
    fnode->next = NULL;

    return fnode;

}

// Creates a new word node in the word list.
WList *new_wnode(char word[FILENAME_SIZE])
{
    WList *wnode = (WList *)calloc(1,sizeof(WList));
    if (wnode == NULL)
    {
        show_error(ERR_INSUF_MEM,true);
    }
    strcpy(wnode->word,word);
    wnode->no_of_files = 0;
    wnode->flist = NULL;
    wnode->next = NULL;

    return wnode;
}

// Calculates the hash.
int hash_db(char word[WORD_SIZE]) {

    if (word == NULL || word[0] == '\0') // If the word was NULL or nothing, return EMPTY.
        return EMPTY;

    if (isupper(word[0]))
        return word[0] - 'A'; // This is for words that start with uppercase.

    if (islower(word[0]))
        return word[0] - 'a'; // This is for words that start with lowercase

    return 26; // This is for tokens that start with a number or a special character.
}


