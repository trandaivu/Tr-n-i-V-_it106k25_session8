#include <stdio.h>
#include <string.h>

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

// Hàm đọc dữ liệu từ file students.txt vào mảng Student
// Trả về số lượng sinh viên đọc được
int readStudentsFromFile(const char *filename, Student *students, int max_n) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Khong the mo file %s de doc!\n", filename);
        return 0;
    }
    char line[256];
    int count = 0;

    // Bỏ qua dòng tiêu đề (header)
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp) != NULL && count < max_n) {
        // Định dạng: ID   Name                         Age   GPA
        // Ví dụ:   1001 Nguyen Van An                19    3.60
        int id, age;
        float gpa;
        char name[64];

        // Chia dòng thành các trường, tên có thể có khoảng trắng nên phải xử lý chính xác
        // Đọc id trước, rồi dùng sscanf để đọc phần còn lại
        if (sscanf(line, "%d", &id) == 1) {
            // Tìm vị trí của id đã đọc xong (là số đầu dòng)
            char *p = strchr(line, ' ');
            if (p != NULL) {
                // Bỏ qua các dấu cách đầu tên
                while (*p == ' ') p++;
                // Tìm vị trí tiếp theo là số (bắt đầu age), ngược lại từ cuối về
                // Để đơn giản: dùng sscanf phần tên và các trường còn lại
                // name chỉ chiếm đến trước số đầu tiên xuất hiện sau id
                char temp[128];
                strcpy(temp, p);

                // Tách tên: name là tất cả các ký tự trước số đầu tiên (age)
                int j = 0;
                while (temp[j] && (temp[j] < '0' || temp[j] > '9')) {
                    name[j] = temp[j];
                    j++;
                }
                name[j] = '\0';
                // Cắt các khoảng trắng cuối tên
                for (int k = strlen(name) - 1; k >= 0 && name[k] == ' '; k--) {
                    name[k] = '\0';
                }

                // Đọc age và gpa
                int scanned = sscanf(temp + j, "%d %f", &age, &gpa);
                if (scanned == 2) {
                    students[count].id = id;
                    strncpy(students[count].name, name, 63);
                    students[count].name[63] = '\0';
                    students[count].age = age;
                    students[count].gpa = gpa;
                    count++;
                }
            }
        }
    }
    fclose(fp);
    return count;
}

int main(void) {
    Student students[100];
    int n = readStudentsFromFile("students.txt", students, 100);

    if (n > 0) {
        printStudentsTable(students, n);
    } else {
        printf("Khong co du lieu sinh vien.\n");
    }
    return 0;
}
