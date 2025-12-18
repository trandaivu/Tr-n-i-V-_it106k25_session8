#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[64];
    int age;
    float gpa;
} Student;

// Hàm in bảng sinh viên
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

/*
Giải thích thuật toán:
Hàm sortStudentsByGPA sử dụng thuật toán Selection Sort để sắp xếp mảng sinh viên theo trường GPA tăng dần.
Selection sort lặp qua từng vị trí trong mảng, tại mỗi bước tìm chỉ số phần tử có GPA nhỏ nhất trong đoạn chưa được sắp xếp 
và hoán đổi nó với phần tử tại vị trí hiện tại.
Ưu điểm: dễ cài đặt, ổn định với mảng nhỏ. Nhược điểm: chậm với mảng lớn.
*/

// Hàm sắp xếp mảng sinh viên theo GPA tăng dần (dùng selection sort)
void sortStudentsByGPA(Student *students, int n) {
    for (int i = 0; i < n-1; i++) {
        int minIdx = i;
        for (int j = i+1; j < n; j++) {
            if (students[j].gpa < students[minIdx].gpa) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            Student temp = students[i];
            students[i] = students[minIdx];
            students[minIdx] = temp;
        }
    }
}

int main(void) {
    // Test case 1: GPA ngẫu nhiên
    Student test1[] = {
        {1001, "Nguyen Van An", 19, 3.60f},
        {1002, "Tran Thi Bich", 20, 3.85f},
        {1003, "Le Minh Khang", 18, 3.20f},
        {1004, "Pham Gia Bao", 22, 2.95f}
    };
    int n1 = sizeof(test1)/sizeof(test1[0]);

    printf("Test 1: GPA ngẫu nhiên\n");
    printf("Before sorting:\n");
    printStudentsTable(test1, n1);
    sortStudentsByGPA(test1, n1);
    printf("After sorting:\n");
    printStudentsTable(test1, n1);

    // Test case 2: GPA bằng nhau
    Student test2[] = {
        {2001, "Tran Minh Dat", 19, 3.50f},
        {2002, "Nguyen Thi Ly", 20, 3.50f},
        {2003, "Vo An Khang", 21, 3.50f}
    };
    int n2 = sizeof(test2)/sizeof(test2[0]);

    printf("\nTest 2: Tất cả GPA bằng nhau\n");
    printf("Before sorting:\n");
    printStudentsTable(test2, n2);
    sortStudentsByGPA(test2, n2);
    printf("After sorting:\n");
    printStudentsTable(test2, n2);

    // Test case 3: GPA đã tăng dần sẵn
    Student test3[] = {
        {3001, "Le Quang Hieu", 18, 2.50f},
        {3002, "Hoang Mai Linh", 23, 3.10f},
        {3003, "Doan Bao Chau", 20, 3.30f},
        {3004, "Phan The Phuc", 21, 3.95f}
    };
    int n3 = sizeof(test3)/sizeof(test3[0]);

    printf("\nTest 3: GPA đã tăng dần sẵn\n");
    printf("Before sorting:\n");
    printStudentsTable(test3, n3);
    sortStudentsByGPA(test3, n3);
    printf("After sorting:\n");
    printStudentsTable(test3, n3);

    return 0;
}