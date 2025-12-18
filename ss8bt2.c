#include <stdio.h>

typedef struct {
    int id;
    char name[64];
    int age;
    float gpa;
} Student;

// Hàm nhập danh sách sinh viên
int inputStudents(Student *students, int max_n) {
    int n = 0;
    printf("Nhap so luong sinh vien (toi da %d): ", max_n);
    scanf("%d", &n);
    if (n > max_n) n = max_n;

    for (int i = 0; i < n; i++) {
        printf("Nhap thong tin sinh vien thu %d (id name age gpa):\n", i + 1);
        scanf("%d %s %d %f", &students[i].id, students[i].name, &students[i].age, &students[i].gpa);
    }
    return n;
}

static void printStudentsTable(const Student *students, int n) {
    printf("ID   Name                         Age   GPA\n");
    for (int i = 0; i < n; i++) {
        printf("%-4d %-28s %-5d %.2f\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].gpa);
    }
}

int main(void) {
    Student students[5];
    int n = inputStudents(students, 5);

    printStudentsTable(students, n);
    return 0;
}