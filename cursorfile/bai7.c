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
 * Sắp xếp danh sách sinh viên theo GPA tăng dần (từ thấp đến cao)
 * Sử dụng thuật toán Selection Sort
 * 
 * @param students Mảng chứa danh sách sinh viên cần sắp xếp
 * @param count Số lượng sinh viên trong mảng
 * 
 * @note Logic thuật toán Selection Sort:
 *       1. Duyệt qua mảng từ đầu đến cuối
 *       2. Ở mỗi vị trí i, tìm phần tử có GPA nhỏ nhất trong phần còn lại (từ i+1 đến cuối)
 *       3. Hoán đổi phần tử nhỏ nhất tìm được với phần tử ở vị trí i
 *       4. Lặp lại cho đến khi duyệt hết mảng
 * 
 *       Độ phức tạp: O(n²) - với n là số lượng sinh viên
 *       - Vòng lặp ngoài: n lần
 *       - Vòng lặp trong: n-1, n-2, ..., 1 lần
 *       - Tổng: n*(n-1)/2 ≈ n²/2
 * 
 *       Ưu điểm:
 *       - Đơn giản, dễ hiểu
 *       - Luôn hoán đổi tối đa n-1 lần (ít hơn Bubble Sort)
 *       - Ổn định nếu xử lý đúng (giữ nguyên thứ tự các phần tử có GPA bằng nhau)
 * 
 * @example
 *   struct Student students[5] = {
 *       {1, "A", 20, 3.5},
 *       {2, "B", 21, 2.8},
 *       {3, "C", 19, 3.9}
 *   };
 *   sortByGPA(students, 3);
 *   // Sau khi sắp xếp: B(2.8), A(3.5), C(3.9)
 */
void sortByGPA(struct Student students[], int count) {
    // Kiểm tra danh sách rỗng hoặc chỉ có 1 phần tử
    if (count <= 1 || students == NULL) {
        return;  // Không cần sắp xếp
    }
    
    // Selection Sort: Sắp xếp tăng dần theo GPA
    for (int i = 0; i < count - 1; i++) {
        // Tìm vị trí phần tử có GPA nhỏ nhất trong phần còn lại
        int minIndex = i;  // Giả sử phần tử hiện tại là nhỏ nhất
        
        for (int j = i + 1; j < count; j++) {
            // So sánh GPA: nếu GPA của phần tử j nhỏ hơn GPA của phần tử minIndex
            if (students[j].gpa < students[minIndex].gpa) {
                minIndex = j;  // Cập nhật vị trí phần tử nhỏ nhất
            }
        }
        
        // Hoán đổi phần tử nhỏ nhất với phần tử ở vị trí i
        if (minIndex != i) {
            struct Student temp = students[i];
            students[i] = students[minIndex];
            students[minIndex] = temp;
        }
    }
}

// Hàm copy mảng để test (tránh thay đổi mảng gốc)
void copyStudents(struct Student dest[], struct Student src[], int count) {
    for (int i = 0; i < count; i++) {
        dest[i] = src[i];
    }
}

// Hàm test sắp xếp
void testSort(struct Student students[], int count, const char* testCase) {
    printf("\n=== TEST CASE: %s ===\n", testCase);
    printf("So luong sinh vien: %d\n", count);
    
    if (count > 0) {
        // In danh sách trước khi sắp xếp
        printf("\n--- TRUOC KHI SAP XEP ---");
        printStudents(students, count);
        
        // In GPA để dễ theo dõi
        printf("GPA truoc khi sap xep: ");
        for (int i = 0; i < count; i++) {
            printf("%.2f ", students[i].gpa);
        }
        printf("\n");
        
        // Tạo bản copy để sắp xếp (tránh thay đổi mảng gốc)
        struct Student sorted[20];
        copyStudents(sorted, students, count);
        
        // Sắp xếp
        sortByGPA(sorted, count);
        
        // In danh sách sau khi sắp xếp
        printf("\n--- SAU KHI SAP XEP ---");
        printStudents(sorted, count);
        
        // In GPA sau khi sắp xếp
        printf("GPA sau khi sap xep: ");
        for (int i = 0; i < count; i++) {
            printf("%.2f ", sorted[i].gpa);
        }
        printf("\n");
        
        // Kiểm tra kết quả sắp xếp
        int isSorted = 1;
        for (int i = 0; i < count - 1; i++) {
            if (sorted[i].gpa > sorted[i + 1].gpa) {
                isSorted = 0;
                break;
            }
        }
        
        if (isSorted) {
            printf(">>> KET QUA: Sap xep thanh cong! (GPA tang dan)\n");
        } else {
            printf(">>> KET QUA: LOI! Sap xep khong dung!\n");
        }
    } else {
        printf("Danh sach rong (khong co sinh vien de sap xep)\n");
    }
    printf("----------------------------------------\n");
}

int main() {
    printf("=== CHUONG TRINH SAP XEP SINH VIEN THEO GPA ===\n");
    printf("Su dung thuat toan Selection Sort\n");
    
    // Test Case 1: GPA bằng nhau
    struct Student sameGPA[5] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.5},
        {3, "Le Van C", 19, 3.5},
        {4, "Pham Thi D", 22, 3.5},
        {5, "Hoang Van E", 20, 3.5}
    };
    testSort(sameGPA, 5, "GPA bang nhau (tat ca deu 3.5)");
    
    // Test Case 2: GPA tăng dần sẵn (đã được sắp xếp)
    struct Student ascendingGPA[5] = {
        {1, "Student 1", 20, 2.0},
        {2, "Student 2", 21, 2.5},
        {3, "Student 3", 22, 3.0},
        {4, "Student 4", 23, 3.5},
        {5, "Student 5", 24, 4.0}
    };
    testSort(ascendingGPA, 5, "GPA tang dan san (da duoc sap xep)");
    
    // Test Case 3: GPA ngẫu nhiên (chưa sắp xếp)
    struct Student randomGPA[8] = {
        {1, "Nguyen Van A", 20, 3.9},   // Cao
        {2, "Tran Thi B", 21, 2.3},    // Thấp
        {3, "Le Van C", 19, 3.1},      // Trung bình
        {4, "Pham Thi D", 22, 4.0},    // Cao nhất
        {5, "Hoang Van E", 20, 2.0},   // Thấp nhất
        {6, "Vu Thi F", 21, 3.7},      // Cao
        {7, "Dao Van G", 19, 2.8},     // Thấp
        {8, "Bui Thi H", 22, 3.5}      // Trung bình cao
    };
    testSort(randomGPA, 8, "GPA ngau nhien (chua sap xep)");
    
    // Test Case 4: GPA giảm dần (ngược lại)
    struct Student descendingGPA[4] = {
        {1, "Student 1", 20, 4.0},
        {2, "Student 2", 21, 3.5},
        {3, "Student 3", 22, 3.0},
        {4, "Student 4", 23, 2.5}
    };
    testSort(descendingGPA, 4, "GPA giam dan (can sap xep nguoc lai)");
    
    // Test Case 5: Danh sách rỗng
    struct Student empty[5];
    testSort(empty, 0, "Danh sach rong");
    
    // Test Case 6: Chỉ có 1 sinh viên
    struct Student single[1] = {{1, "Single Student", 20, 3.5}};
    testSort(single, 1, "Danh sach co 1 sinh vien");
    
    printf("\n=== HOAN THANH TAT CA TEST CASE ===\n");
    
    return 0;
}

