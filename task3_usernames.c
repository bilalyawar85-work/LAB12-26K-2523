#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256

int containsDigit(char *str)
{
    while (*str != '\0') {
        if (isdigit((unsigned char)*str))
            return 1;
        str++;
    }
    return 0;
}

int main(void)
{
    int n, i;
    char **usernames;
    char buffer[BUFFER_SIZE];

    printf("Enter number of usernames: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of usernames.\n");
        return 1;
    }
    getchar(); /* Consume newline. */

    usernames = (char **)malloc(n * sizeof(char *));
    if (usernames == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter username %d: ", i + 1);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            buffer[0] = '\0';

        buffer[strcspn(buffer, "\n")] = '\0';

        usernames[i] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
        if (usernames[i] == NULL) {
            printf("Memory allocation failed.\n");
            for (int j = 0; j < i; j++)
                free(usernames[j]);
            free(usernames);
            return 1;
        }
        strcpy(usernames[i], buffer);
    }

    printf("\nUsernames containing no digits:\n");
    for (i = 0; i < n; i++) {
        if (!containsDigit(usernames[i])) {
            int alphabeticOnly = 1;
            char *ptr = usernames[i];

            while (*ptr != '\0') {
                if (!isalpha((unsigned char)*ptr)) {
                    alphabeticOnly = 0;
                    break;
                }
                ptr++;
            }

            if (alphabeticOnly && usernames[i][0] != '\0')
                printf("%s\n", usernames[i]);
        }
    }

    for (i = 0; i < n; i++)
        free(usernames[i]);
    free(usernames);

    return 0;
}
