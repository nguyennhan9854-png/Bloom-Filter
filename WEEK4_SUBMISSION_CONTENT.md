# Nội dung điền biểu mẫu báo cáo tuần 4

Do Claude (AI) soạn ngày 26/12/2026 (cập nhật 23:50) từ minh chứng thật và xác nhận của nhóm. Nhóm đọc lại trước khi nộp.

Copy phần giữa hai đường kẻ vào ô "Nội dung". Các ô khai báo AI lấy từ AI_DECLARATION_WEEK4.md.

- Tuần: Tuần 4
- Tệp đính kèm đề xuất: docs/Final_Report.pdf (báo cáo tổng kết) và docs/Week4_Report.pdf (báo cáo tuần 4); link GitHub nhánh week4.
- Có dùng AI: Có

---

## TUẦN 4 - BLOOM FILTER FOR APPROXIMATE MEMBERSHIP

Môn: Data Structures and Algorithms (DASA240179E_01FIE). GVHD: Huỳnh Xuân Phụng.
- Nguyễn Trọng Nhân - 25110047 (Core Algorithm)
- Phan Văn Hải Luân - 25110040 (Testing & Analysis)

### 1. Phản hồi ba nhận xét tuần 3 của thầy

- (1) Sanitizer - đã hoàn thành: file week3_sanitizer_tests.txt cũ chỉ lưu stdout nên trùng hoàn toàn với log test thường (SHA 4dbd8f9d...), không chứng minh được đã bật sanitizer. Tuần 4 nhóm chạy lại sanitizer thật trên commit tuần 3 (8cde18d) bằng script ghi đủ cờ -fsanitize=address,undefined ở bước biên dịch và link, ldd (libasan, libubsan), 3 chương trình canary cố ý có lỗi đều bị phát hiện, stdout, stderr và exit code. Kết quả: 81/81 test PASS, 0 lỗi ASan/UBSan/LSan, kể cả khi chạy toàn bộ thực nghiệm tuần 3. Đã sửa mô tả W3-03 trong Evidence_Index. Minh chứng: results/week4/sanitizer/ kèm SHA256SUMS.txt.
- (2) Windows - đã hoàn thành: Nhân chạy script thu log trên máy Windows 11 cá nhân ngày 26/12/2026, 22:17:53 đến 22:18:40 (commit d83efa6, GCC 16.2.0 MSYS2 UCRT64): 0 cảnh báo, 81/81 test PASS, 80/80 dòng thực nghiệm, 20/20 dòng so sánh hash, 16/16 dòng benchmark và 6/6 digest khớp Linux ở các cột xác định, FN = 0, exit code 0, ALL CHECKS PASSED. Thư mục results/week4/windows/nhan/run_20261226_221753 có SHA256SUMS.txt cho 14 file; kiểm tra lại trên Linux: 14/14 khớp.
- (3) Giờ công - hoàn thành một phần: Nhân 15 giờ, Luân 15 giờ, tổng 30 giờ (hai bạn tự xác nhận). Phần có mốc thời gian cụ thể: lịch sử git trên máy Nhân (22:09:45 lấy nhánh week4, 22:10:17 checkout) và log Windows (22:17:53 đến 22:18:40). Phần còn lại là tự khai; Nhân quên lưu một số minh chứng thời gian. Giới hạn này được ghi rõ trong docs/week4/Hours_Confirmation.md. Từ nay nhóm ghi mỗi phiên làm việc một dòng có giờ bắt đầu, giờ kết thúc và minh chứng trong docs/week4/Hours_Log.csv.

### 2. Công việc đã hoàn thành trong tuần 4

- Kiểm định mã nguồn (không phát hiện lỗi mới, không sửa mã nguồn), phân tích tĩnh bằng GCC -fanalyzer và clang-tidy.
- Regression trên Linux: build Release và Debug không cảnh báo, 81/81 PASS, CTest đạt, đủ 71 test tuần 2 với giá trị mong đợi không đổi, chạy lại thực nghiệm tuần 2 và tuần 3 cho đúng từng giá trị xác định, kiểm tra Python độc lập khớp.
- Kiểm tra lại toàn bộ số liệu thực nghiệm từ CSV: 0 sai lệch. Đính chính: "FPR thấp nhất ở k = 7" chỉ đúng trong nhóm m = 500.000; xét cả 8 cấu hình thì E04 thấp nhất.
- Báo cáo tổng kết toàn dự án (docs/Final_Report.pdf) và báo cáo tuần 4 (docs/Week4_Report.pdf).
- Tài liệu vấn đáp cho từng người (câu hỏi và đáp án tách riêng), mô phỏng vấn đáp 3 vòng, kịch bản demo đã chạy thử.

### 3. Công việc của từng thành viên (theo xác nhận)

- Nguyễn Trọng Nhân: push nhánh week4; chạy script minh chứng Windows trên máy cá nhân và tự kiểm tra log, SHA-256; kiểm tra kết quả kiểm thử, thực nghiệm và đối chiếu Linux; cùng Luân rà soát mã nguồn, thuật toán, chiến lược băm và kết quả; luyện vấn đáp cùng Luân. 15 giờ.
- Phan Văn Hải Luân: cùng Nhân nghiên cứu và rà soát thuật toán, mã nguồn, dữ liệu, phương pháp thực nghiệm và kết quả; cùng phân tích minh chứng kỹ thuật và kiểm tra nội dung trước khi nộp; luyện vấn đáp cùng Nhân. 15 giờ. (Luân không chạy Windows trên máy riêng.)
- Mã nguồn, test, script và tài liệu do AI tạo; hai bạn không ghi là tự lập trình độc lập.

### 4. Công việc AI hỗ trợ

- Claude (Claude Opus 5.5): viết script, chạy kiểm tra trên Linux, kiểm tra log Windows, phân tích và viết tài liệu tuần 4.
- ChatGPT (GPT-6.2): phân tích nhận xét của thầy, soạn master prompt và prompt hoàn thiện tuần 4.

### 5. Kết quả kiểm thử

- Linux (g++ 13.3.0): 81/81 PASS, 0 warning, sanitizer 0 lỗi, FN = 0 trong cả 160 lượt thực nghiệm.
- Windows (Nhân, g++ 16.2.0): 81/81 PASS, 0 warning, kết quả khớp Linux.

### 6. Giờ công tuần 4

| Thành viên | Tổng giờ (tự xác nhận) | Phần có mốc thời gian |
|---|---|---|
| Nguyễn Trọng Nhân | 15 giờ | khoảng 10 phút (26/12, 22:09 đến 22:19) |
| Phan Văn Hải Luân | 15 giờ | chưa có |
| Tổng | 30 giờ | |

### 7. Vấn đề còn tồn tại

- Phần lớn giờ công tuần 4 chưa có mốc thời gian (yêu cầu 3 mới đạt một phần).
- Sanitizer chỉ chạy trên Linux; Windows mới kiểm tra trên một máy.
- Quyền phân phối lại danh sách từ chưa rõ nên dữ liệu được tải bằng script, không lưu trong repository.

### 8. Repository

- https://github.com/nguyennhan9854-png/Bloom-Filter/tree/week4 (commit cuối: xem GitHub sau khi push bản cập nhật)
- Chi tiết sử dụng AI: docs/AI_Usage_Log.md (mục 29 và 30), AI_DECLARATION_WEEK4.md.

---
