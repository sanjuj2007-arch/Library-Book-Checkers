#include <stdio.h>

int main(void) {
    const char *books[10] = {"Clean Code", "The Hobbit", "Wings of Fire", "The Alchemist",
        "Data Structures in C", "Computer Networks", "Database Systems",
        "Operating System Concepts", "Java Programming", "Python Basics"};
    for (int i = 0; i < 10; i++)
        printf("%d  %s\n", 101 + i, books[i]);
    return 0;
}
