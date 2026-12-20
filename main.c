#include<stdio.h>
#include<stdio_ext.h>
#include<string.h>

#include "app.h"
#include "string_resources.h"
#include "utils.h"


// Show the help message.
void show_help()
{
    printf("Help Menu");
    printf("\n-------------");
    printf("\n1. Enter the name of each valid file separated by a space and press enter to create a database.");
    printf("\n2. Enter \'-help\' or \'-h\' to display this help message.");
    printf("\n");
}

void start_processing_files(const int argc,char **argv)
{
    SDBase *db = NULL;
    _Bool is_create_database_selected = false;

    char error_messages[argc][1024];
    char valid_files[argc][FILENAME_SIZE];
    int errors_count = 0;
    int valid_files_count = 0;

    for (int i=0;i<argc;i++) {
        error_messages[i][0] = 0;
        valid_files[i][0] = 0;
    }

    do
    {
        // Show a menu to the user and allow the user to select a choice.
        int selection = show_menu("Select your choice among the following options:",6,
            "Create DATABASE",
            "Display DATABASE",
            "Update DATABASE",
            "Search",
            "Save DATABASE",
            "Exit"
            );

        // Evaluate the choice
        switch (selection) {
            case 1:
            {
                // If the database is already created, show that the database exists.
                if (is_create_database_selected)
                {
                    println("INFO: Database already exists.");
                    break;
                }

                // Store the files where the errors were found.
                for (int i=1;i<argc;i++)
                {
                    FILE *file = fopen(argv[i],"r");
                    if (file == NULL) {
                        strcat(error_messages[errors_count],argv[i]);
                        strcat(error_messages[errors_count],": "ERR_FILE);
                        errors_count++;
                        continue;
                    }

                    strcat(valid_files[valid_files_count],argv[i]);
                    ++valid_files_count;


                    fclose(file);
                }

                //Create the database
                create_database(valid_files,valid_files_count,&db);
                is_create_database_selected = true;
                break;
            }
            case 2:
                display_database(db); // Display the database
                break;
            case 3:
            {
                // If the database is not already created, show an error.
                if (!is_create_database_selected)
                {
                    show_error(ERR_DB_NOT_FOUND,false);
                    break;
                }
                // Get the filename of the file from the user.
                char update_filename[FILENAME_SIZE];
                get_filename("Enter the filename to update the database: ",update_filename);
                printf(update_filename);

                // Store the errors in opening the file.
                FILE *file = fopen(update_filename,"r");
                if (file == NULL)
                {
                    strcat(error_messages[errors_count],"");
                    strcat(error_messages[errors_count],update_filename);
                    strcat(error_messages[errors_count],": "ERR_FILE);
                    ++errors_count;
                    break;
                }
                update_database(update_filename,&db); // Update the databse.
                break;
            }
            case 4:
            {
                // Ask the user for the word to search.
                char search_key[WORD_SIZE];
                printf("Enter the word you want to search: ");
                scanf("%s[\n]",search_key);
                __fpurge(stdin);
                search_database(db,search_key); // Search the database.
                break;
            }
            case 5:
            {
                // Ask the user for the filename to save.
                char save_filename[FILENAME_SIZE];
                get_filename("Enter the filename to save the database: ",save_filename);
                save_database(db,save_filename);
                break;
            }
            case 6: // This is the exit case.
            default:
                return;
        }


        // List out the files that were ignored due to an error.
        if (errors_count > 0)
        {
            println("");
            println("ERROR LIST");
            println("------------------");
            for (int i=0;i<errors_count;i++)
            {
                printf("\n%d. %s",i+1,error_messages[i]);
            }
        }

        for (int i=0;i<argc;i++)
        {
            error_messages[i][0] = 0;
            valid_files[i][0] = 0;
        }

        errors_count = 0;
    }while (y_or_n_choice());

    delete_database(&db);
}

int main(int argc, char *argv[])
{
    setvbuf(stdout,NULL,_IONBF,0);
    switch (argc)
    {
        // If there are no arguments show an error.
        case 0:
        case 1:
            println(ERR_NO_ARGS);
            return 1;
        // If there are two arguments, check if the argument is -help or -h. If so, show the help or show the user the menu.
        case 2:
            if (strcmp(argv[1],"-help")==0 || strcmp(argv[1],"-h")==0) {
                show_help();
                return 0;
            }
        default:
            // A menu will be shown to the user for them to select a choice.
            start_processing_files(argc,argv);
    }
    return 0;
}