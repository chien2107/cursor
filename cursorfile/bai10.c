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

// ==================== CÁC HÀM CHỨC NĂNG ====================

/**
 * Chức năng 1: In danh sách sinh viên ra màn hình dưới dạng bảng
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Số lượng sinh viên trong mảng
 * 
 * @note Chức năng này hiển thị toàn bộ thông tin sinh viên trong danh sách
 *       dưới dạng bảng có định dạng đẹp, dễ đọc
 */
void printStudents(struct Student students[], int count) {
    if (count == 0) {
        printf("\nDanh sach sinh vien rong!\n\n");
        return;
    }
    
    printf("\n");
    printf("+----+------------------+-----+------+\n");
    printf("| ID |      Name        | Age | GPA  |\n");
    printf("+----+------------------+-----+------+\n");
    
    for (int i = 0; i < count; i++) {
        printf("| %-2d | %-16s | %-3d | %-4.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
    
    printf("+----+------------------+-----+------+\n");
    printf("Tong so: %d sinh vien\n\n", count);
}

/**
 * Chức năng 2: Thêm sinh viên mới vào danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Con trỏ đến biến đếm số lượng sinh viên
 * @param maxCount Số lượng tối đa sinh viên có thể lưu
 * @return 1 nếu thành công, 0 nếu thất bại
 * 
 * @note Chức năng này cho phép người dùng nhập thông tin sinh viên mới
 *       và thêm vào danh sách. Kiểm tra trùng ID và danh sách đầy.
 */
int addStudent(struct Student students[], int *count, int maxCount) {
    if (students == NULL || count == NULL) {
        return 0;
    }
    
    // Kiểm tra danh sách đã đầy chưa
    if (*count >= maxCount) {
        printf("Loi: Danh sach da day (toi da %d sinh vien)!\n", maxCount);
        return 0;
    }
    
    struct Student newStudent;
    
    // Nhập thông tin sinh viên mới
    printf("\n=== THEM SINH VIEN MOI ===\n");
    printf("Nhap ID: ");
    scanf("%d", &newStudent.id);
    
    // Kiểm tra ID hợp lệ
    if (newStudent.id < 0) {
        printf("Loi: ID phai >= 0!\n");
        return 0;
    }
    
    // Kiểm tra ID trùng
    for (int i = 0; i < *count; i++) {
        if (students[i].id == newStudent.id) {
            printf("Loi: ID %d da ton tai!\n", newStudent.id);
            return 0;
        }
    }
    
    printf("Nhap ten: ");
    getchar();
    fgets(newStudent.name, sizeof(newStudent.name), stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = 0;
    
    printf("Nhap tuoi: ");
    scanf("%d", &newStudent.age);
    
    printf("Nhap GPA: ");
    scanf("%f", &newStudent.gpa);
    
    // Thêm vào danh sách
    students[*count] = newStudent;
    (*count)++;
    
    printf("Them sinh vien thanh cong!\n");
    return 1;
}

/**
 * Chức năng 3: Xóa sinh viên theo ID
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Con trỏ đến biến đếm số lượng sinh viên
 * @return 1 nếu thành công, 0 nếu thất bại
 * 
 * @note Chức năng này cho phép người dùng nhập ID và xóa sinh viên
 *       có ID tương ứng khỏi danh sách. Dịch chuyển các phần tử sau lên.
 */
int deleteStudentByID(struct Student students[], int *count) {
    if (students == NULL || count == NULL || *count <= 0) {
        printf("Loi: Danh sach rong!\n");
        return 0;
    }
    
    int deleteId;
    printf("\n=== XOA SINH VIEN ===\n");
    printf("Nhap ID sinh vien can xoa: ");
    scanf("%d", &deleteId);
    
    if (deleteId < 0) {
        printf("Loi: ID phai >= 0!\n");
        return 0;
    }
    
    // Tìm vị trí sinh viên cần xóa
    int foundIndex = -1;
    for (int i = 0; i < *count; i++) {
        if (students[i].id == deleteId) {
            foundIndex = i;
            break;
        }
    }
    
    if (foundIndex == -1) {
        printf("Khong tim thay sinh vien voi ID = %d!\n", deleteId);
        return 0;
    }
    
    // Dịch chuyển các phần tử sau lên trước
    for (int i = foundIndex; i < *count - 1; i++) {
        students[i] = students[i + 1];
    }
    
    (*count)--;
    printf("Xoa sinh vien thanh cong!\n");
    return 1;
}

/**
 * Chức năng 4: Tìm kiếm sinh viên theo ID
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Số lượng sinh viên trong mảng
 * @return Con trỏ đến sinh viên tìm thấy, NULL nếu không tìm thấy
 * 
 * @note Chức năng này cho phép người dùng nhập ID và tìm kiếm
 *       sinh viên có ID tương ứng trong danh sách.
 */
struct Student* searchByID(struct Student students[], int count) {
    if (count <= 0) {
        printf("Danh sach rong!\n");
        return NULL;
    }
    
    int searchId;
    printf("\n=== TIM KIEM SINH VIEN ===\n");
    printf("Nhap ID can tim: ");
    scanf("%d", &searchId);
    
    if (searchId < 0) {
        printf("Loi: ID phai >= 0!\n");
        return NULL;
    }
    
    // Tìm kiếm tuyến tính
    for (int i = 0; i < count; i++) {
        if (students[i].id == searchId) {
            return &students[i];
        }
    }
    
    return NULL;
}

/**
 * Chức năng 5: Tính GPA trung bình của danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Số lượng sinh viên trong mảng
 * @return GPA trung bình, -1.0 nếu danh sách rỗng
 * 
 * @note Chức năng này tính toán và hiển thị GPA trung bình
 *       của tất cả sinh viên trong danh sách.
 */
float calculateAverageGPA(struct Student students[], int count) {
    if (count <= 0 || students == NULL) {
        return -1.0;
    }
    
    float sum = 0.0;
    for (int i = 0; i < count; i++) {
        sum += students[i].gpa;
    }
    
    return sum / count;
}

/**
 * Chức năng 6: Sắp xếp danh sách sinh viên theo GPA tăng dần
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Số lượng sinh viên trong mảng
 * 
 * @note Chức năng này sắp xếp danh sách sinh viên theo GPA từ thấp đến cao
 *       sử dụng thuật toán Selection Sort.
 */
void sortByGPA(struct Student students[], int count) {
    if (count <= 1 || students == NULL) {
        return;
    }
    
    // Selection Sort
    for (int i = 0; i < count - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < count; j++) {
            if (students[j].gpa < students[minIndex].gpa) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            struct Student temp = students[i];
            students[i] = students[minIndex];
            students[minIndex] = temp;
        }
    }
}

/**
 * Chức năng 7: Lưu danh sách sinh viên vào file
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param count Số lượng sinh viên trong mảng
 * @return 1 nếu thành công, 0 nếu thất bại
 * 
 * @note Chức năng này lưu toàn bộ danh sách sinh viên vào file text
 *       với định dạng bảng dễ đọc.
 */
int saveToFile(struct Student students[], int count) {
    char filename[100];
    printf("\n=== LUU VAO FILE ===\n");
    printf("Nhap ten file (vi du: students.txt): ");
    getchar();
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0;
    
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Loi: Khong the tao file %s!\n", filename);
        return 0;
    }
    
    fprintf(file, "+----+------------------+-----+------+\n");
    fprintf(file, "| ID |      Name        | Age | GPA  |\n");
    fprintf(file, "+----+------------------+-----+------+\n");
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "| %-2d | %-16s | %-3d | %-4.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    
    fprintf(file, "+----+------------------+-----+------+\n");
    fprintf(file, "\nTong so sinh vien: %d\n", count);
    
    fclose(file);
    printf("Luu file %s thanh cong!\n", filename);
    return 1;
}

/**
 * Chức năng 8: Đọc danh sách sinh viên từ file
 * 
 * @param students Mảng để lưu danh sách sinh viên đọc được
 * @param maxCount Số lượng tối đa sinh viên có thể đọc
 * @return Số lượng sinh viên đã đọc, -1 nếu có lỗi
 * 
 * @note Chức năng này đọc dữ liệu sinh viên từ file text
 *       và nạp vào danh sách trong chương trình.
 */
int loadFromFile(struct Student students[], int maxCount) {
    char filename[100];
    printf("\n=== DOC TU FILE ===\n");
    printf("Nhap ten file (vi du: students.txt): ");
    getchar();
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0;
    
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Loi: Khong the mo file %s!\n", filename);
        return -1;
    }
    
    char line[200];
    int count = 0;
    
    while (fgets(line, sizeof(line), file) != NULL && count < maxCount) {
        if (strstr(line, "+----") != NULL || 
            strstr(line, "| ID |") != NULL ||
            strstr(line, "Tong so sinh vien") != NULL) {
            continue;
        }
        
        if (line[0] == '|' && strstr(line, "|") != NULL) {
            int id, age;
            float gpa;
            char name[50];
            
            if (sscanf(line, "| %d | %49[^|] | %d | %f |", &id, name, &age, &gpa) == 4) {
                int len = strlen(name);
                while (len > 0 && name[len-1] == ' ') {
                    name[len-1] = '\0';
                    len--;
                }
                int start = 0;
                while (name[start] == ' ') {
                    start++;
                }
                
                students[count].id = id;
                strcpy(students[count].name, name + start);
                students[count].age = age;
                students[count].gpa = gpa;
                count++;
            }
        }
    }
    
    fclose(file);
    printf("Doc file %s thanh cong (%d sinh vien)!\n", filename, count);
    return count;
}

