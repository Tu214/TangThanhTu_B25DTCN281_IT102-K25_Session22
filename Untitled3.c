#include <stdio.h>
#include <string.h>


struct Date {
    int day;
    int month;
    int year;
};

struct Student {
    char id[20];
    char name[50];
    struct Date birthDate;
    char address[100];
    char phone[15];
};


void printMenu();
void inputStudents(struct Student list[], int *sizePtr);
void printStudents(struct Student list[], int size);
void addStudent(struct Student list[], int *sizePtr);
void deleteStudentById(struct Student list[], int *sizePtr);
void updateStudentById(struct Student list[], int size);
void sortStudentsByName(struct Student list[], int size);
void searchStudentById(struct Student list[], int size);


int main() {
    struct Student students[100];
    int currentSize = 0;
    int choice;

    do {
        printMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                inputStudents(students, &currentSize);
                break;
            case 2:
                printStudents(students, currentSize);
                break;
            case 3:
                addStudent(students, &currentSize);
                break;
            case 4:
                deleteStudentById(students, &currentSize);
                break;
            case 5:
                updateStudentById(students, currentSize);
                break;
            case 6:
                sortStudentsByName(students, currentSize);
                break;
            case 7:
                searchStudentById(students, currentSize);
                break;
            case 8:
                printf("Thoat chuong trinh!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choice != 8);

    return 0;
}


void printMenu() {
    printf("\n========= QUAN LY SINH VIEN =========\n");
    printf("1. Nhap thong tin sinh vien\n");
    printf("2. Hien thi danh sach\n");
    printf("3. Them sinh vien vao cuoi\n");
    printf("4. Xoa sinh vien theo ma\n");
    printf("5. Cap nhat thong tin theo ma\n");
    printf("6. Sap xep theo ten (A-Z)\n");
    printf("7. Tim kiem theo ma\n");
    printf("8. Thoat\n");
    printf("Lua chon cua ban: ");
}

void inputStudents(struct Student list[], int *sizePtr) {
    int n;
    printf("Nhap so luong sinh vien muon them: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\n--- Nhap sinh vien thu %d ---\n", *sizePtr + 1);
        struct Student sv;

        printf("Ma SV: ");
        while(getchar() != '\n'); 
        fgets(sv.id, sizeof(sv.id), stdin);
        sv.id[strcspn(sv.id, "\n")] = '\0';

        printf("Ho Ten: ");
        fgets(sv.name, sizeof(sv.name), stdin);
        sv.name[strcspn(sv.name, "\n")] = '\0';

        printf("Ngay sinh (ngay thang nam): ");
        scanf("%d %d %d", &sv.birthDate.day, &sv.birthDate.month, &sv.birthDate.year);

        printf("Dia chi: ");
        while(getchar() != '\n');
        fgets(sv.address, sizeof(sv.address), stdin);
        sv.address[strcspn(sv.address, "\n")] = '\0';

        printf("Dien thoai: ");
        fgets(sv.phone, sizeof(sv.phone), stdin);
        sv.phone[strcspn(sv.phone, "\n")] = '\0';

        list[*sizePtr] = sv;
        (*sizePtr)++;
    }
    printf("Nhap du lieu thanh cong!\n");
}

void printStudents(struct Student list[], int size) {
    if (size == 0) {
        printf("\nDanh sach trong!\n");
        return;
    }

    char line[] = "+----------+----------------------+------------+----------------------+---------------+";
    printf("\n%s\n", line);
    printf("| %-8s | %-20s | %-10s | %-20s | %-13s |\n", "Ma SV", "Ho Ten", "Ngay Sinh", "Dia Chi", "SDT");
    printf("%s\n", line);

    for (int i = 0; i < size; i++) {
        // In ngay sinh theo dinh dang dd/mm/yyyy
        printf("| %-8s | %-20s | %02d/%02d/%04d | %-20s | %-13s |\n", 
            list[i].id, 
            list[i].name, 
            list[i].birthDate.day, list[i].birthDate.month, list[i].birthDate.year,
            list[i].address, 
            list[i].phone
        );
        printf("%s\n", line);
    }
}

void addStudent(struct Student list[], int *sizePtr) {
    if (*sizePtr >= 100) {
        printf("Danh sach da day!\n");
        return;
    }

    struct Student sv;
    printf("\n--- Them sinh vien moi ---\n");

    printf("Ma SV: ");
    while(getchar() != '\n');
    fgets(sv.id, sizeof(sv.id), stdin);
    sv.id[strcspn(sv.id, "\n")] = '\0';

    printf("Ho Ten: ");
    fgets(sv.name, sizeof(sv.name), stdin);
    sv.name[strcspn(sv.name, "\n")] = '\0';

    printf("Ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &sv.birthDate.day, &sv.birthDate.month, &sv.birthDate.year);

    printf("Dia chi: ");
    while(getchar() != '\n');
    fgets(sv.address, sizeof(sv.address), stdin);
    sv.address[strcspn(sv.address, "\n")] = '\0';

    printf("Dien thoai: ");
    fgets(sv.phone, sizeof(sv.phone), stdin);
    sv.phone[strcspn(sv.phone, "\n")] = '\0';

    list[*sizePtr] = sv;
    (*sizePtr)++;
    printf("Them thanh cong!\n");
}

void deleteStudentById(struct Student list[], int *sizePtr) {
    char targetId[20];
    printf("Nhap Ma SV can xoa: ");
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
        printf("Khong tim thay sinh vien co ma: %s\n", targetId);
    } else {
        for (int i = index; i < *sizePtr - 1; i++) {
            list[i] = list[i + 1];
        }
        (*sizePtr)--;
        printf("Xoa thanh cong!\n");
    }
}

void updateStudentById(struct Student list[], int size) {
    char targetId[20];
    printf("Nhap Ma SV can cap nhat: ");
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
        printf("Khong tim thay sinh vien!\n");
    } else {
        printf("Tim thay sinh vien: %s. Nhap thong tin moi:\n", list[index].name);
        
        printf("Ho Ten moi: ");
        fgets(list[index].name, sizeof(list[index].name), stdin);
        list[index].name[strcspn(list[index].name, "\n")] = '\0';

        printf("Ngay sinh moi (ngay thang nam): ");
        scanf("%d %d %d", &list[index].birthDate.day, &list[index].birthDate.month, &list[index].birthDate.year);

        printf("Dia chi moi: ");
        while(getchar() != '\n');
        fgets(list[index].address, sizeof(list[index].address), stdin);
        list[index].address[strcspn(list[index].address, "\n")] = '\0';

        printf("SDT moi: ");
        fgets(list[index].phone, sizeof(list[index].phone), stdin);
        list[index].phone[strcspn(list[index].phone, "\n")] = '\0';

        printf("Cap nhat thanh cong!\n");
    }
}

