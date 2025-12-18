#include <stdio.h>
#include <string.h>

#if defined(_WIN32)
#include <windows.h>
#endif

/**
 * Cấu trúc lưu thông tin sinh viên.
 */
typedef struct {
    int id;
    char name[64];
    int age;
    float gpa;
} Student;

/**
 * Tìm và in thông tin sinh viên theo ID.
 *
 * @param students Mảng các sinh viên
 * @param n        Số lượng sinh viên trong mảng
 * @param id       ID của sinh viên cần tìm
 * @return         1 nếu tìm thấy và đã in ra, 0 nếu không tìm thấy
 */
int printStudentById(const Student *students, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            printf("+------+------------------------------+-----+------+\n");
            printf("| ID   | Tên                          | Tuổi| GPA  |\n");
            printf("+------+------------------------------+-----+------+\n");
            printf("| %-4d | %-28s | %-3d | %-4.2f |\n",
                   students[i].id,
                   students[i].name,
                   students[i].age,
                   students[i].gpa);
            printf("+------+------------------------------+-----+------+\n");
            return 1;
        }
    }
    return 0;
}

int main(void) {
#if defined(_WIN32)
    // Giúp console Windows hiển thị tiếng Việt (UTF-8) đúng hơn khi chạy trong VS Code.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Student students[4] = {
        {1, "An", 20, 8.0f},
        {2, "Bình", 21, 7.5f},
        {3, "Chi", 19, 8.3f},
        {4, "Dương", 22, 6.9f}
    };

    printf("Danh sách ban đầu:\n");
    printf("+------+------------------------------+-----+------+\n");
    printf("| ID   | Tên                          | Tuổi| GPA  |\n");
    printf("+------+------------------------------+-----+------+\n");
    for (int i = 0; i < 4; i++) {
        printf("| %-4d | %-28s | %-3d | %-4.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    printf("+------+------------------------------+-----+------+\n");

    int id;

    printf("\nNhập ID sinh viên cần tìm: ");
    if (scanf("%d", &id) != 1) {
        printf("ID không hợp lệ.\n");
        return 0;
    }

    int res = printStudentById(students, 4, id);

    if (!res) {
        printf("\nKhông tìm thấy sinh viên có ID = %d.\n", id);
    }

    return 0;
}
