#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

typedef struct {
    int id;
    char name[64];
    int age;
    float gpa;
} Student;

void printStudentsTable(const Student *students, int n) {
    printf("+------+------------------------------+-----+------+\n");
    printf("| ID   | Name                         | Age | GPA  |\n");
    printf("+------+------------------------------+-----+------+\n");
    for (int i = 0; i < n; i++) {
        printf("| %-4d | %-28s | %-3d | %-4.2f |\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
    printf("+------+------------------------------+-----+------+\n");
}

void inputStudents(Student *students, int *n) {
    printf("Nhap so sinh vien: ");
    scanf("%d", n);
    getchar();
    for (int i = 0; i < *n; i++) {
        printf("Sinh vien %d:\n", i+1);

        int duplicate = 0;
        int id;
        while (1) {
            printf("  ID: ");
            scanf("%d", &id); getchar();
            duplicate = 0;
            for (int k = 0; k < i; k++) {
                if (students[k].id == id) {
                    duplicate = 1;
                    printf("  ID da ton tai! Nhap lai.\n");
                    break;
                }
            }
            if (!duplicate) break;
        }
        students[i].id = id;

        printf("  Name: ");
        fgets(students[i].name, 64, stdin);
        students[i].name[strcspn(students[i].name, "\n")] = '\0';

        printf("  Age: ");
        scanf("%d", &students[i].age);

        printf("  GPA: ");
        scanf("%f", &students[i].gpa);
        getchar();
    }
}

void writeToFile(const char *filename, const Student *students, int n) {
    FILE *f = fopen(filename, "w");
    if (!f) { printf("Khong mo duoc file.\n"); return; }
    fprintf(f, "%d\n", n);
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d|%s|%d|%.2f\n", students[i].id, students[i].name, students[i].age, students[i].gpa);
    }
    fclose(f);
    printf("Da ghi vao file %s\n", filename);
}

int readFromFile(const char *filename, Student *students, int *n) {
    FILE *f = fopen(filename, "r");
    if (!f) { printf("Khong doc duoc file.\n"); return 0; }
    fscanf(f, "%d\n", n);
    for (int i = 0; i < *n; i++) {
        fscanf(f, "%d|%63[^|]|%d|%f\n", &students[i].id, students[i].name, &students[i].age, &students[i].gpa);
    }
    fclose(f);
    printf("Da doc tu file %s\n", filename);
    return 1;
}

void searchStudent(const Student *students, int n) {
    int id;
    printf("Nhap ID can tim: ");
    scanf("%d", &id);
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            printf("Tim thay sinh vien:\n");
            printStudentsTable(&students[i], 1);
            return;
        }
    }
    printf("Khong tim thay sinh vien co ID = %d.\n", id);
}

void sortStudents(Student *students, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            // Sap xep theo GPA giam dan, neu GPA bang nhau thi theo ten tang dan
            if (students[i].gpa < students[j].gpa ||
                (students[i].gpa == students[j].gpa && strcmp(students[i].name, students[j].name) > 0)) {
                Student tmp = students[i];
                students[i] = students[j];
                students[j] = tmp;
            }
        }
    }
    printf("Da sap xep danh sach sinh vien.\n");
}

void addStudent(Student *students, int *n) {
    if (*n >= MAX_STUDENTS) {
        printf("Danh sach day.\n");
        return;
    }
    int id, age;
    char name[64];
    float gpa;
    printf("Nhap thong tin sinh vien moi:\n");

    // Kiem tra trung ID
    int duplicate;
    while (1) {
        printf("  ID: ");
        scanf("%d", &id); getchar();
        duplicate = 0;
        for (int i = 0; i < *n; i++) {
            if (students[i].id == id) {
                printf("ID da ton tai! Nhap lai.\n");
                duplicate = 1;
                break;
            }
        }
        if (!duplicate) break;
    }

    printf("  Name: ");
    fgets(name, 64, stdin);
    name[strcspn(name, "\n")] = '\0';
    printf("  Age: ");
    scanf("%d", &age);
    printf("  GPA: ");
    scanf("%f", &gpa);
    getchar();

    students[*n].id = id;
    strncpy(students[*n].name, name, 63);
    students[*n].name[63] = '\0';
    students[*n].age = age;
    students[*n].gpa = gpa;
    (*n)++;
    printf("Da them sinh vien thanh cong.\n");
}

void deleteStudent(Student *students, int *n) {
    if (*n == 0) { printf("Khong co sinh vien nao de xoa.\n"); return; }
    int id, idx = -1;
    printf("Nhap ID muon xoa: ");
    scanf("%d", &id);
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) { idx = i; break; }
    }
    if (idx == -1) { printf("Khong tim thay sinh vien de xoa.\n"); return; }
    for (int i = idx; i < *n-1; i++) students[i] = students[i+1];
    (*n)--;
    printf("Da xoa sinh vien co ID = %d\n", id);
}

int main(void) {
    Student students[MAX_STUDENTS];
    int n = 0;
    int running = 1;
    char filename[128] = "students.txt";

    while (running) {
        printf("\n=== MENU ===\n");
        printf("1. Nhap sinh vien\n");
        printf("2. In danh sach\n");
        printf("3. Ghi file\n");
        printf("4. Doc file\n");
        printf("5. Tim kiem\n");
        printf("6. Sap xep\n");
        printf("7. Them sinh vien\n");
        printf("8. Xoa sinh vien\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        int choice;
        scanf("%d", &choice); getchar();
        switch (choice) {
            case 1:
                inputStudents(students, &n);
                break;
            case 2:
                printStudentsTable(students, n);
                break;
            case 3:
                writeToFile(filename, students, n);
                break;
            case 4:
                readFromFile(filename, students, &n);
                break;
            case 5:
                searchStudent(students, n);
                break;
            case 6:
                sortStudents(students, n);
                break;
            case 7:
                addStudent(students, &n);
                break;
            case 8:
                deleteStudent(students, &n);
                break;
            case 0:
                running = 0;
                break;
            default:
                printf("Lua chon khong hop le.\n");
                break;
        }
    }

    printf("Tam biet!\n");
    return 0;
}