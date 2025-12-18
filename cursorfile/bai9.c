#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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
 * Thêm sinh viên mới vào danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Con trỏ đến biến đếm số lượng sinh viên hiện tại (sẽ được cập nhật)
 * @param maxCount Số lượng tối đa sinh viên có thể lưu trong mảng
 * @param newStudent Sinh viên mới cần thêm vào danh sách
 * @return 1 nếu thêm thành công, 0 nếu thất bại
 * 
 * @note Các trường hợp thất bại:
 *       - Danh sách đã đầy (count >= maxCount)
 *       - ID của sinh viên mới đã tồn tại trong danh sách (trùng ID)
 *       - ID không hợp lệ (ID < 0)
 *       - Mảng students là NULL
 * 
 * @note Logic xử lý:
 *       1. Kiểm tra các điều kiện đầu vào (mảng NULL, đầy, ID hợp lệ)
 *       2. Duyệt qua danh sách để kiểm tra ID có trùng không
 *       3. Nếu không trùng và còn chỗ, thêm sinh viên vào cuối danh sách
 *       4. Tăng biến đếm count lên 1
 * 
 * @example
 *   struct Student students[10];
 *   int count = 3;
 *   struct Student newStudent = {4, "Nguyen Van D", 20, 3.5};
 *   if (addStudent(students, &count, 10, newStudent)) {
 *       printf("Them thanh cong! So luong: %d\n", count);
 *   } else {
 *       printf("Them that bai!\n");
 *   }
 */
int addStudent(struct Student students[], int *count, int maxCount, struct Student newStudent) {
    // Kiểm tra mảng có hợp lệ không
    if (students == NULL || count == NULL) {
        return 0;
    }
    
    // Kiểm tra ID hợp lệ (ID phải dương)
    if (newStudent.id < 0) {
        printf("Loi: ID khong hop le (ID phai >= 0)!\n");
        return 0;
    }
    
    // Kiểm tra danh sách đã đầy chưa
    if (*count >= maxCount) {
        printf("Loi: Danh sach da day (toi da %d sinh vien)!\n", maxCount);
        return 0;
    }
    
    // Kiểm tra ID có trùng không
    // Duyệt qua toàn bộ danh sách để tìm ID trùng
    for (int i = 0; i < *count; i++) {
        if (students[i].id == newStudent.id) {
            printf("Loi: ID %d da ton tai trong danh sach!\n", newStudent.id);
            return 0;  // Trả về 0 vì ID trùng
        }
    }
    
    // Thêm sinh viên mới vào cuối danh sách
    students[*count] = newStudent;
    
    // Tăng số lượng sinh viên lên 1
    (*count)++;
    
    return 1;  // Trả về 1 nếu thêm thành công
}

/**
 * Xóa sinh viên khỏi danh sách theo ID
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Con trỏ đến biến đếm số lượng sinh viên hiện tại (sẽ được cập nhật)
 * @param deleteId ID của sinh viên cần xóa
 * @return 1 nếu xóa thành công, 0 nếu thất bại
 * 
 * @note Các trường hợp thất bại:
 *       - ID không tồn tại trong danh sách
 *       - Danh sách rỗng (count <= 0)
 *       - ID không hợp lệ (ID < 0)
 *       - Mảng students là NULL
 * 
 * @note Logic xử lý:
 *       1. Kiểm tra các điều kiện đầu vào (mảng NULL, danh sách rỗng, ID hợp lệ)
 *       2. Tìm vị trí của sinh viên có ID cần xóa trong danh sách
 *       3. Nếu tìm thấy:
 *          - Dịch chuyển tất cả các sinh viên phía sau lên trước 1 vị trí
 *          - Giảm biến đếm count xuống 1
 *       4. Nếu không tìm thấy, trả về 0
 * 
 * @example
 *   struct Student students[10] = {{1, "A", 20, 3.5}, {2, "B", 21, 3.8}, ...};
 *   int count = 2;
 *   if (deleteStudentByID(students, &count, 1)) {
 *       printf("Xoa thanh cong! So luong con lai: %d\n", count);
 *   } else {
 *       printf("Xoa that bai (ID khong ton tai)!\n");
 *   }
 */
