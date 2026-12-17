
#include <stdio.h>

#define SIZE 10

typedef struct {
    int key;
    int value;
    int state;  // 0 = Empty, 1 = Occupied, 2 = Deleted
} Entry;

Entry table[SIZE];

int hashFunction(int key) {
    return ((key % SIZE) + SIZE) % SIZE;
}

int insert(int key, int value) {
    int index = hashFunction(key);
    int deletedIndex = -1;

    for (int i = 0; i < SIZE; i++) {
        int current = (index + i) % SIZE;

        if (table[current].state == 1 &&
            table[current].key == key) {
            table[current].value = value;
            return 1;
        }

        if (table[current].state == 2 && deletedIndex == -1) {
            deletedIndex = current;
        }

        if (table[current].state == 0) {
            int target = (deletedIndex != -1)
                        ? deletedIndex : current;

            table[target].key = key;
            table[target].value = value;
            table[target].state = 1;

            return 1;
        }
    }

    if (deletedIndex != -1) {
        table[deletedIndex].key = key;
        table[deletedIndex].value = value;
        table[deletedIndex].state = 1;
        return 1;
    }

    return 0;
}

int search(int key) {
    int index = hashFunction(key);

    for (int i = 0; i < SIZE; i++) {
        int current = (index + i) % SIZE;

        if (table[current].state == 0) {
            return -1;
        }

        if (table[current].state == 1 &&
            table[current].key == key) {
            return current;
        }
    }

    return -1;
}

int deleteKey(int key) {
    int index = search(key);

    if (index == -1) {
        return 0;
    }

    table[index].state = 2;
    return 1;
}

void display() {
    printf("\n===== HASH TABLE =====\n");
    printf("Index\tKey\tValue\n");

    for (int i = 0; i < SIZE; i++) {
        if (table[i].state == 1) {
            printf("%d\t%d\t%d\n",
                   i, table[i].key, table[i].value);
        }
    }
}

int main() {
    int choice, key, value;

    while (1) {
        printf("\n1. Insert\n");
        printf("2. Search\n");
        printf("3. Delete\n");
        printf("4. Display\n");
        printf("0. Exit\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                printf("Enter key and value: ");

                if (scanf("%d %d", &key, &value) != 2) {
                    printf("Invalid input.\n");
                    return 1;
                }

                if (insert(key, value))
                    printf("Record inserted/updated.\n");
                else
                    printf("Hash table is full.\n");

                break;

            case 2:
                printf("Enter key to search: ");

                if (scanf("%d", &key) != 1) {
                    printf("Invalid input.\n");
                    return 1;
                }

                {
                    int index = search(key);

                    if (index == -1)
                        printf("Key not found.\n");
                    else
                        printf("Found at index %d, Value: %d\n",
                               index, table[index].value);
                }

                break;

            case 3:
                printf("Enter key to delete: ");

                if (scanf("%d", &key) != 1) {
                    printf("Invalid input.\n");
                    return 1;
                }

                if (deleteKey(key))
                    printf("Record deleted.\n");
                else
                    printf("Key not found.\n");

                break;

            case 4:
                display();
                break;

            case 0:
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }
}
