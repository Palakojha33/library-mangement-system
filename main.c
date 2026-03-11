#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"

const char *DB_FILE = "books.dat";

int read_int() {
    char buf[32];
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    return atoi(buf);
}

void add_book_menu(Book **head) {
    Book b;
    printf("Enter Book ID: ");
    b.id = read_int();
    if (find_book(*head, b.id)) {
        printf("Book with ID %d already exists.\n", b.id);
        return;
    }
    printf("Enter Title: ");
    fgets(b.title, MAX_TITLE, stdin);
    b.title[strcspn(b.title, "\n")] = '\0';
    printf("Enter Author: ");
    fgets(b.author, MAX_AUTHOR, stdin);
    b.author[strcspn(b.author, "\n")] = '\0';
    printf("Enter number of copies: ");
    b.copies = read_int();
    b.next = NULL;
    *head = add_book(*head, &b);
    printf("Book added successfully.\n");
}

void display_menu(Book *head) {
    print_books(head);
}

void search_menu(Book *head) {
    printf("Enter Book ID to search: ");
    int id = read_int();
    Book *b = find_book(head, id);
    if (b) {
        printf("Found - ID: %d\nTitle: %s\nAuthor: %s\nCopies: %d\n", b->id, b->title, b->author, b->copies);
    } else printf("Book with ID %d not found.\n", id);
}

void update_menu(Book *head) {
    printf("Enter Book ID to update: ");
    int id = read_int();
    Book *b = find_book(head, id);
    if (!b) { printf("Not found.\n"); return; }
    printf("Enter new Title (leave blank to keep): ");
    char tmp[MAX_TITLE];
    fgets(tmp, MAX_TITLE, stdin);
    if (tmp[0] != '\n') {
        tmp[strcspn(tmp, "\n")] = '\0';
        strncpy(b->title, tmp, MAX_TITLE);
    }
    printf("Enter new Author (leave blank to keep): ");
    fgets(tmp, MAX_AUTHOR, stdin);
    if (tmp[0] != '\n') {
        tmp[strcspn(tmp, "\n")] = '\0';
        strncpy(b->author, tmp, MAX_AUTHOR);
    }
    printf("Enter new copies (-1 to keep): ");
    int c = read_int();
    if (c >= 0) b->copies = c;
    printf("Updated successfully.\n");
}

void delete_menu(Book **head) {
    printf("Enter Book ID to delete: ");
    int id = read_int();
    if (!find_book(*head, id)) { printf("Not found.\n"); return; }
    *head = delete_book(*head, id);
    printf("Deleted successfully.\n");
}

void issue_menu(Book *head) {
    printf("Enter Book ID to issue: ");
    int id = read_int();
    Book *b = find_book(head, id);
    if (!b) { printf("Not found.\n"); return; }
    if (b->copies <= 0) { printf("No copies available.\n"); return; }
    b->copies--;
    printf("Issued successfully. Remaining copies: %d\n", b->copies);
}

void return_menu(Book *head) {
    printf("Enter Book ID to return: ");
    int id = read_int();
    Book *b = find_book(head, id);
    if (!b) { printf("Not found.\n"); return; }
    b->copies++;
    printf("Returned successfully. Copies: %d\n", b->copies);
}

int main() {
    Book *head = load_books(DB_FILE);
    int choice;
    while (1) {
        printf("\n*** Library Management System ***\n");
        printf("1. Add Book\n2. Display All Books\n3. Search Book by ID\n4. Update Book\n5. Delete Book\n6. Issue Book\n7. Return Book\n8. Exit\n");
        printf("Enter choice: ");
        choice = read_int();
        switch (choice) {
            case 1: add_book_menu(&head); break;
            case 2: display_menu(head); break;
            case 3: search_menu(head); break;
            case 4: update_menu(head); break;
            case 5: delete_menu(&head); break;
            case 6: issue_menu(head); break;
            case 7: return_menu(head); break;
            case 8:
                save_books(DB_FILE, head);
                free_list(head);
                printf("Exiting... Data saved to %s\n", DB_FILE);
                exit(0);
            default: printf("Invalid choice. Try again.\n"); break;
        }
    }
    return 0;
}
