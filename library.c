#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"

Book* load_books(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return NULL;
    Book tmp;
    Book *head = NULL, *tail = NULL;
    while (fread(&tmp, sizeof(Book), 1, fp) == 1) {
        Book *node = malloc(sizeof(Book));
        if (!node) { perror("malloc"); exit(1); }
        *node = tmp;
        node->next = NULL;
        if (!head) head = tail = node;
        else { tail->next = node; tail = node; }
    }
    fclose(fp);
    return head;
}

void save_books(const char *filename, Book *head) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) { perror("fopen"); return; }
    for (Book *p = head; p; p = p->next) {
        Book tmp = *p;
        tmp.next = NULL; /* don't write pointer */
        fwrite(&tmp, sizeof(Book), 1, fp);
    }
    fclose(fp);
}

Book* add_book(Book *head, Book *b) {
    Book *node = malloc(sizeof(Book));
    if (!node) { perror("malloc"); exit(1); }
    *node = *b;
    node->next = NULL;
    if (!head) return node;
    Book *p = head;
    while (p->next) p = p->next;
    p->next = node;
    return head;
}

Book* find_book(Book *head, int id) {
    for (Book *p = head; p; p = p->next) {
        if (p->id == id) return p;
    }
    return NULL;
}

Book* delete_book(Book *head, int id) {
    Book *p = head, *prev = NULL;
    while (p) {
        if (p->id == id) {
            if (!prev) head = p->next;
            else prev->next = p->next;
            free(p);
            return head;
        }
        prev = p; p = p->next;
    }
    return head;
}

void print_books(Book *head) {
    if (!head) { printf("No books found.\n"); return; }
    printf("ID\tTitle\tAuthor\tCopies\n");
    printf("------------------------------------------------------------\n");
    for (Book *p = head; p; p = p->next) {
        printf("%d\t%s\t%s\t%d\n", p->id, p->title, p->author, p->copies);
    }
}

void free_list(Book *head) {
    while (head) {
        Book *t = head;
        head = head->next;
        free(t);
    }
}
