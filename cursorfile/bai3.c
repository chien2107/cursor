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

// Hàm lưu danh sách sinh viên vào file
int saveToFile(struct Student students[], int count, const char* filename) {
    FILE *file = fopen(filename, "w");
    
    if (file == NULL) {
        printf("Khong the mo file %s de ghi!\n", filename);
        return 0;  // Thất bại
    }
    
    // Ghi tiêu đề
    fprintf(file, "+----+------------------+-----+------+\n");
    fprintf(file, "| ID |      Name        | Age | GPA  |\n");
    fprintf(file, "+----+------------------+-----+------+\n");
    
    // Ghi thông tin từng sinh viên
    for (int i = 0; i < count; i++) {
        fprintf(file, "| %-2d | %-16s | %-3d | %-4.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    
    // Ghi dòng kết thúc
    fprintf(file, "+----+------------------+-----+------+\n");
    fprintf(file, "\nTong so sinh vien: %d\n", count);
    
    fclose(file);
    return 1;  // Thành công
}

int main() {
    struct Student students[5];  // Mảng tối đa 5 sinh viên
    int n;  // Số lượng sinh viên thực tế
    
    // Nhập số lượng sinh viên
    printf("Nhap so luong sinh vien (toi da 5): ");
    scanf("%d", &n);
    
    // Kiểm tra số lượng hợp lệ
    if (n < 1 || n > 5) {
        printf("So luong sinh vien khong hop le! Vui long nhap tu 1 den 5.\n");
        return 1;
    }
    
    // Nhập thông tin từng sinh viên
    printf("\n=== NHAP THONG TIN SINH VIEN ===\n");
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien thu %d:\n", i + 1);
        
        printf("  ID: ");
        scanf("%d", &students[i].id);
        
        printf("  Ten: ");
        getchar();  // Xóa ký tự xuống dòng còn lại
        fgets(students[i].name, sizeof(students[i].name), stdin);
        // Xóa ký tự xuống dòng ở cuối tên
        students[i].name[strcspn(students[i].name, "\n")] = 0;
        
        printf("  Tuoi: ");
        scanf("%d", &students[i].age);
        
        printf("  GPA: ");
        scanf("%f", &students[i].gpa);
    }
    
    // In danh sách sinh viên đã nhập
    printf("\n=== DANH SACH SINH VIEN ===\n");
    printStudents(students, n);
    
    // Lưu danh sách vào file
    if (saveToFile(students, n, "students.txt")) {
        printf("Da luu danh sach sinh vien vao file students.txt thanh cong!\n");
    } else {
        printf("Co loi xay ra khi luu file!\n");
    }
    
    printf("Nhap va xuat danh sach thanh cong!\n");
    
    return 0;
}