// ==================== MENU VÀ LUỒNG CHẠY ====================

/**
 * Hiển thị menu chính của chương trình
 * 
 * @note Menu này hiển thị tất cả các chức năng có sẵn
 *       và yêu cầu người dùng chọn một chức năng.
 */
void displayMenu() {
    printf("\n");
    printf("========================================\n");
    printf("    HE THONG QUAN LY SINH VIEN\n");
    printf("========================================\n");
    printf("1. Hien thi danh sach sinh vien\n");
    printf("2. Them sinh vien moi\n");
    printf("3. Xoa sinh vien theo ID\n");
    printf("4. Tim kiem sinh vien theo ID\n");
    printf("5. Tinh GPA trung binh\n");
    printf("6. Sap xep theo GPA\n");
    printf("7. Luu danh sach vao file\n");
    printf("8. Doc danh sach tu file\n");
    printf("9. Thoat chuong trinh\n");
    printf("========================================\n");
    printf("Lua chon cua ban: ");
}

/**
 * LUỒNG CHẠY CHƯƠNG TRÌNH:
 * 
 * 1. KHỞI TẠO:
 *    - Khai báo mảng students để lưu danh sách sinh viên
 *    - Khởi tạo 10 sinh viên giả lập để test
 *    - Khởi tạo biến count = 10 (số lượng sinh viên ban đầu)
 * 
 * 2. VÒNG LẶP MENU CHÍNH:
 *    - Hiển thị menu với các chức năng
 *    - Đọc lựa chọn từ người dùng
 *    - Xử lý từng chức năng tương ứng:
 * 
 *      Chức năng 1: In danh sách
 *        → Gọi printStudents() để hiển thị toàn bộ danh sách
 * 
 *      Chức năng 2: Thêm sinh viên
 *        → Gọi addStudent() để nhập và thêm sinh viên mới
 *        → Cập nhật biến count
 * 
 *      Chức năng 3: Xóa sinh viên
 *        → Gọi deleteStudentByID() để xóa sinh viên theo ID
 *        → Cập nhật biến count
 * 
 *      Chức năng 4: Tìm kiếm
 *        → Gọi searchByID() để tìm và hiển thị thông tin sinh viên
 * 
 *      Chức năng 5: Tính GPA trung bình
 *        → Gọi calculateAverageGPA() và hiển thị kết quả
 * 
 *      Chức năng 6: Sắp xếp
 *        → Gọi sortByGPA() để sắp xếp danh sách
 *        → Hiển thị danh sách sau khi sắp xếp
 * 
 *      Chức năng 7: Lưu file
 *        → Gọi saveToFile() để lưu danh sách vào file
 * 
 *      Chức năng 8: Đọc file
 *        → Gọi loadFromFile() để đọc danh sách từ file
 *        → Cập nhật danh sách và biến count
 * 
 *      Chức năng 9: Thoát
 *        → Thoát khỏi vòng lặp và kết thúc chương trình
 * 
 * 3. KẾT THÚC:
 *    - Hiển thị thông báo cảm ơn
 *    - Kết thúc chương trình
 * 
 * LƯU Ý: Vòng lặp menu sẽ tiếp tục cho đến khi người dùng chọn chức năng 9 (Thoát)
 */
