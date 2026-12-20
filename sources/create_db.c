#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include "app.h"
#include "string_resources.h"
#include "utils.h"

typedef struct {
    char word[WORD_SIZE];
    long frequency;

}WordInfo;


// A function to enumerate all the words in the file.
long create_tokenlist(char *filename, char (**tokens)[WORD_SIZE])
{
    char word[WORD_SIZE];
    FILE *file = fopen(filename, "r");
    long token_count = 0;
    *tokens = NULL;

    if (file == NULL)
    {
        show_error("An error occurred while opening a file.",true);
    }

    // Go through each token in the file until the end of the file.
    while (fscanf(file, "%2047s", word) != EOF)
    {
        // If the tokens variable is null, then this is the first reading of this file.
        // So create a space for the first word.
        if (*tokens == NULL)
        {
            *tokens = calloc(1, sizeof(**tokens)); // Create space for the first word.
            if (*tokens == NULL)
            {
                show_error(ERR_INSUF_MEM,true);
            }
        }
        else // This block will read subsequent words from the file and also create a space for those words.
        {
            // Create space for subsequent words of the file in tokens dynamic array.
            char (*tokens_tmp)[WORD_SIZE] = realloc(*tokens, (token_count + 1) * sizeof(**tokens));

            if (tokens_tmp == NULL)
            {
                show_error(ERR_INSUF_MEM,true);
            }

            *tokens = tokens_tmp;
        }

        nounize_word(word); // Normalize all words by nounizing it.
        strcpy((*tokens)[token_count], word); // Copy the currently read word to the tokens dynamic array.
        ++token_count; // Increase the token count.
    }

    fclose(file); // Close the file.

    return token_count;
}

// This function takes in all the words in the raw tokenlist form and creates a wordlist.
// Duplicate occurrences are deleted each occurrence will count towards the frequency.
long create_wordlist(char (*tokens)[WORD_SIZE],long token_count,WordInfo **wordlist)
{
    // Allocate space for the first word which will be the first token in 'tokens'.
    *wordlist = calloc(1, sizeof(WordInfo));

    // Initially, word_count is set to 0.
    long word_count = 0;

    // If the wordlist is null, show an error and exit the application.
    if (*wordlist == NULL)
    {
        show_error(ERR_INSUF_MEM, true);
    }

    // Traverse through each token in the token count.
    for (long i = 0; i < token_count; i++)
    {
        // The following loop checks if the instant token is already in the wordlist that
        // has been prepared. However, if the word_count is zero, then this is the first time,
        // word list is being prepared. So this loop need not run. Otherwise, it must be run.
        if (word_count != 0)
        {
            // Loop through each word in the wordlist and compare it with the instant token.
            for (long k = 0; k <= word_count; k++)
            {
                // If the instant token exists in the wordlist, then simply quit the entire loop and
                // run the next iteration.
                if (strcmp(tokens[i], (*wordlist)[k].word) == 0)
                    goto end; // Goes to the end of the loop.
            }
        }

        // // If the program reaches this point, it means the instant token is not already on the
        // // word list, so increment the word_count.
        // (word_count)++;

        // If the word_count is 0, it means this is the first time the loop is being run i.e.,
        // we are dealing with the first word in the wordlist, therefore, there is no need to run
        // realloc, as the space for that word is already allocated in the beginning.
        // Otherwise, the following block must be run.
        if (word_count!=0)
        {
            // Place the reallocated space in temporary memory.
            WordInfo *temp = realloc(*wordlist,((word_count) + 1) * sizeof(WordInfo));

            // If the above allocation fails, show an error and exit the application.
            if (temp == NULL)
            {
                show_error(ERR_INSUF_MEM, true);
            }

            // If the reallocation has succeeded, then replace wordlist with temp.
            *wordlist = temp;
        }

        // Copy the instant token to the wordlist
        strcpy((*wordlist)[word_count].word, tokens[i]);

        // Also the initialize the frequency of the word count as 0.
        (*wordlist)[word_count].frequency = 0;

        // This loop checks the number of times the instant token is repeating in the wordlist.
        // For each repetition, increment the frequency.
        for (long j = i; j < token_count; j++)
        {
            if (strcmp((*wordlist)[word_count].word, tokens[j]) == 0)
            {
                ++(*wordlist)[word_count].frequency;
            }
        }

        // Increment the word count.
        ++word_count;

        end:
            ;

    }

    return word_count;
}

// This function adds a file to the filelist of a particular word.
// This function returns true, if a new file name was added to the file list. This means this is the first time
// that word was found in that file.
// This function returns false, if no new file name was added to the file list.
_Bool addto_filelist(FList **filelist,char *filename,int frequency_of_word)
{

    if (filelist == NULL)
    {
        show_error(ERR_MEM_NULL,true);
    }
    // Copy the pointer of the file list to a local pointer.
    FList *flist = *filelist;

    // If the file list is NULL, then create a new node and add then put the
    // filename to that node.
    if (flist == NULL)
    {
        flist = new_fnode(filename,frequency_of_word);
        *filelist = flist;
    }
    else
    {
        // If the file list is non-NULL, then traverse through the file list :
        while (1)
        {
            // If any node in the file list has a filename that is the same as the given
            // filename, then, increment the frequency counter and return.
            if (strcmp(flist->filename, filename) == 0)
            {
                //++flist->frequency;
                return false;
            }

            // At this point we have come to the end of the file list. So create a new node
            // and return.
            if (flist->next == NULL)
            {
                flist->next = new_fnode(filename,frequency_of_word);
                //*filelist = flist;
                return true;
            }

            // This line traverses through the file list.
            // Note that , this line is executed only if the subsequent node in the list
            // is non-NULL.
            flist = flist->next;
        }
    }
}

