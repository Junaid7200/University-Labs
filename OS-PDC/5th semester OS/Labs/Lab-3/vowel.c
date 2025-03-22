#include <stdio.h>

int main() {
    char c;
    int isVowel = 0;

    printf("Enter a letter: ");
    scanf(" %c", &c);

    switch (c) {
        case 'a':
        case 'e':
        case 'i':
        case 'o':
        case 'u':
        case 'A':
        case 'E':
        case 'I':
        case 'O':
        case 'U':
            isVowel = 1;
            break;
        default:
            isVowel = 0;
    }

    if (isVowel == 1) {
        printf("%c is a vowel.\n", c);
    } else {
        printf("%c is not a vowel.\n", c);
    }

    return 0;
}
