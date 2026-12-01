#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 512

/* Returns the character category:
   1 = uppercase, 2 = lowercase, 3 = digit, 4 = special character. */
int category(char ch)
{
    unsigned char c = (unsigned char)ch;

    if (isupper(c))
        return 1;
    if (islower(c))
        return 2;
    if (isdigit(c))
        return 3;
    return 4;
}

char *readDynamicString(const char *prompt)
{
    char buffer[BUFFER_SIZE];
    char *str;

    printf("%s", prompt);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        buffer[0] = '\0';

    buffer[strcspn(buffer, "\n")] = '\0';

    str = (char *)malloc(strlen(buffer) + 1);
    if (str == NULL)
        return NULL;

    strcpy(str, buffer);
    return str;
}

/* Compare categories at matching positions.
   Extra or missing characters count as mismatches. */
double similarity(const char *pattern, const char *attempt)
{
    size_t patternLength = strlen(pattern);
    size_t attemptLength = strlen(attempt);
    size_t compareLength = (patternLength > attemptLength)
                               ? patternLength : attemptLength;
    size_t matches = 0;

    if (compareLength == 0)
        return 100.0;

    for (size_t i = 0; i < compareLength; i++) {
        if (i < patternLength && i < attemptLength &&
            category(pattern[i]) == category(attempt[i])) {
            matches++;
        }
    }

    return (double)matches * 100.0 / compareLength;
}

int main(void)
{
    int n, i, bestIndex = 0;
    char *pattern;
    char **attempts;
    double *scores;
    double highestScore = -1.0;

    printf("Enter number of participants: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of participants.\n");
        return 1;
    }
    getchar(); /* Consume newline. */

    pattern = readDynamicString("Enter ideal password pattern: ");
    if (pattern == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    attempts = (char **)malloc(n * sizeof(char *));
    scores = (double *)malloc(n * sizeof(double));

    if (attempts == NULL || scores == NULL) {
        printf("Memory allocation failed.\n");
        free(pattern);
        free(attempts);
        free(scores);
        return 1;
    }

    for (i = 0; i < n; i++) {
        char prompt[80];
        snprintf(prompt, sizeof(prompt), "Enter password attempt %d: ", i + 1);
        attempts[i] = readDynamicString(prompt);

        if (attempts[i] == NULL) {
            printf("Memory allocation failed.\n");
            for (int j = 0; j < i; j++)
                free(attempts[j]);
            free(attempts);
            free(scores);
            free(pattern);
            return 1;
        }

        scores[i] = similarity(pattern, attempts[i]);
        printf("Similarity: %.2f%%\n", scores[i]);

        if (scores[i] > highestScore) {
            highestScore = scores[i];
            bestIndex = i;
        }
    }

    printf("\nPassword attempts and similarity scores:\n");
    for (i = 0; i < n; i++)
        printf("%s : %.2f%%\n", attempts[i], scores[i]);

    printf("\nHighest similarity password: %s\n", attempts[bestIndex]);
    printf("Highest similarity score: %.2f%%\n", highestScore);

    for (i = 0; i < n; i++)
        free(attempts[i]);
    free(attempts);
    free(scores);
    free(pattern);

    return 0;
}