int deleteStudentByID(struct Student students[], int *count, int deleteId) {
    // Kiểm tra mảng có hợp lệ không
    if (students == NULL || count == NULL) {
        return 0;
    }
    
    // Kiểm tra ID hợp lệ (ID phải dương)
    if (deleteId < 0) {
        printf("Loi: ID khong hop le (ID phai >= 0)!\n");
        return 0;
    }
    
    // Kiểm tra danh sách có rỗng không
    if (*count <= 0) {
        printf("Loi: Danh sach rong, khong co gi de xoa!\n");
        return 0;
    }
    
    // Tìm vị trí của sinh viên có ID cần xóa
    int foundIndex = -1;  // -1 nghĩa là chưa tìm thấy
    for (int i = 0; i < *count; i++) {
        if (students[i].id == deleteId) {
            foundIndex = i;  // Lưu vị trí tìm thấy
            break;  // Dừng vòng lặp khi đã tìm thấy
        }
    }
    
    // Kiểm tra có tìm thấy sinh viên không
    if (foundIndex == -1) {
        printf("Loi: Khong tim thay sinh vien voi ID = %d!\n", deleteId);
        return 0;  // Trả về 0 vì không tìm thấy
    }
    
    // Xóa sinh viên bằng cách dịch chuyển các phần tử phía sau lên trước
    // Duyệt từ vị trí cần xóa đến cuối danh sách
    for (int i = foundIndex; i < *count - 1; i++) {
        students[i] = students[i + 1];  // Dịch chuyển phần tử sau lên trước
    }
    
    // Giảm số lượng sinh viên xuống 1
    (*count)--;
    
    return 1;  // Trả về 1 nếu xóa thành công
}

// Hàm copy mảng để test (tránh thay đổi mảng gốc)
void copyStudents(struct Student dest[], struct Student src[], int count) {
    for (int i = 0; i < count; i++) {
        dest[i] = src[i];
    }
}

// Hàm test thêm sinh viên
void testAddStudent(struct Student students[], int *count, int maxCount, 
                    struct Student newStudent, const char* testCase) {
    printf("\n=== TEST CASE: %s ===\n", testCase);
    printf("Sinh vien can them: ID=%d, Ten=%s, Tuoi=%d, GPA=%.2f\n", 
           newStudent.id, newStudent.name, newStudent.age, newStudent.gpa);
    printf("So luong sinh vien truoc khi them: %d\n", *count);
    
    // In danh sách trước khi thêm
    if (*count > 0) {
        printf("\nDanh sach truoc khi them:");
        printStudents(students, *count);
    }
    
    // Thêm sinh viên
    int result = addStudent(students, count, maxCount, newStudent);
    
    // In kết quả
    if (result) {
        printf(">>> KET QUA: Them thanh cong!\n");
        printf("So luong sinh vien sau khi them: %d\n", *count);
        printf("\nDanh sach sau khi them:");
        printStudents(students, *count);
    } else {
        printf(">>> KET QUA: Them that bai!\n");
        printf("So luong sinh vien khong doi: %d\n", *count);
    }
    printf("----------------------------------------\n");
}

// Hàm test xóa sinh viên
void testDeleteStudent(struct Student students[], int *count, 
                       int deleteId, const char* testCase) {
    printf("\n=== TEST CASE: %s ===\n", testCase);
    printf("ID sinh vien can xoa: %d\n", deleteId);
    printf("So luong sinh vien truoc khi xoa: %d\n", *count);
    
    // In danh sách trước khi xóa
    if (*count > 0) {
        printf("\nDanh sach truoc khi xoa:");
        printStudents(students, *count);
    }
    
    // Xóa sinh viên
    int result = deleteStudentByID(students, count, deleteId);
    
    // In kết quả
    if (result) {
        printf(">>> KET QUA: Xoa thanh cong!\n");
        printf("So luong sinh vien sau khi xoa: %d\n", *count);
        if (*count > 0) {
            printf("\nDanh sach sau khi xoa:");
            printStudents(students, *count);
        } else {
            printf("Danh sach da rong!\n");
        }
    } else {
        printf(">>> KET QUA: Xoa that bai!\n");
        printf("So luong sinh vien khong doi: %d\n", *count);
    }
    printf("----------------------------------------\n");
}

