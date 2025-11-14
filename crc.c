#include <stdio.h>
#include <string.h>
char exor(char a, char b) {
    return (a == b) ? '0' : '1';
}
void crc(char data[], char key[]) {
    int datalen = strlen(data);
    int keylen = strlen(key);
    for (int i = 0; i < keylen - 1; i++)
        data[datalen + i] = '0';
    data[datalen + keylen - 1] = '\0';
    int codelen = datalen + keylen - 1;
    char temp[20], rem[20];
    for (int i = 0; i < keylen; i++)
        rem[i] = data[i];
    for (int j = keylen; j <= codelen; j++) {
        for (int i = 0; i < keylen; i++)
            temp[i] = rem[i];
        if (rem[0] == '0') {
            for (int i = 0; i < keylen - 1; i++)
                rem[i] = temp[i + 1];
        } else {
            for (int i = 0; i < keylen - 1; i++)
                rem[i] = exor(temp[i + 1], key[i + 1]);
        }
        if (j != codelen)
            rem[keylen - 1] = data[j];
        else
            rem[keylen - 1] = '\0';
    }
    for (int i = 0; i < keylen - 1; i++)
        data[datalen + i] = rem[i];
    data[codelen] = '\0';
    printf("CRC = %s\n", rem);
    printf("Dataword with CRC (codeword) = %s\n", data);
}
int checkCRC(char received[], char key[]) {
    int len = strlen(received);
    int keylen = strlen(key);
    char rem[20], temp[20];
    for (int i = 0; i < keylen; i++)
        rem[i] = received[i];
    for (int j = keylen; j <= len; j++) {
        for (int i = 0; i < keylen; i++)
            temp[i] = rem[i];
        if (rem[0] == '0') {
            for (int i = 0; i < keylen - 1; i++)
                rem[i] = temp[i + 1];
        } else {
            for (int i = 0; i < keylen - 1; i++)
                rem[i] = exor(temp[i + 1], key[i + 1]);
        }
        if (j != len)
            rem[keylen - 1] = received[j];
        else
            rem[keylen - 1] = '\0';
    }
    for (int i = 0; i < keylen - 1; i++)
        if (rem[i] != '0')
            return 0;
    return 1;
}
int main() {
    char key[20], data[40], received[40];
    printf("Enter the data: ");
    scanf("%s", data);
    printf("Enter the key: ");
    scanf("%s", key);
    crc(data, key);
    printf("\nEnter received data (data + CRC): ");
    scanf("%s", received);
    if (checkCRC(received, key)) {
        printf("No error detected in received data.\n");
        printf("Data is: %c%c%c%c\n", received[0], received[1], received[2], received[3]);
    } else {
        printf("Error detected in received data.\n");
    }
    return 0;
}