// This function adds a word to the wordlist under each word_index.
WList *addto_wordlist(WList **wordlist,char *word)
{
    // If wordlist pointer is itself NULL, show an error and stop the application.
    if (wordlist == NULL)
    {
        show_error(ERR_MEM_NULL,true);
    }

    // Copy the pointer of the wordlist to a local pointer.
    WList *wlist = *wordlist;

    // If the wordlist (wlist) is NULL, that means the word list is empty which in turn means
    // there is nothing in that specific word index. So create a new node in that word index.
    // Then return that node.
    if (wlist == NULL)
    {
        wlist = new_wnode(word);
        *wordlist = wlist;
        return wlist;
    }

    // If this loop is executed, that means, the specific word index is non-NULL so traverse
    // each node in the word list under that word index :
    while (1)
    {
        // If the word that we want to put in the wordlist is already existing, no need to
        // create a new node in that word list, simply return the node that contains this instant
        // word from that list.
        if (strcmp(wlist->word,word)==0)
        {
            return wlist;
        }


        // At this point we have reached the end of the wordlist. Which means the word we are
        // adding into wordlist was not already on the list. In this case, create a new node at the
        // end of the list and then return that node.
        if (wlist->next == NULL)
        {
            wlist->next = new_wnode(word);
            //*wordlist = wlist;

            // Return the newly created node.
            return wlist->next;
        }

        // This statement traverses through the list.
        // Note that, this statement is only executed if the subsequent node in the list
        // is non-NULL.
        wlist = wlist->next;
    }
}

// This function creates the wordlist database.
void create_database(char file_names[][FILENAME_SIZE],int no_of_files, SDBase **db)
{
    // If there are no files to process, simply return.
    if (no_of_files == 0)
    {
        return;
    }

    // If the database is NULL, then create a new database.
    if (*db==NULL)
    {
        *db = create_db();
    }
    else
    {
        show_info(INFO_DB_AVAILABLE);
        return;
    }

    // Read each file that is referred to under file_names[] until no_of_files is reached.
    for (int i=0;i<no_of_files;i++)
    {
        char (*tokens)[WORD_SIZE]; // This is where all the tokens in the instant file stored.
        WordInfo *wordlist = NULL; // This is where the final word list is stored.

        // Enumerate the list of all tokens from the file and put it in 'tokens'.
        // Then return the total number of tokens in that file.
        long token_count = create_tokenlist(file_names[i],&tokens);

        // Enumerate the list of all words created from the tokens and put it in the word list.
        // Then return the total number of words created using those tokens.
        long word_count = create_wordlist(tokens,token_count,&wordlist);

        // Go through each word in the wordlist until word_count is reached.
        for (int j=0;j<=word_count;j++)
        {
            // Calculate the hash of the instant word from the word list.
            int hash = hash_db(wordlist[j].word);

            // If a valid hash is not returned, then the string is either null or empty.
            if (hash == EMPTY)
                continue;

            // If the frequency is 0, this value is garbage. So, skip this iteration.
            if (wordlist[j].frequency == 0)
                continue;

            // Add the word to the word node of the wordlist at a word index.
            // Also get the word node.
            WList *word_node = addto_wordlist(&(*db)->word_index[hash],wordlist[j].word);

            // Using the word node that was retrieved in the above statement,
            // add the filename to the file list of that word node.
            _Bool is_first_entry = addto_filelist(&word_node->flist,file_names[i],wordlist[j].frequency);

            // If this is the first time the current word is found in this file, increment the counter of the number of files.
            if (is_first_entry)
            {
                word_node->no_of_files++;
            }

        }

        // Free the wordlist and token list.
        free(wordlist);
        free(tokens);
    }

    // Show the success message for the files that were used to create the database.
    println(SUCCESS_DB_CREATED);
    for (int i=0;i<no_of_files;i++)
    {
        if (i!=(no_of_files-1))
            printf("%s, ",file_names[i]);
        else
            printf("%s",file_names[i]);
    }

}

// This function updates the wordlist database.
void update_database(char filename[FILENAME_SIZE],SDBase **db)
{
    if (db == NULL || *db == NULL)
    {
        show_error(ERR_DB_NOT_FOUND,false);
        return;
    }

    char (*tokens)[WORD_SIZE]; // This is where all the tokens in the instant file stored.
    WordInfo *wordlist = NULL; // This is where the final word list is stored.

    // Enumerate the list of all tokens from the file and put it in 'tokens'.
    // Then return the total number of tokens in that file.
    long token_count = create_tokenlist(filename,&tokens);

    // Enumerate the list of all words created from the tokens and put it in the word list.
    // Then return the total number of words created using those tokens.
    long word_count = create_wordlist(tokens,token_count,&wordlist);

    // Go through each word in the wordlist until word_count is reached.
    for (int j=0;j<=word_count;j++)
    {
        // Calculate the hash of the instant word from the word list.
        int hash = hash_db(wordlist[j].word);

        // If a valid hash is not returned, then the string is either null or empty.
        if (hash == EMPTY)
            continue;

        // Add the word to the word node of the wordlist at a word index.
        // Also get the word node.
        WList *word_node = addto_wordlist(&(*db)->word_index[hash],wordlist[j].word);

        // Using the word node that was retrieved in the above statement,
        // add the filename to the file list of that word node.
        _Bool is_first_entry = addto_filelist(&word_node->flist,filename,wordlist[j].frequency);

        // If this is the first time the current word is found in this file, increment the counter of the number of files.
        if (is_first_entry)
        {
            word_node->no_of_files++;
        }

    }

    // Free the wordlist and token list.
    free(wordlist);
    free(tokens);

    println(SUCCESS_DB_UPDATED);
    printf("%s into file linked list.",filename);
    printf("\nSuccessful : Creation of DATABASE for file: %s",filename);
}

