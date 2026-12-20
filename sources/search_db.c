#include<stdio.h>
#include<string.h>

#include "app.h"
#include "utils.h"
#include "string_resources.h"

void search_database(SDBase *db, char search_key[WORD_SIZE])
{
    // If the database is NULL, then show an error and return from the function.
    if (db == NULL)
    {
        show_error(ERR_DB_NOT_FOUND,false);
    }

    // Get the hash of the term that is being searched.
    int hash = hash_db(search_key);

    // If the hash is empty, just return
    if (hash == EMPTY)
    {
        return;
    }

    // Get the word list at the word index at the specified hash.
    WList *wlist = db->word_index[hash];

    // If the wordlist is NULL, there is no word that starts with the search_key's
    // first alphabet. This obviously means the search key is non-existent within the
    // database. So, inform that the search key is unavailable and return
    // from the function.
    if (wlist == NULL)
    {
        printf("%s : %s", search_key,INFO_TERM_UNAVAILABLE);
        return;
    }

    // At this point there is a word list for the first alphabet of the search key.
    // So, loop through word node in the word list and find if there is a word that
    // matches the search key.
    while (wlist != NULL)
    {
        // Compare the word in word node with the search key.
        if (is_same_word(wlist->word, search_key))
        {
            // If the word is present then display the following :
            printf("\nWord %s is present in %ld files/s\n", search_key, wlist->no_of_files);

            // Then start with the first file in the word node's file list.
            FList *flist = wlist->flist;

            // Loop through each file node in the file list.
            while (flist != NULL)
            {
                // As long as the flist is not NULL, display the files in which the word is
                // appearing and also the
                // frequency of the word's appearence.
                printf("In file: %s %ld time/s\n", flist->filename, flist->frequency);
                flist = flist->next;
            }
            // We have shown all files where this word appears. So, the outer loop must also
            // be exited.
            break;
        }

        // Goto the next word in the word list.
        wlist = wlist->next;
    }
}
