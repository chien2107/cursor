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

/**
 * Tính GPA trung bình của danh sách sinh viên
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Số lượng sinh viên trong mảng
 * @return GPA trung bình (float). Trả về -1.0 nếu danh sách rỗng (count <= 0)
 * 
 * @note Hàm sẽ trả về -1.0 nếu:
 *       - Danh sách rỗng (count <= 0)
 *       - Mảng students là NULL
 * 
 * @example
 *   struct Student students[5] = {{1, "A", 20, 3.5}, {2, "B", 21, 3.8}, ...};
 *   float avg = calculateAverageGPA(students, 5);
 *   if (avg >= 0) {
 *       printf("GPA trung binh: %.2f\n", avg);
 *   } else {
 *       printf("Danh sach rong!\n");
 *   }
 */
float calculateAverageGPA(struct Student students[], int count) {
    // Kiểm tra danh sách rỗng
    if (count <= 0 || students == NULL) {
        return -1.0;  // Trả về -1.0 để báo danh sách rỗng
    }
    
    float sum = 0.0;
    
    // Tính tổng GPA
    for (int i = 0; i < count; i++) {
        sum += students[i].gpa;
    }
    
    // Tính và trả về GPA trung bình
    return sum / count;
}

// Hàm test tính GPA trung bình
void testAverageGPA(struct Student students[], int count, const char* testCase) {
    printf("\n=== TEST CASE: %s ===\n", testCase);
    printf("So luong sinh vien: %d\n", count);
    
    if (count > 0) {
        printf("Danh sach sinh viên:\n");
        printStudents(students, count);
        
        // Tính tổng GPA để kiểm tra
        float sum = 0.0;
        for (int i = 0; i < count; i++) {
            sum += students[i].gpa;
            printf("  Sinh vien %d: GPA = %.2f\n", students[i].id, students[i].gpa);
        }
        printf("  Tong GPA: %.2f\n", sum);
    } else {
        printf("Danh sach rong (khong co sinh vien)\n");
    }
    
    float avgGPA = calculateAverageGPA(students, count);
    
    if (avgGPA >= 0) {
        printf(">>> KET QUA: GPA trung binh = %.2f\n", avgGPA);
    } else {
        printf(">>> KET QUA: Khong the tinh GPA (danh sach rong hoac khong hop le)\n");
    }
    printf("----------------------------------------\n");
}

int main() {
    // Khởi tạo 10 sinh viên giả lập với GPA khác nhau
    struct Student students[10] = {
        {1, "Nguyen Van A", 20, 2.5},   // GPA thấp
        {2, "Tran Thi B", 21, 3.2},    // GPA trung bình thấp
        {3, "Le Van C", 19, 3.5},      // GPA trung bình
        {4, "Pham Thi D", 22, 3.7},    // GPA trung bình cao
        {5, "Hoang Van E", 20, 3.8},   // GPA cao
        {6, "Vu Thi F", 21, 2.8},      // GPA thấp
        {7, "Dao Van G", 19, 3.9},     // GPA rất cao
        {8, "Bui Thi H", 22, 3.0},     // GPA trung bình
        {9, "Dang Van I", 20, 3.6},    // GPA trung bình cao
        {10, "Ly Thi K", 21, 4.0}      // GPA tối đa
    };
    int count = 10;
    
    printf("=== CHUONG TRINH TINH GPA TRUNG BINH ===\n");
    
    // Test Case 1: Danh sách có 10 sinh viên với GPA khác nhau
    testAverageGPA(students, count, "Danh sach co 10 sinh vien");
    
    // Test Case 2: Danh sách rỗng (count = 0)
    struct Student emptyStudents[5];
    testAverageGPA(emptyStudents, 0, "Danh sach rong (count = 0)");
    
    // Test Case 3: Danh sách rỗng (count < 0)
    testAverageGPA(students, -1, "Danh sach rong (count < 0)");
    
    // Test Case 4: Danh sách có 1 sinh viên
    struct Student singleStudent[1] = {{1, "Test Student", 20, 3.5}};
    testAverageGPA(singleStudent, 1, "Danh sach co 1 sinh vien");
    
    // Test Case 5: Danh sách có 3 sinh viên
    struct Student threeStudents[3] = {
        {1, "Student 1", 20, 2.0},
        {2, "Student 2", 21, 3.0},
        {3, "Student 3", 22, 4.0}
    };
    testAverageGPA(threeStudents, 3, "Danh sach co 3 sinh vien (GPA: 2.0, 3.0, 4.0)");
    
    printf("\n=== HOAN THANH TAT CA TEST CASE ===\n");
    
    return 0;
}

