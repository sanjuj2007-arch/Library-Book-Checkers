#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const char *books[10] = {"Clean Code", "The Hobbit", "Wings of Fire", "The Alchemist",
        "Data Structures in C", "Computer Networks", "Database Systems",
        "Operating System Concepts", "Java Programming", "Python Basics"};
    char query[20];
    printf("Book ID: ");
    fflush(stdout);
    if (!fgets(query, sizeof query, stdin)) return 0;
    int id = atoi(query);
    if (id >= 101 && id <= 110)
        printf("Found: %d  %s\n", id, books[id - 101]);
    else
        printf("Book not found.\n");
    return 0;
}
