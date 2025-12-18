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
    
    printf("Nhap va xuat danh sach thanh cong!\n");
    
    return 0;
}

