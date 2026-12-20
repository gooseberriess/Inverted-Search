#ifndef INVERTED_SEARCH_UTILS_H
#define INVERTED_SEARCH_UTILS_H

int show_menu(char *menu_title,int list_size,...);
void nounize_word(char *word);
void clear_string(char *str);
_Bool is_empty(char *str);
void get_filename(char *title_message,char *filename);
_Bool is_same_word(char *word1, char *word2);
_Bool y_or_n_choice();

// Messages and Error Functions and Macros

#define JOIN(a,b) a ## b

void println(const char *str);
void show_info(const char *message);
void show_error(const char *message,_Bool quit);

#endif //INVERTED_SEARCH_UTILS_H