int main() {
    printf("=== CHUONG TRINH THEM VA XOA SINH VIEN ===\n");
    
    // Khởi tạo danh sách sinh viên mẫu
    struct Student originalStudents[10] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 19, 3.2}
    };
    int originalCount = 3;
    int maxCount = 10;
    
    printf("\n=== DANH SACH SINH VIEN BAN DAU ===\n");
    printStudents(originalStudents, originalCount);
    
    // Test Case 1: Thêm sinh viên thành công (ID mới)
    struct Student testStudents1[10];
    int count1 = originalCount;
    copyStudents(testStudents1, originalStudents, originalCount);
    
    struct Student newStudent1 = {4, "Pham Thi D", 22, 3.9};
    testAddStudent(testStudents1, &count1, maxCount, newStudent1, 
                   "Them sinh vien thanh cong (ID moi)");
    
    // Test Case 2: Thêm sinh viên trùng ID
    struct Student testStudents2[10];
    int count2 = originalCount;
    copyStudents(testStudents2, originalStudents, originalCount);
    
    struct Student newStudent2 = {2, "Tran Van E", 20, 3.6};  // ID trùng với ID=2
    testAddStudent(testStudents2, &count2, maxCount, newStudent2, 
                   "Them sinh vien trung ID (ID = 2)");
    
    // Test Case 3: Thêm sinh viên với ID âm (không hợp lệ)
    struct Student testStudents3[10];
    int count3 = originalCount;
    copyStudents(testStudents3, originalStudents, originalCount);
    
    struct Student newStudent3 = {-1, "Hoang Van F", 21, 3.7};  // ID âm
    testAddStudent(testStudents3, &count3, maxCount, newStudent3, 
                   "Them sinh vien voi ID am (khong hop le)");
    
    // Test Case 4: Xóa sinh viên thành công (ID tồn tại)
    struct Student testStudents4[10];
    int count4 = originalCount;
    copyStudents(testStudents4, originalStudents, originalCount);
    
    testDeleteStudent(testStudents4, &count4, 2, 
                      "Xoa sinh vien thanh cong (ID = 2)");
    
    // Test Case 5: Xóa sinh viên không tồn tại
    struct Student testStudents5[10];
    int count5 = originalCount;
    copyStudents(testStudents5, originalStudents, originalCount);
    
    testDeleteStudent(testStudents5, &count5, 10, 
                      "Xoa sinh vien khong ton tai (ID = 10)");
    
    // Test Case 6: Xóa sinh viên với ID âm (không hợp lệ)
    struct Student testStudents6[10];
    int count6 = originalCount;
    copyStudents(testStudents6, originalStudents, originalCount);
    
    testDeleteStudent(testStudents6, &count6, -1, 
                      "Xoa sinh vien voi ID am (khong hop le)");
    
    // Test Case 7: Xóa tất cả sinh viên
    struct Student testStudents7[10];
    int count7 = originalCount;
    copyStudents(testStudents7, originalStudents, originalCount);
    
    printf("\n=== TEST CASE: Xoa tat ca sinh vien ===\n");
    testDeleteStudent(testStudents7, &count7, 1, "Xoa sinh vien ID = 1");
    testDeleteStudent(testStudents7, &count7, 2, "Xoa sinh vien ID = 2");
    testDeleteStudent(testStudents7, &count7, 3, "Xoa sinh vien ID = 3");
    
    // Test Case 8: Thêm nhiều sinh viên liên tiếp
    struct Student testStudents8[10];
    int count8 = originalCount;
    copyStudents(testStudents8, originalStudents, originalCount);
    
    struct Student newStudent4 = {4, "Vu Thi G", 20, 3.4};
    struct Student newStudent5 = {5, "Dao Van H", 21, 3.6};
    
    testAddStudent(testStudents8, &count8, maxCount, newStudent4, 
                   "Them sinh vien thu 1 (ID = 4)");
    testAddStudent(testStudents8, &count8, maxCount, newStudent5, 
                   "Them sinh vien thu 2 (ID = 5)");
    
    printf("\n=== HOAN THANH TAT CA TEST CASE ===\n");
    
    return 0;
}

