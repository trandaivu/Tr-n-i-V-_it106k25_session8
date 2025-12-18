#include <stdio.h>
#include <string.h>

// Fix tiếng Việt bị lỗi (mojibake) trên Windows console/PowerShell:
// - SetConsoleOutputCP(CP_UTF8) để printf() ra UTF-8 đúng
// - SetConsoleCP(CP_UTF8) để stdin đọc UTF-8 đúng (khi bạn gõ tiếng Việt)
#if defined(_WIN32)
#include <windows.h>
#endif

// Định nghĩa struct Student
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

/**
 * Thêm sinh viên mới vào cuối mảng danh sách sinh viên.
 * Không cho phép thêm nếu trùng ID với bất kỳ sinh viên nào đã có.
 */
void addStudent(Student *students, int *n, int max, int id, const char *name, int age, float gpa) {
    if (*n >= max) {
        printf("Không thể thêm sinh viên: đã đầy danh sách.\n");
        return;
    }

    // Kiểm tra trùng ID
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            printf("Không thể thêm sinh viên: ID '%d' đã tồn tại trong danh sách.\n", id);
            return;
        }
    }

    students[*n].id = id;
    strncpy(students[*n].name, name, sizeof(students[*n].name) - 1);
    students[*n].name[sizeof(students[*n].name) - 1] = '\0';
    students[*n].age = age;
    students[*n].gpa = gpa;
    (*n)++;
    printf("Đã thêm sinh viên thành công.\n");
}

// Xóa sinh viên theo ID
// Trả về 1 nếu xóa thành công, 0 nếu không tìm thấy (và hiện thông báo)
int deleteStudentById(Student *students, int *n, int id) {
    int idx = -1;
    for (int i = 0; i < *n; i++) {
        if (students[i].id == id) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        printf("Không tìm thấy sinh viên có ID = %d để xóa.\n", id);
        return 0; // Không tìm thấy
    }
    // Dời các sinh viên phía sau lên
    for (int j = idx; j < *n - 1; j++) {
        students[j] = students[j + 1];
    }
    (*n)--;
    printf("Đã xóa sinh viên có ID = %d.\n", id);
    return 1;
}

int main(void) {
#if defined(_WIN32)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    // Cho phép tối đa 20 sinh viên
    Student students[20] = {
        {1001, "Nguyen Van An", 19, 3.60f},
        {1002, "Tran Thi Bich", 20, 3.85f},
        {1003, "Le Minh Khang", 18, 3.20f}
    };
    int n = 3;
    int max = 20;

    printf("Danh sách ban đầu:\n");
    printStudentsTable(students, n);

    // Thêm sinh viên mới
    printf("\n=== Thêm một sinh viên mới ===\n");
    int new_id;
    char new_name[64];
    int new_age;
    float new_gpa;
    printf("Nhập ID: ");
    scanf("%d", &new_id);
    printf("Nhập tên: ");
    getchar(); // Đọc ký tự '\n' còn lại
    fgets(new_name, sizeof(new_name), stdin);
    new_name[strcspn(new_name, "\n")] = '\0'; // loại bỏ \n
    printf("Nhập tuổi: ");
    scanf("%d", &new_age);
    printf("Nhập GPA: ");
    scanf("%f", &new_gpa);

    addStudent(students, &n, max, new_id, new_name, new_age, new_gpa);

    printf("Danh sách sau khi thêm:\n");
    printStudentsTable(students, n);

    // Xóa sinh viên theo ID
    printf("\n=== Xóa sinh viên theo ID ===\n");
    int del_id;
    printf("Nhập ID sinh viên cần xóa: ");
    scanf("%d", &del_id);

    deleteStudentById(students, &n, del_id);

    printf("Danh sách sau khi xóa:\n");
    printStudentsTable(students, n);

    return 0;
}
