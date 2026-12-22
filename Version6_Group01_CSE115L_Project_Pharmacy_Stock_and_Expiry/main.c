
#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    int batch;
    int med_id;
    char med_name[31];
    int strips;
    double price;
    Date expiry;
    int received_month;
} Medicine;

Medicine stock[MAX];
int record_count = 0;

void banner(void)
{
    printf("======================================================================\n");
    printf("PHARMACY STOCK & EXPIRY SYSTEM\n");
    printf("======================================================================\n");
}

void sort_records(void)
{
    int i, j;
    Medicine temp;

    for (i = 0; i < record_count - 1; i++) {
        for (j = 0; j < record_count - 1 - i; j++) {
            if (stock[j].med_id > stock[j + 1].med_id) {
                temp = stock[j];
                stock[j] = stock[j + 1];
                stock[j + 1] = temp;
            }
        }
    }
}

int search_by_id(Medicine a[], int low, int high, int key)
{
    int mid;

    if (low > high)
        return -1;

    mid = (low + high) / 2;

    if (a[mid].med_id == key)
        return mid;

    if (key < a[mid].med_id)
        return search_by_id(a, low, mid - 1, key);

    return search_by_id(a, mid + 1, high, key);
}

int search_by_name(char key[])
{
    int i;

    for (i = 0; i < record_count; i++) {
        if (strcmp(stock[i].med_name, key) == 0)
            return i;
    }

    return -1;
}

Medicine receive_batch(void)
{
    Medicine b;

    printf("Enter batch number             : ");
    scanf("%d", &b.batch);

    printf("Enter medicine ID              : ");
    scanf("%d", &b.med_id);

    printf("Enter medicine name (no spaces): ");
    scanf("%30s", b.med_name);

    printf("Enter strips in stock          : ");
    scanf("%d", &b.strips);

    if (b.strips < 0) {
        printf("Strips cannot be negative. Set to 0.\n");
        b.strips = 0;
    }

    printf("Enter price per strip          : ");
    scanf("%lf", &b.price);

    if (b.price < 0) {
        printf("Price cannot be negative. Set to 0.\n");
        b.price = 0;
    }

    printf("Enter expiry day               : ");
    scanf("%d", &b.expiry.day);

    printf("Enter expiry month             : ");
    scanf("%d", &b.expiry.month);

    printf("Enter expiry year              : ");
    scanf("%d", &b.expiry.year);

    printf("Enter received month (1-12)    : ");
    scanf("%d", &b.received_month);

    return b;
}

void print_medicine(Medicine b)
{
    printf("%d\t%d\t%s\t%d\t%.2f\t%02d/%02d/%04d\n",
           b.batch, b.med_id, b.med_name, b.strips,
           b.price, b.expiry.day, b.expiry.month, b.expiry.year);
}

Medicine update_batch(Medicine b)
{
    printf("Enter new batch number       : ");
    scanf("%d", &b.batch);

    printf("Enter new medicine name      : ");
    scanf("%30s", b.med_name);

    printf("Enter new strips              : ");
    scanf("%d", &b.strips);

    printf("Enter new price               : ");
    scanf("%lf", &b.price);

    printf("Enter new expiry day          : ");
    scanf("%d", &b.expiry.day);

    printf("Enter new expiry month        : ");
    scanf("%d", &b.expiry.month);

    printf("Enter new expiry year         : ");
    scanf("%d", &b.expiry.year);

    printf("Enter received month (1-12)   : ");
    scanf("%d", &b.received_month);

    return b;
}

void delete_batch(int pos)
{
    int i;

    for (i = pos; i < record_count - 1; i++) {
        stock[i] = stock[i + 1];
    }

    record_count--;

    printf("Record deleted successfully.\n");
}

void show_all_stock(void)
{
    int i;

    if (record_count == 0) {
        printf("No stock records entered yet.\n");
        return;
    }

    printf("\nBATCH\tMED_ID\tNAME\tSTRIPS\tPRICE\tEXPIRY DATE\n");
    printf("----------------------------------------------------------------------\n");

    for (i = 0; i < record_count; i++) {
        print_medicine(stock[i]);
    }
}

