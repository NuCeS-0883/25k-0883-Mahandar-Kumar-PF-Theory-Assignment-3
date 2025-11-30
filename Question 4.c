#include <stdio.h>
#include <string.h>
struct book {
    int id;
    int popularity;
    int lastAccessed;
};
int main() {
    int capacity, q;
    printf("Enter books capacity and number of operations: ");
    scanf("%d %d", &capacity, &q);
    struct book shelf[capacity];
    for (int i = 0; i < capacity; i++) {
        shelf[i].id = -1;
        shelf[i].popularity = 0;
        shelf[i].lastAccessed = -1;
    }
    int count = 0; 
    for (int j = 0; j < q; j++) {
        char operation[10];
        printf("Enter operation (ADD or ACCESS): ");
        scanf("%s", operation);
        if (strcmp(operation, "ADD") == 0) {
            int x, y;
            printf("Enter id and popularity: ");
            scanf("%d %d", &x, &y);
            count++; 
            int found = 0;
            for (int i = 0; i < capacity; i++) {
                if (shelf[i].id == x) {
                    shelf[i].popularity = y;
                    shelf[i].lastAccessed = count;
                    found = 1;
                    break;
                }
            }
            if (found) continue;
            int emptyIndex = -1;
            for (int i = 0; i < capacity; i++) {
                if (shelf[i].id == -1) {
                    emptyIndex = i;
                    break;
                }
            }
            if (emptyIndex != -1) {
                shelf[emptyIndex].id = x;
                shelf[emptyIndex].popularity = y;
                shelf[emptyIndex].lastAccessed = count;
                continue;
            }
            int minIndex = 0;
            int minValue = shelf[0].lastAccessed;
            for (int i = 1; i < capacity; i++) {
                if (shelf[i].lastAccessed < minValue) {
                    minValue = shelf[i].lastAccessed;
                    minIndex = i;
                }
            }
            shelf[minIndex].id = x;
            shelf[minIndex].popularity = y;
            shelf[minIndex].lastAccessed = count;
        }
        else if (strcmp(operation, "ACCESS") == 0) {
            int x;
            printf("Enter id: ");
            scanf("%d", &x);
            count++;
            int found = 0;
            for (int i = 0; i < capacity; i++) {
                if (shelf[i].id == x) {
                    printf("%d\n", shelf[i].popularity);
                    shelf[i].lastAccessed = count;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("-1\n");
            }
        }
        else {
            printf("Invalid operation\n");
        }
    }
    return 0;
}
