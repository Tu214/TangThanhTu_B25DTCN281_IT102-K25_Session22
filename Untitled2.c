#include <stdio.h>
#include <string.h>

struct Contact {
    char name[50];
    char phoneNumber[15];
    char email[50];
};

void printMenu();
void addContact(struct Contact list[], int *sizePtr);
void printContacts(struct Contact list[], int size);
void searchContact(struct Contact list[], int size);
void deleteContact(struct Contact list[], int *sizePtr);

int main() {
    struct Contact addressBook[100];
    int currentSize = 0;
    int choice;

    do {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addContact(addressBook, &currentSize);
                break;
            case 2:
                printContacts(addressBook, currentSize);
                break;
            case 3:
                searchContact(addressBook, currentSize);
                break;
            case 4:
                deleteContact(addressBook, &currentSize);
                break;
            case 5:
                printf("Thoat chuong trinh!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choice != 5);

    return 0;
}

void printMenu() {
    printf("\n=== QUAN LY DANH BA ===\n");
    printf("1. Them lien he moi\n");
    printf("2. Hien thi tat ca lien he\n");
    printf("3. Tim kiem theo ten\n");
    printf("4. Xoa lien he theo ten\n");
    printf("5. Thoat\n");
    printf("Lua chon cua ban: ");
}

void addContact(struct Contact list[], int *sizePtr) {
    if (*sizePtr >= 100) {
        printf("Danh ba da day!\n");
        return;
    }

    struct Contact newContact;
    printf("\n--- Nhap thong tin lien he moi ---\n");

    printf("Nhap Ten: ");
    while(getchar() != '\n'); 
    fgets(newContact.name, sizeof(newContact.name), stdin);
    newContact.name[strcspn(newContact.name, "\n")] = '\0';

    printf("Nhap SDT: ");
    fgets(newContact.phoneNumber, sizeof(newContact.phoneNumber), stdin);
    newContact.phoneNumber[strcspn(newContact.phoneNumber, "\n")] = '\0';

    printf("Nhap Email: ");
    fgets(newContact.email, sizeof(newContact.email), stdin);
    newContact.email[strcspn(newContact.email, "\n")] = '\0';

    list[*sizePtr] = newContact;
    (*sizePtr)++;
    printf("Them thanh cong!\n");
}

void printContacts(struct Contact list[], int size) {
    if (size == 0) {
        printf("\nDanh ba trong!\n");
        return;
    }

    char line[] = "+----------------------+---------------+---------------------------+";
    
    printf("\n%s\n", line);
    printf("| %-20s | %-13s | %-25s |\n", "Ho va Ten", "So Dien Thoai", "Email");
    printf("%s\n", line);

    for (int i = 0; i < size; i++) {
        printf("| %-20s | %-13s | %-25s |\n", 
            list[i].name, list[i].phoneNumber, list[i].email);
        printf("%s\n", line);
    }
}

void searchContact(struct Contact list[], int size) {
    char searchName[50];
    printf("Nhap ten can tim: ");
    while(getchar() != '\n');
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = '\0';

    int found = 0;
    char line[] = "+----------------------+---------------+---------------------------+";

    printf("\nKET QUA TIM KIEM:\n");
    
    for (int i = 0; i < size; i++) {
        if (strstr(list[i].name, searchName) != NULL) {
            if (!found) {
                printf("%s\n", line);
                printf("| %-20s | %-13s | %-25s |\n", "Ho va Ten", "So Dien Thoai", "Email");
                printf("%s\n", line);
            }
            
            printf("| %-20s | %-13s | %-25s |\n", 
                list[i].name, list[i].phoneNumber, list[i].email);
            printf("%s\n", line);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay lien he nao khop voi: %s\n", searchName);
    }
}

void deleteContact(struct Contact list[], int *sizePtr) {
    char targetName[50];
    printf("Nhap chinh xac ten can xoa: ");
    while(getchar() != '\n');
    fgets(targetName, sizeof(targetName), stdin);
    targetName[strcspn(targetName, "\n")] = '\0';

    int index = -1;
    for (int i = 0; i < *sizePtr; i++) {
        if (strcmp(list[i].name, targetName) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Khong tim thay lien he: %s\n", targetName);
    } else {
        for (int i = index; i < *sizePtr - 1; i++) {
            list[i] = list[i + 1];
        }
        (*sizePtr)--;
        printf("Xoa thanh cong lien he: %s\n", targetName);
    }
}
