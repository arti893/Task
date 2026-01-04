#include <stdio.h>
#include <stdlib.h>

struct Product {
    int id;
    char name[30];
    int quantity;
    float price;
    float total;
};

int main() {
    struct Product p[5], temp;
    FILE *fp;
    int i, searchId, found = 0;
    float grandTotal = 0;

    // Input product details
    printf("Enter details of 5 products:\n");
    for (i = 0; i < 5; i++) {
        printf("\nProduct %d\n", i + 1);
        printf("Enter Product ID: ");
        scanf("%d", &p[i].id);

        printf("Enter Product Name: ");
        scanf("%s", p[i].name);

        printf("Enter Quantity: ");
        scanf("%d", &p[i].quantity);

        printf("Enter Price: ");
        scanf("%f", &p[i].price);

        p[i].total = p[i].quantity * p[i].price;
    }

    // Write data to file
    fp = fopen("products.txt", "w");
    for (i = 0; i < 5; i++) {
        fwrite(&p[i], sizeof(p[i]), 1, fp);
    }
    fclose(fp);

    // Read and display data from file
    fp = fopen("products.txt", "r");
    printf("\n-----------------------------------------------\n");
    printf("ID\tName\tQty\tPrice\tTotal\n");
    printf("-----------------------------------------------\n");

    while (fread(&temp, sizeof(temp), 1, fp)) {
        printf("%d\t%s\t%d\t%.2f\t%.2f\n",
               temp.id, temp.name, temp.quantity,
               temp.price, temp.total);
        grandTotal += temp.total;
    }
    fclose(fp);

    printf("-----------------------------------------------\n");
    printf("Total Bill Amount: %.2f\n", grandTotal);

    // Search product by ID
    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchId);

    fp = fopen("products.txt", "r");
    while (fread(&temp, sizeof(temp), 1, fp)) {
        if (temp.id == searchId) {
            printf("\nProduct Found!\n");
            printf("ID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\nTotal: %.2f\n",
                   temp.id, temp.name, temp.quantity,
                   temp.price, temp.total);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if (!found) {
        printf("\nProduct with ID %d not found.\n", searchId);
    }

    return 0;
}