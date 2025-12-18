#include <stdio.h>

typedef struct {
    int id;
    char name[64];
    int age;
    float gpa;
} Student;

static void printStudentsTable(const Student *students, int n) {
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

// Hàm lưu toàn bộ danh sách sinh viên vào file students.txt
void saveToFile(const Student *students, int n) {
    FILE *fp = fopen("students.txt", "w");
    if (fp == NULL) {
        printf("Khong the mo file students.txt de ghi!\n");
        return;
    }
    // Ghi header
    fprintf(fp, "ID   Name                         Age   GPA\n");
    for (int i = 0; i < n; i++) {
        fprintf(fp, "%-4d %-28s %-5d %.2f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    fclose(fp);
}

int main(void) {
    Student students[3] = {
        {1001, "Nguyen Van An", 19, 3.60f},
        {1002, "Tran Thi Bich", 20, 3.85f},
        {1003, "Le Minh Khang", 18, 3.20f},
    };

    printStudentsTable(students, 3);
    saveToFile(students, 3);
    return 0;
}