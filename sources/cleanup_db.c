#include<stdio.h>
#include<stdlib.h>

#include "app.h"

void delete_database(SDBase **db)
{
    if (db == NULL || *db == NULL)
        return;

    // Move across each of the filled word indices.
    for (int i=0;i<27;i++)
    {
        // If a word index is no word list, then this block should not execute. Otherwise, the following block executes :
        if ((*db)->word_index[i]!=NULL)
        {
            // Get the first word node of the word index.
            WList *wlist = (*db)->word_index[i];

            // Loop through each word node until the last word node.
            while (wlist!=NULL)
            {
                // Get the first file node in this word node. This is the target file node for now.
                FList *target = wlist->flist;

                // Loop through each file node until the last file node.
                while (target!=NULL)
                {
                    // Copy the reference to the subsequent file node to the target file node.
                    FList *tmp = target->next;

                    // Free the file node that is pointed to by target.
                    free(target);

                    // Now assign target the subsequent file node.
                    target = tmp;
                }

                // Take a copy of the reference to the next word node and store it in tmp.
                WList *tmp = wlist->next;

                // Free the word node.
                free(wlist);

                // Now point wlist to next word node.
                wlist = tmp;
            }
        }
    }
}