#include <stdio.h>
#include <string.h>

#define TOGGLE_MASK ((1 << 1) | (1 << 4)) 

void reverse(char s[]) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(s) - 1; i < j; i++, j--) {
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
    }
}

void encodeMessage(char msg[]) {
    reverse(msg);  
    for (int i = 0; msg[i] != '\0'; i++) {
        msg[i] = msg[i] ^ TOGGLE_MASK;  
    }
}

void decodeMessage(char msg[]) {
    for (int i = 0; msg[i] != '\0'; i++) {
        msg[i] = msg[i] ^ TOGGLE_MASK;  
    }
    reverse(msg);  
}

int main() {
    char message[200];
    int choice;

    do {
        printf("\n--- TCS Message Tool ---\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        if (choice == 1) {
            printf("Enter message to encode: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = '\0'; 
            encodeMessage(message);
            printf("Encoded message: %s\n", message);
        }
        else if (choice == 2) {
            printf("Enter message to decode: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = '\0';
            decodeMessage(message);
            printf("Decoded message: %s\n", message);
        }
        else if (choice == 3) {
            printf("Exiting program...\n");
        }
        else {
            printf("Invalid choice! Try again.\n");
        }
    } while (choice != 3);

    return 0;
}

