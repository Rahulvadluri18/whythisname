#include <stdio.h>
#include <string.h>
#define MAX_LEN 1000

void bitStuff(const char *input, char *output) {
    int c = 0;
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        output[j++] = input[i];
        if (input[i] == '1') {
            c++;
            if (c == 5) {
                output[j++] = '0'; // insert a '0' after five consecutive 1s
                c = 0;
            }
        } else {
            c = 0;
        }
    }
    output[j] = '\0';
}

void bitUnstuff(const char *input, char *output) {
    int c = 0;
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        output[j++] = input[i];
        if (input[i] == '1') {
            c++;
            if (c == 5) {
                i++; // skip the stuffed '0'
                c = 0;
            }
        } else {
            c = 0;
        }
    }
    output[j] = '\0';
}

int main() {
    char input[MAX_LEN];
    char stuffed[2 * MAX_LEN];
    char unstuffed[MAX_LEN];

    printf("Enter bit stream: ");
    scanf("%s", input);

    bitStuff(input, stuffed);
    printf("Bit Stuffed: %s\n", stuffed);

    bitUnstuff(stuffed, unstuffed);
    printf("Bit Unstuffed: %s\n", unstuffed);

    return 0;
}
