#include <stdio.h>

void bitStuffing(int input[], int n, int stuffed[], int *stuffed_size) {
    int count = 0;
    int j = 0;

    for (int i = 0; i < n; i++) {
        stuffed[j++] = input[i];

        if (input[i] == 1) {
            count++;
            // If five consecutive 1s are found, stuff a 0
            if (count == 5) {
                stuffed[j++] = 0;
                count = 0; // Reset count
            }
        } else {
            count = 0; // Reset count if a 0 is encountered
        }
    }
    *stuffed_size = j;
}

void bitDestuffing(int stuffed[], int stuffed_size, int destuffed[], int *destuffed_size) {
    int count = 0;
    int j = 0;

    for (int i = 0; i < stuffed_size; i++) {
        destuffed[j++] = stuffed[i];

        if (stuffed[i] == 1) {
            count++;
            // If five 1s are encountered, skip the next bit (which is the stuffed 0)
            if (count == 5) {
                i++; // Skip the stuffed 0
                count = 0; // Reset count
            }
        } else {
            count = 0; // Reset count if a 0 is encountered
        }
    }
    *destuffed_size = j;
}

int main() {
    int input[100], stuffed[200], destuffed[100];
    int n, stuffed_size = 0, destuffed_size = 0;

    printf("Enter the frame length: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid frame length.\n");
        return 1;
    }

    printf("Enter the input frame bits (0s and 1s separated by space):\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &input[i]);
    }

    // Process Bit Stuffing
    bitStuffing(input, n, stuffed, &stuffed_size);

    printf("\n--- Transmitter Side ---\n");
    printf("After Bit Stuffing: ");
    for (int i = 0; i < stuffed_size; i++) {
        printf("%d", stuffed[i]);
    }
    printf("\n");

    // Process Bit Destuffing
    bitDestuffing(stuffed, stuffed_size, destuffed, &destuffed_size);

    printf("\n--- Receiver Side ---\n");
    printf("After Destuffing (Original Data): ");
    for (int i = 0; i < destuffed_size; i++) {
        printf("%d", destuffed[i]);
    }
    printf("\n");

    return 0;
}

