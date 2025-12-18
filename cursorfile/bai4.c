#include <stdio.h>
#include <string.h>

// Khai báo struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm in danh sách sinh viên
void printStudents(struct Student students[], int count) {
    if (count == 0) {
        printf("\nDanh sach sinh vien rong!\n\n");
        return;
    }
    
    // In tiêu đề bảng
    printf("\n");
    printf("+----+------------------+-----+------+\n");
    printf("| ID |      Name        | Age | GPA  |\n");
    printf("+----+------------------+-----+------+\n");
    
    // In thông tin từng sinh viên
    for (int i = 0; i < count; i++) {
        printf("| %-2d | %-16s | %-3d | %-4.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
    
    // In dòng kết thúc bảng
    printf("+----+------------------+-----+------+\n");
    printf("\n");
}

// Hàm đọc danh sách sinh viên từ file
int loadFromFile(struct Student students[], int maxCount, const char* filename) {
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        printf("Khong the mo file %s de doc!\n", filename);
        return 0;  // Thất bại
    }
    
    char line[200];
    int count = 0;
    int readingData = 0;  // Cờ để biết đang đọc dữ liệu hay tiêu đề
    
    // Đọc từng dòng trong file
    while (fgets(line, sizeof(line), file) != NULL && count < maxCount) {
        // Bỏ qua các dòng tiêu đề và phân cách
        if (strstr(line, "+----") != NULL || 
            strstr(line, "| ID |") != NULL ||
            strstr(line, "Tong so sinh vien") != NULL) {
            continue;
        }
        
        // Đọc dòng dữ liệu sinh viên (định dạng: | ID | Name | Age | GPA |)
        if (line[0] == '|' && strstr(line, "|") != NULL) {
            int id, age;
            float gpa;
            char name[50];
            
            // Parse dữ liệu từ dòng
            if (sscanf(line, "| %d | %49[^|] | %d | %f |", &id, name, &age, &gpa) == 4) {
                // Loại bỏ khoảng trắng thừa ở đầu và cuối tên
                int len = strlen(name);
                while (len > 0 && name[len-1] == ' ') {
                    name[len-1] = '\0';
                    len--;
                }
                int start = 0;
                while (name[start] == ' ') {
                    start++;
                }
                
                // Lưu vào mảng
                students[count].id = id;
                strcpy(students[count].name, name + start);
                students[count].age = age;
                students[count].gpa = gpa;
                count++;
            }
        }
    }
    
    fclose(file);
    return count;  // Trả về số lượng sinh viên đã đọc
}

int main() {
    struct Student students[10];  // Mảng để lưu sinh viên đọc từ file
    int count;
    
    // Đọc danh sách sinh viên từ file
    printf("=== DOC DANH SACH SINH VIEN TU FILE ===\n");
    count = loadFromFile(students, 10, "students.txt");
    
    if (count > 0) {
        printf("Da doc thanh cong %d sinh vien tu file students.txt!\n", count);
        
        // In danh sách sinh viên ra màn hình
        printf("\n=== DANH SACH SINH VIEN ===\n");
        printStudents(students, count);
    } else {
        printf("Khong co du lieu hoac co loi khi doc file!\n");
        printf("Vui long chay bai3.c truoc de tao file students.txt\n");
    }
    
    return 0;
}

