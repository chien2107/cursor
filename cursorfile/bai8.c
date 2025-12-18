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
 * Tạo file dữ liệu giả lập cho một lớp
 * 
 * @param filename Tên file cần tạo (ví dụ: "classA.txt")
 * @param students Mảng chứa danh sách sinh viên của lớp
 * @param count Số lượng sinh viên trong lớp
 * @return 1 nếu thành công, 0 nếu thất bại
 * 
 * @note Bước xử lý:
 *       1. Mở file ở chế độ ghi ("w") - tạo file mới hoặc ghi đè file cũ
 *       2. Kiểm tra file có mở thành công không
 *       3. Ghi tiêu đề bảng vào file
 *       4. Ghi thông tin từng sinh viên vào file theo định dạng bảng
 *       5. Ghi tổng số sinh viên ở cuối file
 *       6. Đóng file và giải phóng tài nguyên
 */
int createClassFile(const char* filename, struct Student students[], int count) {
    // Bước 1: Mở file ở chế độ ghi ("w")
    // - "w" = write mode: tạo file mới hoặc ghi đè nếu file đã tồn tại
    FILE *file = fopen(filename, "w");
    
    // Bước 2: Kiểm tra file có mở thành công không
    // - Nếu file == NULL: có lỗi xảy ra (không đủ quyền, đường dẫn sai, ...)
    if (file == NULL) {
        printf("Loi: Khong the tao file %s!\n", filename);
        return 0;  // Trả về 0 để báo lỗi
    }
    
    // Bước 3: Ghi tiêu đề bảng vào file
    // - Sử dụng fprintf() để ghi dữ liệu có định dạng vào file
    // - Ghi các dòng phân cách và tiêu đề cột
    fprintf(file, "+----+------------------+-----+------+\n");
    fprintf(file, "| ID |      Name        | Age | GPA  |\n");
    fprintf(file, "+----+------------------+-----+------+\n");
    
    // Bước 4: Ghi thông tin từng sinh viên vào file
    // - Duyệt qua mảng students từ đầu đến cuối
    // - Với mỗi sinh viên, ghi thông tin vào file theo định dạng bảng
    // - Sử dụng vòng lặp for để xử lý từng phần tử trong mảng
    for (int i = 0; i < count; i++) {
        fprintf(file, "| %-2d | %-16s | %-3d | %-4.2f |\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    
    // Bước 5: Ghi dòng phân cách cuối và tổng số sinh viên
    // - Ghi dòng phân cách để đóng bảng
    // - Ghi thông tin tổng số sinh viên để dễ kiểm tra
    fprintf(file, "+----+------------------+-----+------+\n");
    fprintf(file, "\nTong so sinh vien: %d\n", count);
    
    // Bước 6: Đóng file và giải phóng tài nguyên
    // - fclose() đóng file và đảm bảo dữ liệu được ghi vào đĩa
    // - Quan trọng: luôn đóng file sau khi sử dụng xong
    fclose(file);
    
    printf("Da tao file %s thanh cong (%d sinh vien)!\n", filename, count);
    return 1;  // Trả về 1 để báo thành công
}

/**
 * Đọc dữ liệu sinh viên từ file
 * 
 * @param filename Tên file cần đọc (ví dụ: "classA.txt")
 * @param students Mảng để lưu danh sách sinh viên đọc được
 * @param maxCount Số lượng tối đa sinh viên có thể đọc
 * @return Số lượng sinh viên đã đọc thành công, -1 nếu có lỗi
 * 
 * @note Bước xử lý đọc nhiều file:
 *       1. Mở file ở chế độ đọc ("r") - chỉ đọc, không ghi
 *       2. Kiểm tra file có mở thành công không (file có tồn tại không)
 *       3. Đọc từng dòng trong file bằng fgets()
 *       4. Phân tích và bỏ qua các dòng không phải dữ liệu (tiêu đề, phân cách)
 *       5. Parse dữ liệu từ dòng hợp lệ vào struct Student
 *       6. Lưu vào mảng students và tăng biến đếm
 *       7. Đóng file sau khi đọc xong
 *       8. Trả về số lượng sinh viên đã đọc
 */
int readClassFile(const char* filename, struct Student students[], int maxCount) {
    // Bước 1: Mở file ở chế độ đọc ("r")
    // - "r" = read mode: chỉ đọc dữ liệu, không ghi
    // - Nếu file không tồn tại, fopen() sẽ trả về NULL
    FILE *file = fopen(filename, "r");
    
    // Bước 2: Kiểm tra file có mở thành công không
    // - Kiểm tra file có tồn tại và có quyền đọc không
    // - Đây là bước quan trọng khi xử lý nhiều file: mỗi file có thể có trạng thái khác nhau
    if (file == NULL) {
        printf("Loi: Khong the mo file %s!\n", filename);
        printf("Kiem tra lai ten file hoac duong dan!\n");
        return -1;  // Trả về -1 để báo lỗi
    }
    
    // Bước 3: Khởi tạo biến để đọc và lưu dữ liệu
    // - line[]: mảng ký tự để lưu từng dòng đọc được
    // - count: biến đếm số lượng sinh viên đã đọc thành công
    char line[200];
    int count = 0;
    
    // Bước 4: Đọc từng dòng trong file
    // - fgets() đọc một dòng từ file vào mảng line
    // - Vòng lặp tiếp tục cho đến khi hết file (fgets trả về NULL)
    // - Điều kiện count < maxCount: đảm bảo không vượt quá kích thước mảng
    while (fgets(line, sizeof(line), file) != NULL && count < maxCount) {
        // Bước 4.1: Phân tích và bỏ qua các dòng không phải dữ liệu
        // - Kiểm tra dòng có chứa tiêu đề, phân cách, hoặc thông tin tổng hợp không
        // - Sử dụng strstr() để tìm chuỗi con trong dòng
        // - Nếu là dòng không phải dữ liệu, bỏ qua bằng continue
        if (strstr(line, "+----") != NULL || 
            strstr(line, "| ID |") != NULL ||
            strstr(line, "Tong so sinh vien") != NULL) {
            continue;  // Bỏ qua dòng này, đọc dòng tiếp theo
        }
        
        // Bước 4.2: Parse dữ liệu từ dòng hợp lệ
        // - Kiểm tra dòng có bắt đầu bằng "|" (dòng dữ liệu sinh viên)
        // - Sử dụng sscanf() để đọc các giá trị từ chuỗi theo định dạng
        // - Định dạng: "| ID | Name | Age | GPA |"
        if (line[0] == '|' && strstr(line, "|") != NULL) {
            int id, age;
            float gpa;
            char name[50];
            
            // Parse dữ liệu: đọc ID, Name, Age, GPA từ dòng
            // - %49[^|]: đọc tối đa 49 ký tự cho đến khi gặp ký tự "|"
            // - Nếu đọc đủ 4 giá trị (== 4), dữ liệu hợp lệ
            if (sscanf(line, "| %d | %49[^|] | %d | %f |", &id, name, &age, &gpa) == 4) {
                // Bước 4.3: Làm sạch dữ liệu tên (loại bỏ khoảng trắng thừa)
                // - Xóa khoảng trắng ở cuối tên
                int len = strlen(name);
                while (len > 0 && name[len-1] == ' ') {
                    name[len-1] = '\0';
                    len--;
                }
                // - Xóa khoảng trắng ở đầu tên
                int start = 0;
                while (name[start] == ' ') {
                    start++;
                }
                
                // Bước 4.4: Lưu dữ liệu vào mảng students
                // - Gán từng trường của struct Student
                // - Sử dụng strcpy() để copy tên (đã làm sạch) vào struct
                students[count].id = id;
                strcpy(students[count].name, name + start);
                students[count].age = age;
                students[count].gpa = gpa;
                
                // Tăng biến đếm sau khi lưu thành công
                count++;
            }
        }
    }
    
    // Bước 5: Đóng file sau khi đọc xong
    // - fclose() đóng file và giải phóng tài nguyên
    // - Quan trọng: luôn đóng file sau khi sử dụng xong
    fclose(file);
    
    // Bước 6: Trả về số lượng sinh viên đã đọc
    // - Nếu count > 0: đọc thành công
    // - Nếu count == 0: file rỗng hoặc không có dữ liệu hợp lệ
    return count;
}

/**
 * Tạo dữ liệu giả lập cho 3 lớp (classA, classB, classC)
 * 
 * @note Hàm này tạo sẵn dữ liệu mẫu cho 3 lớp để test chương trình
 *       Mỗi lớp có số lượng và dữ liệu sinh viên khác nhau
 */
void generateSampleData() {
    printf("\n=== TAO DU LIEU GIA LAP CHO 3 LOP ===\n");
    
    // Tạo dữ liệu cho Class A (5 sinh viên)
    struct Student classA[5] = {
        {1, "Nguyen Van A", 20, 3.5},
        {2, "Tran Thi B", 21, 3.8},
        {3, "Le Van C", 19, 3.2},
        {4, "Pham Thi D", 22, 3.9},
        {5, "Hoang Van E", 20, 3.4}
    };
    createClassFile("classA.txt", classA, 5);
    
    // Tạo dữ liệu cho Class B (6 sinh viên)
    struct Student classB[6] = {
        {1, "Vu Thi F", 21, 3.6},
        {2, "Dao Van G", 20, 3.7},
        {3, "Bui Thi H", 22, 3.1},
        {4, "Dang Van I", 19, 3.8},
        {5, "Ly Thi K", 21, 3.5},
        {6, "Ngo Van L", 20, 3.9}
    };
    createClassFile("classB.txt", classB, 6);
    
    // Tạo dữ liệu cho Class C (4 sinh viên)
    struct Student classC[4] = {
        {1, "Do Thi M", 20, 3.3},
        {2, "Ho Van N", 21, 3.6},
        {3, "Truong Thi O", 22, 3.4},
        {4, "Le Van P", 19, 3.7}
    };
    createClassFile("classC.txt", classC, 4);
    
    printf("\nDa tao xong du lieu cho 3 lop!\n");
    printf("- classA.txt: 5 sinh vien\n");
    printf("- classB.txt: 6 sinh vien\n");
    printf("- classC.txt: 4 sinh vien\n");
}

int main() {
    struct Student students[20];  // Mảng để lưu sinh viên đọc từ file
    char filename[100];          // Mảng để lưu tên file người dùng nhập
    int count;                   // Số lượng sinh viên đọc được
    
    printf("=== CHUONG TRINH QUAN LY NHIEU LOP ===\n");
    printf("Moi lop co file rieng (classA.txt, classB.txt, classC.txt)\n\n");
    
    // Tạo dữ liệu giả lập cho 3 lớp
    generateSampleData();
    
    // Vòng lặp chính: cho phép người dùng đọc nhiều file
    while (1) {
        printf("\n=== MENU ===\n");
        printf("1. Doc du lieu tu file\n");
        printf("2. Thoat\n");
        printf("Lua chon cua ban: ");
        
        int choice;
        scanf("%d", &choice);
        
        // Xóa ký tự xuống dòng còn lại trong buffer
        getchar();
        
        if (choice == 1) {
            // Bước xử lý nhập tên file từ người dùng:
            // 1. Yêu cầu người dùng nhập tên file
            // 2. Đọc tên file vào mảng filename
            // 3. Xóa ký tự xuống dòng ở cuối (nếu có)
            printf("\nNhap ten file de doc (vi du: classA.txt): ");
            fgets(filename, sizeof(filename), stdin);
            
            // Xóa ký tự xuống dòng ở cuối tên file
            filename[strcspn(filename, "\n")] = 0;
            
            // Bước xử lý đọc file:
            // 1. Gọi hàm readClassFile() với tên file người dùng nhập
            // 2. Hàm sẽ mở file, đọc dữ liệu, parse và lưu vào mảng
            // 3. Kiểm tra kết quả đọc (thành công hay thất bại)
            printf("\nDang doc du lieu tu file: %s\n", filename);
            count = readClassFile(filename, students, 20);
            
            // Bước xử lý kết quả:
            // 1. Nếu count > 0: đọc thành công, in danh sách sinh viên
            // 2. Nếu count == -1: có lỗi (file không tồn tại, không đọc được)
            // 3. Nếu count == 0: file rỗng hoặc không có dữ liệu hợp lệ
            if (count > 0) {
                printf("Doc thanh cong %d sinh vien tu file %s!\n", count, filename);
                printf("\n=== DANH SACH SINH VIEN ===\n");
                printStudents(students, count);
            } else if (count == -1) {
                printf("Khong the doc file %s!\n", filename);
                printf("Vui long kiem tra lai ten file.\n");
            } else {
                printf("File %s rong hoac khong co du lieu hop le!\n", filename);
            }
        } else if (choice == 2) {
            printf("Cam on ban da su dung chuong trinh!\n");
            break;  // Thoát khỏi vòng lặp
        } else {
            printf("Lua chon khong hop le! Vui long chon lai.\n");
        }
    }
    
    return 0;
}

