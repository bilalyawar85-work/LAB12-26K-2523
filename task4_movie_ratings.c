#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n, i, total = 0, highestIndex = 0;
    int *ratings;

    printf("Enter number of movie categories: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of categories.\n");
        return 1;
    }

    ratings = (int *)malloc(n * sizeof(int));
    if (ratings == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter rating count for category %d: ", i);
        if (scanf("%d", &ratings[i]) != 1 || ratings[i] < 0) {
            printf("Invalid rating count.\n");
            free(ratings);
            return 1;
        }

        total += ratings[i];
        if (ratings[i] > ratings[highestIndex])
            highestIndex = i;
    }

    printf("\nTotal ratings: %d\n", total);
    printf("Average ratings per category: %.2f\n", (float)total / n);
    printf("Category with highest ratings: %d (count = %d)\n",
           highestIndex, ratings[highestIndex]);

    {
        int index, newCount;
        printf("\nEnter category index to update (0 to %d): ", n - 1);
        if (scanf("%d", &index) != 1 || index < 0 || index >= n) {
            printf("Invalid category index.\n");
        } else {
            printf("Enter new rating count: ");
            if (scanf("%d", &newCount) != 1 || newCount < 0) {
                printf("Invalid rating count. No update made.\n");
            } else {
                ratings[index] = newCount;
                total = 0;
                highestIndex = 0;

                for (i = 0; i < n; i++) {
                    total += ratings[i];
                    if (ratings[i] > ratings[highestIndex])
                        highestIndex = i;
                }

                printf("\nUpdated rating counts:\n");
                for (i = 0; i < n; i++)
                    printf("Category %d: %d\n", i, ratings[i]);

                printf("Updated total ratings: %d\n", total);
                printf("Updated average: %.2f\n", (float)total / n);
                printf("Updated highest-rating category: %d (count = %d)\n",
                       highestIndex, ratings[highestIndex]);
            }
        }
    }

    free(ratings);
    return 0;
}
