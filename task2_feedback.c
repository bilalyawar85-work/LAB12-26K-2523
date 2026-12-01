#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_SIZE 2
#define BUFFER_SIZE 1024

int main(void)
{
    int n, count = 0, i;
    char **feedback = NULL;
    char buffer[BUFFER_SIZE];
    size_t totalCharacters = 0;
    int longestIndex = 0;
    size_t longestLength = 0;

    printf("Enter number of feedback entries: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of entries.\n");
        return 1;
    }

    /* The pointer array grows with realloc as entries are added. */
    int capacity = (n < INITIAL_SIZE) ? n : INITIAL_SIZE;
    feedback = (char **)malloc(capacity * sizeof(char *));
    if (feedback == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    getchar(); /* Consume the newline left by scanf. */

    for (i = 0; i < n; i++) {
        printf("Enter feedback %d: ", i + 1);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            buffer[0] = '\0';

        buffer[strcspn(buffer, "\n")] = '\0';

        if (count == capacity) {
            int newCapacity = capacity * 2;
            char **temp = (char **)realloc(feedback,
                                           newCapacity * sizeof(char *));
            if (temp == NULL) {
                printf("Memory reallocation failed.\n");
                for (int j = 0; j < count; j++)
                    free(feedback[j]);
                free(feedback);
                return 1;
            }
            feedback = temp;
            capacity = newCapacity;
        }

        feedback[count] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
        if (feedback[count] == NULL) {
            printf("Memory allocation failed.\n");
            for (int j = 0; j < count; j++)
                free(feedback[j]);
            free(feedback);
            return 1;
        }

        strcpy(feedback[count], buffer);
        count++;
    }

    /* Pointer traversal is used to measure each feedback string. */
    for (i = 0; i < count; i++) {
        char *ptr = feedback[i];
        size_t length = 0;

        while (*ptr != '\0') {
            length++;
            ptr++;
        }

        totalCharacters += length;
        if (i == 0 || length > longestLength) {
            longestLength = length;
            longestIndex = i;
        }
    }

    printf("\nAll feedback entries:\n");
    for (i = 0; i < count; i++)
        printf("%d. %s\n", i + 1, feedback[i]);

    printf("\nTotal characters: %zu\n", totalCharacters);
    printf("Longest feedback: %s\n", feedback[longestIndex]);
    printf("Length of longest feedback: %zu\n", longestLength);

    for (i = 0; i < count; i++)
        free(feedback[i]);
    free(feedback);

    return 0;
}
