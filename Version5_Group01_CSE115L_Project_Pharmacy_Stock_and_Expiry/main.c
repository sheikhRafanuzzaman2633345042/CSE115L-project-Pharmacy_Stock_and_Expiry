
#include <stdio.h>
#include <string.h>

#define MAX 100
#define CURRENT_DAY 100
#define DAYS_IN_WEEK 7

int batch[MAX], med_id[MAX], strips[MAX], expiry[MAX], month[MAX];
double price[MAX];
char med_name[MAX][31];

int record_count = 0;

void banner(void)
{
    printf("======================================================================\n");
    printf("PHARMACY STOCK & EXPIRY SYSTEM\n");
    printf("======================================================================\n");
}

void search_by_id(int key, int *pos, int *found)
{
    int i;

    *found = 0;
    *pos = -1;

    for (i = 0; i < record_count; i++) {
        if (med_id[i] == key) {
            *pos = i;
            *found = 1;
            return;
        }
    }
}

void search_by_name(char key[], int *pos, int *found)
{
    int i;

    *found = 0;
    *pos = -1;

    for (i = 0; i < record_count; i++) {
        if (strcmp(med_name[i], key) == 0) {
            *pos = i;
            *found = 1;
            return;
        }
    }
}

void receive_batch(void)
{
    if (record_count >= MAX) {
        printf("Stock record limit reached.\n");
        return;
    }

    printf("Enter batch number             : ");
    scanf("%d", &batch[record_count]);

    printf("Enter medicine ID              : ");
    scanf("%d", &med_id[record_count]);

    printf("Enter medicine name (no spaces): ");
    scanf("%30s", med_name[record_count]);

    printf("Enter strips in stock          : ");
    scanf("%d", &strips[record_count]);

    if (strips[record_count] < 0) {
        printf("Strips cannot be negative. Set to 0.\n");
        strips[record_count] = 0;
    }

    printf("Enter price per strip          : ");
    scanf("%lf", &price[record_count]);

    if (price[record_count] < 0) {
        printf("Price cannot be negative. Set to 0.\n");
        price[record_count] = 0;
    }

    printf("Enter expiry day-number        : ");
    scanf("%d", &expiry[record_count]);

    printf("Enter received month (1-12)    : ");
    scanf("%d", &month[record_count]);

    record_count++;

    printf("Batch added successfully.\n");
}

void update_batch(void)
{
    int key, pos, found;

    printf("Enter medicine ID to update: ");
    scanf("%d", &key);

    search_by_id(key, &pos, &found);

    if (found) {
        printf("Enter new batch number       : ");
        scanf("%d", &batch[pos]);

        printf("Enter new medicine name      : ");
        scanf("%30s", med_name[pos]);

        printf("Enter new strips              : ");
        scanf("%d", &strips[pos]);

        printf("Enter new price               : ");
        scanf("%lf", &price[pos]);

        printf("Enter new expiry day-number   : ");
        scanf("%d", &expiry[pos]);

        printf("Enter received month (1-12)    : ");
        scanf("%d", &month[pos]);

        printf("Record updated successfully.\n");
    } else {
        printf("Medicine ID not found.\n");
    }
}

void delete_batch(void)
{
    int key, pos, found, i;

    printf("Enter medicine ID to delete: ");
    scanf("%d", &key);

    search_by_id(key, &pos, &found);

    if (found) {
        for (i = pos; i < record_count - 1; i++) {
            batch[i] = batch[i + 1];
            med_id[i] = med_id[i + 1];
            strcpy(med_name[i], med_name[i + 1]);
            strips[i] = strips[i + 1];
            price[i] = price[i + 1];
            expiry[i] = expiry[i + 1];
            month[i] = month[i + 1];
        }

        record_count--;

        printf("Record deleted successfully.\n");
    } else {
        printf("Medicine ID not found.\n");
    }
}

void show_all_stock(void)
{
    int i, days_left;
    double weeks_left, total_val;

    if (record_count == 0) {
        printf("No stock records entered yet.\n");
        return;
    }

    printf("\nBATCH\tMED_ID\tNAME\tSTRIPS\tPRICE\tTOT_VAL\tDAYS_LFT\tWKS_LFT\n");
    printf("----------------------------------------------------------------------\n");

    for (i = 0; i < record_count; i++) {
        days_left = expiry[i] - CURRENT_DAY;
        weeks_left = (double)days_left / DAYS_IN_WEEK;
        total_val = strips[i] * price[i];

        printf("%d\t%d\t%s\t%d\t%.2f\t%.2f\t%d\t\t%.2f\n",
               batch[i], med_id[i], med_name[i], strips[i],
               price[i], total_val, days_left, weeks_left);
    }
}

void generate_report(void)
{
    int report[12][2] = {0};
    int i, m;

    for (i = 0; i < record_count; i++) {
        if (month[i] >= 1 && month[i] <= 12) {
            report[month[i] - 1][0]++;
            report[month[i] - 1][1] += strips[i];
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
        fprintf(fp, "%d %d %s %d %.2f %d %d\n",
                batch[i], med_id[i], med_name[i],
                strips[i], price[i], expiry[i], month[i]);
    }

    fclose(fp);
    printf("Records saved successfully.\n");
}

void load_from_file(void)
{
    FILE *fp;

    fp = fopen("pharmacy.txt", "r");

    record_count = 0;

    if (fp == NULL) {
        return;
    }

    while (record_count < MAX &&
           fscanf(fp, "%d %d %30s %d %lf %d %d",
                  &batch[record_count],
                  &med_id[record_count],
                  med_name[record_count],
                  &strips[record_count],
                  &price[record_count],
                  &expiry[record_count],
                  &month[record_count]) == 7) {

        record_count++;
    }

    fclose(fp);
}

int main(void)
{
    int choice, key, pos, found;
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
            receive_batch();
            break;

        case 2:
            printf("Enter medicine ID: ");
            scanf("%d", &key);

            search_by_id(key, &pos, &found);

            if (found) {
                printf("Found: Batch %d, %s, %d strips\n",
                       batch[pos], med_name[pos], strips[pos]);
            } else {
                printf("Medicine ID not found.\n");
            }
            break;

        case 3:
            printf("Enter medicine name: ");
            scanf("%30s", name);

            search_by_name(name, &pos, &found);

            if (found) {
                printf("Found: Batch %d, ID %d, %s\n",
                       batch[pos], med_id[pos], med_name[pos]);
            } else {
                printf("Medicine name not found.\n");
            }
            break;

        case 4:
            update_batch();
            break;

        case 5:
            delete_batch();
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
