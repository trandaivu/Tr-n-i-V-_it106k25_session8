#include <stdio.h>

#if defined(_WIN32)
#include <windows.h>
#endif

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

float calcAvgGPA(const Student *students, int n) {
    if (n == 0) return 0.0f;
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

int main(void) {
#if defined(_WIN32)
    // Giúp console Windows hiển thị tiếng Việt (UTF-8) đúng hơn khi chạy trong VS Code.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Student students[10] = {
        {2001, "Tran Minh Dat", 19, 2.5f},
        {2002, "Nguyen Thi Ly", 20, 3.2f},
        {2003, "Pham Hoang Nam", 21, 3.7f},
        {2004, "Vo An Khang", 20, 2.8f},
        {2005, "Le Kim Chi", 22, 3.9f},
        {2006, "Bui Gia Han", 19, 1.8f},
        {2007, "Pham Quang Hieu", 18, 4.0f},
        {2008, "Hoang Mai Linh", 23, 3.1f},
        {2009, "Doan Bao Chau", 20, 2.0f},
        {2010, "Phan The Phuc", 21, 2.7f}
    };

    printStudentsTable(students, 10);

    float avg = calcAvgGPA(students, 10);
    printf("GPA trung bình của cả lớp: %.2f\n", avg);

    return 0;
}
