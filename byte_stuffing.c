#include <stdio.h>
#include <string.h>

char stuffed[1000];
char destuffed[1000];
const char FLAG[] = "FLAG";
const char ESC[]  = "ESC";

void byteStuffing(const char input[]) {
    stuffed[0] = '\0';  // initialize
    strcat(stuffed, FLAG); // starting frame delimiter

    int i = 0;
    int in_len = strlen(input);
    while (i < in_len) {
        // If payload contains FLAG
        if (i + strlen(FLAG) <= in_len &&
            strncmp(&input[i], FLAG, strlen(FLAG)) == 0) {
            strcat(stuffed, ESC);
            strcat(stuffed, FLAG);
            i += strlen(FLAG);
        }
        // If payload contains ESC
        else if (i + strlen(ESC) <= in_len &&
                 strncmp(&input[i], ESC, strlen(ESC)) == 0) {
            strcat(stuffed, ESC);
            strcat(stuffed, ESC);
            i += strlen(ESC);
        }
        // Otherwise copy single char
        else {
            int len = strlen(stuffed);
            stuffed[len] = input[i];
            stuffed[len + 1] = '\0';
            i++;
        }
    }

    strcat(stuffed, FLAG); // ending frame delimiter
    printf("After Stuffing: %s\n", stuffed);
}

void byteDestuffing() {
    destuffed[0] = '\0'; // initialize

    int start = strlen(FLAG);
    int end = strlen(stuffed) - strlen(FLAG); // index just after last payload char
    int i = start;
    while (i < end) {
        // If we see ESC in stuffed payload
        if (i + strlen(ESC) <= end && strncmp(&stuffed[i], ESC, strlen(ESC)) == 0) {
            i += strlen(ESC); // skip ESC marker

            // If next is FLAG => this was ESC+FLAG => output FLAG
            if (i + strlen(FLAG) <= end && strncmp(&stuffed[i], FLAG, strlen(FLAG)) == 0) {
                strcat(destuffed, FLAG);
                i += strlen(FLAG);
            }
            // If next is ESC => this was ESC+ESC => output ESC
            else if (i + strlen(ESC) <= end && strncmp(&stuffed[i], ESC, strlen(ESC)) == 0) {
                strcat(destuffed, ESC);
                i += strlen(ESC);
            }
            else {
                // Unexpected sequence after ESC: treat as error or copy literal (here we copy literal)
                int len = strlen(destuffed);
                destuffed[len] = stuffed[i];
                destuffed[len + 1] = '\0';
                i++;
            }
        } else {
            // Normal char copy
            int len = strlen(destuffed);
            destuffed[len] = stuffed[i];
            destuffed[len + 1] = '\0';
            i++;
        }
    }
    printf("After Destuffing: %s\n", destuffed);
}

int main() {
    char input[200];
    printf("Enter input: ");
    if (scanf("%199s", input) != 1) {
        printf("Input error\n");
        return 1;
    }

    byteStuffing(input);
    byteDestuffing();

    return 0;
}