int main() {
    // Khởi tạo mảng và biến
    struct Student students[50];  // Mảng tối đa 50 sinh viên
    int count = 0;                // Số lượng sinh viên hiện tại
    int maxCount = 50;           // Số lượng tối đa
    int choice;                  // Lựa chọn của người dùng
    
    // Tạo 10 sinh viên giả lập để test
    printf("=== KHOI TAO DU LIEU MAU ===\n");
    struct Student sampleStudents[10] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 19, 3.2},
        {4, "Pham Thi D", 22, 3.9},
        {5, "Hoang Van E", 20, 3.4},
        {6, "Vu Thi F", 21, 3.6},
        {7, "Dao Van G", 19, 3.7},
        {8, "Bui Thi H", 22, 3.1},
        {9, "Dang Van I", 20, 3.8},
        {10, "Ly Thi K", 21, 4.0}
    };
    
    // Copy dữ liệu mẫu vào mảng chính
    for (int i = 0; i < 10; i++) {
        students[i] = sampleStudents[i];
    }
    count = 10;
    
    printf("Da khoi tao %d sinh vien mau!\n", count);
    
    // Vòng lặp menu chính - lặp lại cho đến khi chọn thoát
    while (1) {
        // Hiển thị menu
        displayMenu();
        
        // Đọc lựa chọn từ người dùng
        scanf("%d", &choice);
        
        // Xử lý từng chức năng
        switch (choice) {
            case 1:  // Chức năng 1: Hiển thị danh sách
                printf("\n=== DANH SACH SINH VIEN ===\n");
                printStudents(students, count);
                break;
                
            case 2:  // Chức năng 2: Thêm sinh viên
                if (addStudent(students, &count, maxCount)) {
                    printf("\nDanh sach sau khi them:\n");
                    printStudents(students, count);
                }
                break;
                
            case 3:  // Chức năng 3: Xóa sinh viên
                if (deleteStudentByID(students, &count)) {
                    printf("\nDanh sach sau khi xoa:\n");
                    printStudents(students, count);
                }
                break;
                
            case 4:  // Chức năng 4: Tìm kiếm
                {
                    struct Student *found = searchByID(students, count);
                    if (found != NULL) {
                        printf("\nTim thay sinh vien:\n");
                        printf("+----+------------------+-----+------+\n");
                        printf("| ID |      Name        | Age | GPA  |\n");
                        printf("+----+------------------+-----+------+\n");
                        printf("| %-2d | %-16s | %-3d | %-4.2f |\n",
                               found->id, found->name, found->age, found->gpa);
                        printf("+----+------------------+-----+------+\n");
                    } else {
                        printf("Khong tim thay sinh vien!\n");
                    }
                }
                break;
                
            case 5:  // Chức năng 5: Tính GPA trung bình
                {
                    float avg = calculateAverageGPA(students, count);
                    if (avg >= 0) {
                        printf("\n=== GPA TRUNG BINH ===\n");
                        printf("GPA trung binh cua %d sinh vien: %.2f\n", count, avg);
                    } else {
                        printf("Danh sach rong, khong the tinh GPA!\n");
                    }
                }
                break;
                
            case 6:  // Chức năng 6: Sắp xếp theo GPA
                {
                    printf("\n=== SAP XEP THEO GPA ===\n");
                    sortByGPA(students, count);
                    printf("Da sap xep xong! Danh sach sau khi sap xep:\n");
                    printStudents(students, count);
                }
                break;
                
            case 7:  // Chức năng 7: Lưu vào file
                saveToFile(students, count);
                break;
                
            case 8:  // Chức năng 8: Đọc từ file
                {
                    int loadedCount = loadFromFile(students, maxCount);
                    if (loadedCount >= 0) {
                        count = loadedCount;
                        printf("\nDanh sach sau khi doc:\n");
                        printStudents(students, count);
                    }
                }
                break;
                
            case 9:  // Chức năng 9: Thoát
                printf("\nCam on ban da su dung chuong trinh!\n");
                printf("Hen gap lai!\n");
                return 0;  // Thoát chương trình
                
            default:  // Lựa chọn không hợp lệ
                printf("\nLua chon khong hop le! Vui long chon tu 1 den 9.\n");
                break;
        }
        
        // Tạm dừng để người dùng xem kết quả
        printf("\nNhan Enter de tiep tuc...");
        getchar();
        getchar();
    }
    
    return 0;
}

