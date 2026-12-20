#include<unistd.h>
#include<stdio.h>
#include<string.h>

#include "app.h"
#include "utils.h"
#include "string_resources.h"

// This function will display the database's contents to the user.
void display_database(SDBase *db)
{
    // If the database is not yet created, show an error to user and return.
    if (db == NULL)
    {
        show_error(ERR_DB_NOT_FOUND,false);
        return;
    }

    // Print the header
    printf("\n[index] [word]\tfile_count file/s File: File_name word_count\n");
    for (int i=0;i<60;i++)
        printf("-");
    printf("\n");

    // Loop through each index and ignore those indices that are NULL.
    for (int i=0;i<27;i++)
    {
        // If an index is NULL skip it.
        if (db->word_index[i]==NULL)
        {
            continue;
        }

        // Store the worlist under the current word index in wlist.
        WList *wlist = db->word_index[i];

        // Loop through each word node in the wordlist under the word index.
        while (1)
        {
            // Print the details of a word to the user.
            printf("[%ld]\t[%s]\t%ld\tfile/s: File : ",i,wlist->word,wlist->no_of_files);

            // Store the file list associated with each word in the word list in flist.
            FList *flist = wlist->flist;

            // Loop through each file node in the file list.
            while (1)
            {
                // Print the file name that is store in each file node and also the frequency stored in that node.
                printf("%s %ld ",flist->filename,flist->frequency);

                // Move to the subsequent file node in the file list until the last node is reached.
                // After reaching the last node simply break out this inner loop.
                if (flist->next!=NULL)
                    flist = flist->next;
                else
                    break;
            }

            // This is within the outer-loop concerning the display of each word in the word list.
            // The details of every word shown to the user must be in subsequent lines on the terminal.
            // So print a \n.
            printf("\n");

            // Move to the next word node in the word list until the last node in the word list is reached.
            // If the last node is reached, simply break out of this loop.
            if (wlist->next!=NULL)
                wlist = wlist->next;
            else
                break;
        }
    }
}

// This function will save the database to a file that is specified by the user.
void save_database(SDBase *db,char filename[FILENAME_SIZE])
{
    // Check if the file already exists, show an error and return this function.
    if (access(filename,F_OK)==0)
    {
        char error_message[300];
        strcpy(error_message,filename);
        strcat(error_message,": ");
        strcat(error_message,ERR_FILE_ALREADY_EXISTS);
        show_error(error_message,false);
        return;
    }

    // Try to open the file.
    FILE *file = fopen(filename,"w");

    // If the file cannot be opened, show an error message and return this function.
    if (file == NULL)
    {
        char error_message[300];
        strcpy(error_message,filename);
        strcat(error_message,": ");
        strcat(error_message,ERR_FILE_NOT_CREATED);
        show_error(error_message,false);
        return;
    }

    // If the database is not created, show an error and return.
    if (db == NULL)
    {
        show_error(ERR_DB_NOT_FOUND,false);
        return;
    }

    // Loop through the 27 word indices. Skip those indices which are NULL.
    for (int i=0;i<27;i++)
    {
        // If a word_index does not have any wordlist under it, simply skip.
        if (db->word_index[i]==NULL)
            continue;

        // Store a reference to the first word node in the word index.
        WList *wlist = db->word_index[i];

        // Loop through each word node in the word index until the last node.
        while (wlist!=NULL)
        {
            // Write the word index to file.
            fprintf(file,"#:%d\n",i);

            // Write the word and the number of files in which this word was found to the file.
            fprintf(file,"%s:%ld:",wlist->word,wlist->no_of_files);

            // Store a reference to the first file node in the instant word node.
            FList *flist = wlist->flist;

            // Loop through each word node until the last word node.
            while (flist!=NULL)
            {
                // Write to the file, the filename in which the word occurs and the frequency of occurrence of that word.
                fprintf(file,"%s:%ld:",flist->filename,flist->frequency);

                // Move to the next file node.
                flist = flist->next;
            }

            // Write a '#' to the file to mark the end of that word index.
            fprintf(file,"#");

            // Write a new line to the file.
            fprintf(file,"\n");

            // Move to the next word node in the word list.
            wlist = wlist->next;
        }
    }

    // Close the file.
    fclose(file);

    // Show a success message.
    println(SUCCESS_DB_SAVED);
}