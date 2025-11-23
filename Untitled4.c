#include <stdio.h>
#include <string.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Order {
    char id[20];
    char customerName[50];
    struct Date date;
    double totalAmount;
    char status[30];
};

void printMenu();
void addOrder(struct Order list[], int *sizePtr);
void printOrders(struct Order list[], int size);
void updateOrderStatus(struct Order list[], int size);
void deleteOrderById(struct Order list[], int *sizePtr);
void sortOrdersByAmount(struct Order list[], int size);
void searchOrderById(struct Order list[], int size);

int main() {
    struct Order orders[100];
    int currentSize = 0;
    int choice;

    do {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addOrder(orders, &currentSize);
                break;
            case 2:
                printOrders(orders, currentSize);
                break;
            case 3:
                updateOrderStatus(orders, currentSize);
                break;
            case 4:
                deleteOrderById(orders, &currentSize);
                break;
            case 5:
                sortOrdersByAmount(orders, currentSize);
                break;
            case 6:
                searchOrderById(orders, currentSize);
                break;
            case 7:
                printf("Thoat chuong trinh!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choice != 7);

    return 0;
}

void printMenu() {
    printf("\n========= QUAN LY DON HANG =========\n");
    printf("1. Nhap thong tin don hang\n");
    printf("2. Hien thi danh sach don hang\n");
    printf("3. Cap nhat trang thai don hang\n");
    printf("4. Xoa don hang theo ma\n");
    printf("5. Sap xep theo tong tien\n");
    printf("6. Tim kiem don hang theo ma\n");
    printf("7. Thoat\n");
    printf("Lua chon cua ban: ");
}

void addOrder(struct Order list[], int *sizePtr) {
    if (*sizePtr >= 100) {
        printf("Danh sach da day, khong the them!\n");
        return;
    }

    struct Order newOrder;
    printf("\n--- Nhap thong tin don hang moi ---\n");

    printf("Ma don hang: ");
    while(getchar() != '\n');
    fgets(newOrder.id, sizeof(newOrder.id), stdin);
    newOrder.id[strcspn(newOrder.id, "\n")] = '\0';

    printf("Ten khach hang: ");
    fgets(newOrder.customerName, sizeof(newOrder.customerName), stdin);
    newOrder.customerName[strcspn(newOrder.customerName, "\n")] = '\0';

    printf("Ngay dat (ngay thang nam): ");
    scanf("%d %d %d", &newOrder.date.day, &newOrder.date.month, &newOrder.date.year);

    printf("Tong tien: ");
    scanf("%lf", &newOrder.totalAmount);

    printf("Trang thai (VD: Dang xu ly, Da giao): ");
    while(getchar() != '\n');
    fgets(newOrder.status, sizeof(newOrder.status), stdin);
    newOrder.status[strcspn(newOrder.status, "\n")] = '\0';

    list[*sizePtr] = newOrder;
    (*sizePtr)++;
    printf("Them don hang thanh cong!\n");
}

void printOrders(struct Order list[], int size) {
    if (size == 0) {
        printf("\nDanh sach trong!\n");
        return;
    }

    char line[] = "+----------+----------------------+------------+--------------+----------------------+";
    printf("\n%s\n", line);
    printf("| %-8s | %-20s | %-10s | %-12s | %-20s |\n", "Ma Don", "Khach Hang", "Ngay Dat", "Tong Tien", "Trang Thai");
    printf("%s\n", line);

    for (int i = 0; i < size; i++) {
        printf("| %-8s | %-20s | %02d/%02d/%04d | %-12.2f | %-20s |\n", 
            list[i].id, 
            list[i].customerName, 
            list[i].date.day, list[i].date.month, list[i].date.year,
            list[i].totalAmount, 
            list[i].status
        );
        printf("%s\n", line);
    }
}

void updateOrderStatus(struct Order list[], int size) {
    char targetId[20];
    printf("Nhap Ma don hang can cap nhat: ");
    while(getchar() != '\n');
    fgets(targetId, sizeof(targetId), stdin);
    targetId[strcspn(targetId, "\n")] = '\0';

    int index = -1;
    for (int i = 0; i < size; i++) {
        if (strcmp(list[i].id, targetId) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Khong tim thay don hang co ma: %s\n", targetId);
    } else {
        printf("Don hang hien tai: %s - Trang thai: %s\n", list[index].id, list[index].status);
        printf("Nhap trang thai moi: ");
        
        fgets(list[index].status, sizeof(list[index].status), stdin);
        list[index].status[strcspn(list[index].status, "\n")] = '\0';
        
        printf("Cap nhat trang thai thanh cong!\n");
    }
}

void deleteOrderById(struct Order list[], int *sizePtr) {
    char targetId[20];
    printf("Nhap Ma don hang can xoa: ");
    while(getchar() != '\n');
    fgets(targetId, sizeof(targetId), stdin);
    targetId[strcspn(targetId, "\n")] = '\0';

    int index = -1;
    for (int i = 0; i < *sizePtr; i++) {
        if (strcmp(list[i].id, targetId) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Khong tim thay don hang: %s\n", targetId);
    } else {
        for (int i = index; i < *sizePtr - 1; i++) {
            list[i] = list[i + 1];
        }
        (*sizePtr)--;
        printf("Xoa thanh cong don hang: %s\n", targetId);
    }
}

void sortOrdersByAmount(struct Order list[], int size) {
    int type;
    printf("Chon kieu sap xep (1: Tang dan, 2: Giam dan): ");
    scanf("%d", &type);

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            int shouldSwap = 0;
            if (type == 1 && list[j].totalAmount > list[j + 1].totalAmount) shouldSwap = 1;
            if (type == 2 && list[j].totalAmount < list[j + 1].totalAmount) shouldSwap = 1;

            if (shouldSwap) {
                struct Order temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
    printf("Da sap xep danh sach!\n");
    printOrders(list, size);
}

void searchOrderById(struct Order list[], int size) {
    char searchId[20];
    printf("Nhap Ma don hang can tim: ");
    while(getchar() != '\n');
    fgets(searchId, sizeof(searchId), stdin);
    searchId[strcspn(searchId, "\n")] = '\0';

    int found = 0;
    char line[] = "+----------+----------------------+------------+--------------+----------------------+";

    printf("\nKET QUA TIM KIEM:\n");
    for (int i = 0; i < size; i++) {
        if (strcmp(list[i].id, searchId) == 0) {
            if (!found) {
                printf("%s\n", line);
                printf("| %-8s | %-20s | %-10s | %-12s | %-20s |\n", "Ma Don", "Khach Hang", "Ngay Dat", "Tong Tien", "Trang Thai");
                printf("%s\n", line);
            }
            printf("| %-8s | %-20s | %02d/%02d/%04d | %-12.2f | %-20s |\n", 
                list[i].id, 
                list[i].customerName, 
                list[i].date.day, list[i].date.month, list[i].date.year,
                list[i].totalAmount, 
                list[i].status
            );
            printf("%s\n", line);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay don hang co ma: %s\n", searchId);
    }
}
