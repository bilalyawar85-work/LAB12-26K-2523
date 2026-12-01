#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n, i, total = 0, lowestIndex = 0;
    int *stock;

    printf("Enter number of book categories: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of categories.\n");
        return 1;
    }

    stock = (int *)malloc(n * sizeof(int));
    if (stock == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter stock for category %d: ", i);
        if (scanf("%d", &stock[i]) != 1 || stock[i] < 0) {
            printf("Invalid stock quantity.\n");
            free(stock);
            return 1;
        }
        total += stock[i];

        if (stock[i] < stock[lowestIndex])
            lowestIndex = i;
    }

    printf("\nTotal stock: %d\n", total);
    printf("Average stock: %.2f\n", (float)total / n);
    printf("Category with lowest stock: %d (stock = %d)\n",
           lowestIndex, stock[lowestIndex]);

    {
        int index, newStock;
        printf("\nEnter category index to update (0 to %d): ", n - 1);
        if (scanf("%d", &index) != 1 || index < 0 || index >= n) {
            printf("Invalid category index.\n");
        } else {
            printf("Enter new stock quantity: ");
            if (scanf("%d", &newStock) != 1 || newStock < 0) {
                printf("Invalid stock quantity. No update made.\n");
            } else {
                stock[index] = newStock;
                total = 0;
                lowestIndex = 0;

                for (i = 0; i < n; i++) {
                    total += stock[i];
                    if (stock[i] < stock[lowestIndex])
                        lowestIndex = i;
                }

                printf("\nUpdated stock levels:\n");
                for (i = 0; i < n; i++)
                    printf("Category %d: %d\n", i, stock[i]);

                printf("Updated total stock: %d\n", total);
                printf("Updated average stock: %.2f\n", (float)total / n);
                printf("Updated lowest-stock category: %d (stock = %d)\n",
                       lowestIndex, stock[lowestIndex]);
            }
        }
    }

    free(stock);
    return 0;
}
