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

// Hàm in thông tin một sinh viên
void printStudent(struct Student student) {
    printf("\n+----+------------------+-----+------+\n");
    printf("| ID |      Name        | Age | GPA  |\n");
    printf("+----+------------------+-----+------+\n");
    printf("| %-2d | %-16s | %-3d | %-4.2f |\n", 
           student.id, student.name, student.age, student.gpa);
    printf("+----+------------------+-----+------+\n\n");
}

/**
 * Tìm kiếm sinh viên theo ID trong danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Số lượng sinh viên trong mảng
 * @param searchId ID của sinh viên cần tìm
 * @return Con trỏ đến struct Student nếu tìm thấy, NULL nếu không tìm thấy hoặc ID không hợp lệ
 * 
 * @note Hàm sẽ trả về NULL nếu:
 *       - ID âm (không hợp lệ)
 *       - ID không tồn tại trong danh sách
 *       - Danh sách rỗng (count <= 0)
 * 
 * @example
 *   struct Student students[5] = {{1, "Nguyen Van A", 20, 3.5}, ...};
 *   struct Student *found = searchByID(students, 5, 1);
 *   if (found != NULL) {
 *       printf("Tim thay: %s\n", found->name);
 *   }
 */
struct Student* searchByID(struct Student students[], int count, int searchId) {
    // Kiểm tra ID hợp lệ (ID phải dương)
    if (searchId < 0) {
        return NULL;
    }
    
    // Kiểm tra danh sách rỗng
    if (count <= 0) {
        return NULL;
    }
    
    // Tìm kiếm tuyến tính
    for (int i = 0; i < count; i++) {
        if (students[i].id == searchId) {
            return &students[i];  // Trả về con trỏ đến sinh viên tìm thấy
        }
    }
    
    // Không tìm thấy
    return NULL;
}

// Hàm test tìm kiếm
void testSearch(struct Student students[], int count, int testId, const char* testCase) {
    printf("\n=== TEST CASE: %s ===\n", testCase);
    printf("Tim kiem sinh vien voi ID = %d\n", testId);
    
    struct Student *result = searchByID(students, count, testId);
    
    if (result != NULL) {
        printf(">>> KET QUA: Tim thay sinh vien!\n");
        printStudent(*result);
    } else {
        printf(">>> KET QUA: Khong tim thay sinh vien voi ID = %d\n", testId);
        if (testId < 0) {
            printf("   (Ly do: ID am khong hop le)\n");
        } else {
            printf("   (Ly do: ID khong ton tai trong danh sach)\n");
        }
    }
    printf("----------------------------------------\n");
}

int main() {
    // Khởi tạo danh sách sinh viên mẫu
    struct Student students[5] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 19, 3.2},
        {5, "Pham Thi D", 22, 3.9},
        {7, "Hoang Van E", 20, 3.4}
    };
    int count = 5;
    
    // In danh sách sinh viên ban đầu
    printf("=== DANH SACH SINH VIEN ===\n");
    printStudents(students, count);
    
    // Test Case 1: ID tồn tại (ID = 2)
    testSearch(students, count, 2, "ID ton tai (ID = 2)");
    
    // Test Case 2: ID không tồn tại (ID = 10)
    testSearch(students, count, 10, "ID khong ton tai (ID = 10)");
    
    // Test Case 3: ID âm (ID = -1)
    testSearch(students, count, -1, "ID am (ID = -1)");
    
    // Test Case bổ sung: ID tồn tại khác (ID = 5)
    testSearch(students, count, 5, "ID ton tai khac (ID = 5)");
    
    // Test Case bổ sung: ID = 0 (có thể hợp lệ hoặc không, tùy logic)
    testSearch(students, count, 0, "ID = 0 (khong ton tai)");
    
    printf("\n=== HOAN THANH TAT CA TEST CASE ===\n");
    
    return 0;
}

