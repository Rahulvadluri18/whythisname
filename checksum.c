#include <stdio.h>
// binary addition using carry (works for integers)
int binaryAdd(int a, int b) {
    int carry;
    while (b != 0) {
        carry = (a & b) << 1;
        a = a ^ b;
        b = carry;
    }
    return a;
}
// Fold sum into 4 bits with end-around carry
int wrapTo4Bit(int sum) {
    while (sum > 0xF) {
        int overflow = sum >> 4;         // bits beyond 4
        sum = (sum & 0xF) + overflow;   // add overflow back (end-around)
    }
    return sum & 0xF;
}
// Compute checksum: sum all words, wrap to 4-bit, then 1's complement
int computeChecksum(int data[], int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum = binaryAdd(sum, data[i]);
    }
    sum = wrapTo4Bit(sum);
    return (~sum) & 0xF;  // 1's complement in 4 bits
}
int main() {
    int n;
    printf("Enter no of data elements : ");
    if (scanf("%d", &n) != 1 || n <= 0) return 0;
    int sender[n];
    printf("Enter sender data elements (0-255) : ");
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &sender[i]) != 1) sender[i] = 0;
        // reduce to 4-bit word (since we are folding to 4 bits)
        sender[i] &= 0xF;
    }
    int checksum = computeChecksum(sender, n);
    printf("Checksum for the sender : %d\n\n", checksum);
    // Receiver side: read receiver data elements (user may input same or different)
    int receiver[n];
    printf("Enter receiver data elements (0-255) : ");
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &receiver[i]) != 1) receiver[i] = 0;
        receiver[i] &= 0xF;
    }
    // Append sender checksum to receiver data and compute final checksum
    int full[n + 1];
    for (int i = 0; i < n; ++i) full[i] = receiver[i];
    full[n] = checksum;
    int recvChecksum = computeChecksum(full, n + 1);
    printf("Checksum of the receiver : %d\n", recvChecksum);
    if (recvChecksum == 0)
        printf("Correct data transmitted.\n");
    else
        printf("Error in data transmission.\n");
    return 0;
}