void generate_report(void)
{
    int report[12][2] = {0};
    int i, m;

    for (i = 0; i < record_count; i++) {
        if (stock[i].received_month >= 1 &&
            stock[i].received_month <= 12) {

            report[stock[i].received_month - 1][0]++;
            report[stock[i].received_month - 1][1] += stock[i].strips;
        }
    }

    printf("\nMONTHLY STOCK REPORT\n");
    printf("MONTH\tBATCHES\tTOTAL STRIPS\n");
    printf("--------------------------------\n");

    for (m = 0; m < 12; m++) {
        printf("%d\t%d\t%d\n",
               m + 1, report[m][0], report[m][1]);
    }
}

void save_to_file(void)
{
    FILE *fp;
    int i;

    fp = fopen("pharmacy.txt", "w");

    if (fp == NULL) {
        printf("Cannot open the file.\n");
        return;
    }

    for (i = 0; i < record_count; i++) {
        fprintf(fp, "%d %d %s %d %.2f %d %d %d %d\n",
                stock[i].batch,
                stock[i].med_id,
                stock[i].med_name,
                stock[i].strips,
                stock[i].price,
                stock[i].expiry.day,
                stock[i].expiry.month,
                stock[i].expiry.year,
                stock[i].received_month);
    }

    fclose(fp);

    printf("Records saved successfully.\n");
}

void load_from_file(void)
{
    FILE *fp;

    fp = fopen("pharmacy.txt", "r");

    record_count = 0;

    if (fp == NULL)
        return;

    while (record_count < MAX &&
           fscanf(fp, "%d %d %30s %d %lf %d %d %d %d",
                  &stock[record_count].batch,
                  &stock[record_count].med_id,
                  stock[record_count].med_name,
                  &stock[record_count].strips,
                  &stock[record_count].price,
                  &stock[record_count].expiry.day,
                  &stock[record_count].expiry.month,
                  &stock[record_count].expiry.year,
                  &stock[record_count].received_month) == 9) {

        record_count++;
    }

    fclose(fp);

    sort_records();
}

int main(void)
{
    int choice, key, pos;
    char name[31];

    load_from_file();

    banner();

    printf("Loaded %d record(s) from file.\n", record_count);

    do {
        printf("\n1. Receive a batch\n");
        printf("2. Search by medicine ID\n");
        printf("3. Search by medicine name\n");
        printf("4. Update a batch\n");
        printf("5. Delete a batch\n");
        printf("6. Show all stock\n");
        printf("7. Monthly stock report\n");
        printf("8. Save to file and exit\n");

        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            if (record_count < MAX) {
                stock[record_count] = receive_batch();
                record_count++;
                sort_records();

                printf("Batch added successfully.\n");
            } else {
                printf("Stock record limit reached.\n");
            }
            break;

        case 2:
            printf("Enter medicine ID: ");
            scanf("%d", &key);

            pos = search_by_id(stock, 0, record_count - 1, key);

            if (pos != -1) {
                printf("BATCH\tMED_ID\tNAME\tSTRIPS\tPRICE\tEXPIRY DATE\n");
                print_medicine(stock[pos]);
            } else {
                printf("Medicine ID not found.\n");
            }
            break;

        case 3:
            printf("Enter medicine name: ");
            scanf("%30s", name);

            pos = search_by_name(name);

            if (pos != -1) {
                printf("BATCH\tMED_ID\tNAME\tSTRIPS\tPRICE\tEXPIRY DATE\n");
                print_medicine(stock[pos]);
            } else {
                printf("Medicine name not found.\n");
            }
            break;

        case 4:
            printf("Enter medicine ID to update: ");
            scanf("%d", &key);

            pos = search_by_id(stock, 0, record_count - 1, key);

            if (pos != -1) {
                stock[pos] = update_batch(stock[pos]);
                sort_records();

                printf("Record updated successfully.\n");
            } else {
                printf("Medicine ID not found.\n");
            }
            break;

        case 5:
            printf("Enter medicine ID to delete: ");
            scanf("%d", &key);

            pos = search_by_id(stock, 0, record_count - 1, key);

            if (pos != -1) {
                delete_batch(pos);
            } else {
                printf("Medicine ID not found.\n");
            }
            break;

        case 6:
            show_all_stock();
            break;

        case 7:
            generate_report();
            break;

        case 8:
            save_to_file();
            printf("Exiting program. Goodbye!\n");
            break;

        default:
            printf("Invalid choice. Please choose between 1 and 8.\n");
        }

    } while (choice != 8);

    return 0;
}
