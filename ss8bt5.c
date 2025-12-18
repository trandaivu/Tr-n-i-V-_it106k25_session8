#include <stdio.h>
#include <string.h>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif

typedef struct {
    int id;
    char name[64];
    int age;
    float gpa;
} Student;

/**
 * In ra bảng thông tin các sinh viên.
 * 
 * @param students Mảng các sinh viên
 * @param n        Số lượng sinh viên trong mảng
 */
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

/**
 * Tìm kiếm sinh viên theo ID.
 *
 * @param students Mảng các sinh viên
 * @param n        Số lượng sinh viên trong mảng
 * @param id       ID của sinh viên cần tìm
 * @return         Con trỏ tới sinh viên nếu tìm thấy, NULL nếu không thấy
 */
const Student* findStudentById(const Student *students, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return &students[i];
        }
    }
    return NULL;
}

int main(void) {
#ifdef _WIN32
    // Đảm bảo console Windows hiển thị UTF-8 đúng dấu
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    setlocale(LC_ALL, ".UTF8");

    Student students[3] = {
        {1001, "Nguyen Van An", 19, 3.60f},
        {1002, "Tran Thi Bich", 20, 3.85f},
        {1003, "Le Minh Khang", 18, 3.20f}
    };

    printStudentsTable(students, 3);

    printf("\n=== TEST CASE: Tìm theo ID ===\n");

    int ids_to_test[] = {1002, 1234, -5};
    int num_tests = sizeof(ids_to_test) / sizeof(ids_to_test[0]);

    for (int i = 0; i < num_tests; i++) {
        int id = ids_to_test[i];
        printf("Tìm sinh viên với ID = %d:\n", id);
        const Student* s = findStudentById(students, 3, id);
        if (s != NULL) {
            printf("  ĐÃ TÌM THẤY!\n");
            printStudentsTable(s, 1);
        } else {
            printf("  Không tìm thấy sinh viên có ID = %d.\n", id);
        }
    }

    return 0;
}