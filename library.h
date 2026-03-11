#ifndef LIBRARY_H
#define LIBRARY_H

#define MAX_TITLE 100
#define MAX_AUTHOR 50

typedef struct Book {
    int id;
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    int copies;
    struct Book *next;
} Book;

/* linked-list in-memory operations */
Book* load_books(const char *filename);
void save_books(const char *filename, Book *head);
Book* add_book(Book *head, Book *b);
Book* find_book(Book *head, int id);
Book* delete_book(Book *head, int id);
void print_books(Book *head);
void free_list(Book *head);

#endif
