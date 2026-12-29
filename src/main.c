#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define N 10

const char *books[N] = {"Clean Code", "The Hobbit", "Wings of Fire", "The Alchemist",
    "Data Structures in C", "Computer Networks", "Database Systems",
    "Operating System Concepts", "Java Programming", "Python Basics"};
int issued[N];

void load(void) {
    FILE *f = fopen("loans.txt", "r");
    if (!f) return;
    for (int i = 0; i < N; i++) issued[i] = (fgetc(f) == '1');
    fclose(f);
}

int save(void) {
    FILE *f = fopen("loans.txt", "w");
    if (!f) return 0;
    for (int i = 0; i < N; i++) fputc(issued[i] ? '1' : '0', f);
    return fclose(f) == 0;
}

/* reads one line and removes spaces at both ends */
int read_line(const char *prompt, char *s, int size) {
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(s, size, stdin)) return 0;
    int start = 0, end = strlen(s);
    while (end > 0 && isspace((unsigned char)s[end - 1])) s[--end] = '\0';
    while (isspace((unsigned char)s[start])) start++;
    memmove(s, s + start, strlen(s + start) + 1);
    return 1;
}

int same(const char *a, const char *b) {
    while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b)) { a++; b++; }
    return *a == '\0' && *b == '\0';
}

int find_book(const char *query) {
    char id[8];
    for (int i = 0; i < N; i++) {
        sprintf(id, "%d", 101 + i);
        if (strcmp(query, id) == 0 || same(query, books[i])) return i;
    }
    return -1;
}

void list_books(void) {
    int count = 0;
    printf("Available books\n");
    for (int i = 0; i < N; i++)
        if (!issued[i]) { printf("%d  %s\n", 101 + i, books[i]); count++; }
    printf("Available: %d of %d\n", count, N);
}

int main(void) {
    char choice[20], query[100];
    load();
    printf("LIBRARY BOOK CHECKER\n");
    while (1) {
        printf("1 List available  2 Search  3 Issue  4 Return  5 Exit\n");
        if (!read_line("Choice: ", choice, sizeof choice)) break;
        if (strcmp(choice, "1") == 0) { list_books(); continue; }
        if (strcmp(choice, "5") == 0) { printf("Goodbye.\n"); break; }
        if (strcmp(choice, "2") && strcmp(choice, "3") && strcmp(choice, "4")) {
            printf("Choose 1 to 5.\n");
            continue;
        }
        if (!read_line("Book ID or title: ", query, sizeof query)) break;
        if (query[0] == '\0') { printf("Enter a book ID or title.\n"); continue; }
        int i = find_book(query);
        if (i < 0) { printf("Book not found.\n"); continue; }
        int id = 101 + i;
        if (choice[0] == '2')
            printf("%d  %s - %s\n", id, books[i], issued[i] ? "Issued" : "Available");
        else if (choice[0] == '3' && issued[i])
            printf("%s is already issued.\n", books[i]);
        else if (choice[0] == '4' && !issued[i])
            printf("%s is already available.\n", books[i]);
        else {
            issued[i] = !issued[i];
            if (!save()) { issued[i] = !issued[i]; printf("Could not save.\n"); }
            else printf("%s: %d  %s\n", issued[i] ? "Issued" : "Returned", id, books[i]);
        }
    }
    return 0;
}