void sortStudentsByName(struct Student list[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            // So sanh chuoi ten bang strcmp
            if (strcmp(list[j].name, list[j + 1].name) > 0) {
                struct Student temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
    printf("Da sap xep danh sach theo ten (A-Z)!\n");
    printStudents(list, size);
}

void searchStudentById(struct Student list[], int size) {
    char searchId[20];
    printf("Nhap Ma SV can tim: ");
    while(getchar() != '\n');
    fgets(searchId, sizeof(searchId), stdin);
    searchId[strcspn(searchId, "\n")] = '\0';

    int found = 0;
    char line[] = "+----------+----------------------+------------+----------------------+---------------+";
    
    printf("\nKET QUA TIM KIEM:\n");
    for (int i = 0; i < size; i++) {
        if (strcmp(list[i].id, searchId) == 0) {
            if (!found) {
                printf("%s\n", line);
                printf("| %-8s | %-20s | %-10s | %-20s | %-13s |\n", "Ma SV", "Ho Ten", "Ngay Sinh", "Dia Chi", "SDT");
                printf("%s\n", line);
            }
            printf("| %-8s | %-20s | %02d/%02d/%04d | %-20s | %-13s |\n", 
                list[i].id, 
                list[i].name, 
                list[i].birthDate.day, list[i].birthDate.month, list[i].birthDate.year,
                list[i].address, 
                list[i].phone
            );
            printf("%s\n", line);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay sinh vien co ma: %s\n", searchId);
    }
}
