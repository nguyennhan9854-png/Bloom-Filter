# Nội dung điền biểu mẫu báo cáo tuần 4 - BẢN NHÁP (DRAFT)

Do Claude (AI) soạn ngày 26/12/2026. Đây là bản nháp vì còn thiếu minh chứng của sinh viên. Trước khi nộp phải bổ sung đúng các chỗ [ĐIỀN SAU] bằng dữ liệu thật:
- Kết quả chạy Windows của Nhân (và của Luân nếu có): ngày giờ, commit, dòng RESULT, đường dẫn thư mục minh chứng.
- Giờ công tuần 4 lấy từ docs/week4/Hours_Summary.md sau khi hai bạn ghi đủ các phiên làm việc vào docs/week4/Hours_Log.csv.
- Xác nhận đã luyện vấn đáp tuần 4 (ghi trong docs/week4/Mock_Oral_Defense.md).
- Commit cuối cùng sau khi push.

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

- (1) Sanitizer: file week3_sanitizer_tests.txt chỉ lưu stdout nên trùng hoàn toàn với log test thường (SHA 4dbd8f9d...), không chứng minh được đã bật sanitizer. Tuần 4 nhóm chạy lại sanitizer thật trên commit tuần 3 (8cde18d) bằng script ghi đủ cờ biên dịch (-fsanitize=address,undefined), lệnh build, ldd (libasan, libubsan), 3 chương trình canary cố ý có lỗi đều bị phát hiện, stdout, stderr và exit code. Kết quả: 81/81 test PASS, 0 lỗi ASan/UBSan/LSan, kể cả khi chạy toàn bộ thực nghiệm tuần 3. Đã sửa mô tả W3-03 trong Evidence_Index. Minh chứng: results/week4/sanitizer/ kèm SHA256SUMS.txt.
- (2) Windows: nhóm đã chuẩn bị script thu log đầy đủ kèm SHA-256 cho từng thành viên (tools/collect_week4_windows_evidence.ps1) và script kiểm tra đối chiếu với Linux. [ĐIỀN SAU: ngày giờ chạy, commit, RESULT, đường dẫn results/week4/windows/nhan/run_...]
- (3) Giờ công: tuần 4 ghi theo từng phiên có ngày, giờ bắt đầu, giờ kết thúc (UTC+7), thời gian nghỉ và minh chứng trong docs/week4/Hours_Log.csv; script tools/summarize_hours.py kiểm tra và tổng hợp. [ĐIỀN SAU: tổng giờ từng người.]

### 2. Công việc đã hoàn thành trong tuần 4

- Kiểm định mã nguồn (không phát hiện lỗi mới, không sửa mã nguồn), phân tích tĩnh bằng GCC -fanalyzer và clang-tidy.
- Regression: build Release và Debug không cảnh báo, 81/81 PASS, CTest đạt, đủ 71 test tuần 2 với giá trị mong đợi không đổi, chạy lại thực nghiệm tuần 2 và tuần 3 cho đúng từng giá trị, kiểm tra Python độc lập khớp.
- Kiểm tra lại toàn bộ số liệu thực nghiệm từ CSV: 0 lỗi. Ghi đính chính: "FPR thấp nhất ở k = 7" chỉ đúng trong nhóm m = 500.000; xét cả 8 cấu hình thì E04 thấp nhất.
- Báo cáo tổng kết toàn dự án (docs/Final_Report.pdf) và báo cáo tuần 4 (docs/Week4_Report.pdf).
- Tài liệu vấn đáp cho từng người (câu hỏi và đáp án tách riêng), mô phỏng vấn đáp 3 vòng, kịch bản demo đã chạy thử.

### 3. Công việc của từng thành viên (theo xác nhận)

- Nguyễn Trọng Nhân: [ĐIỀN SAU: chạy Windows, ghi giờ, luyện vấn đáp, đọc báo cáo, push GitHub.]
- Phan Văn Hải Luân: [ĐIỀN SAU: chạy Windows (nếu có), tự đối chiếu CSV, ghi giờ, luyện vấn đáp.]

### 4. Công việc AI hỗ trợ

- Claude (Claude Opus 5.5): viết script, chạy kiểm tra trên Linux, phân tích và viết tài liệu tuần 4.
- ChatGPT (GPT-6.2): phân tích nhận xét của thầy và soạn master prompt tuần 4.

### 5. Kết quả kiểm thử

- 81/81 PASS (Linux, g++ 13.3.0), 0 warning, sanitizer 0 lỗi, FN = 0 trong cả 160 lượt thực nghiệm.
- Windows tuần 4: [ĐIỀN SAU].

### 6. Giờ công thực tế tuần 4

| Thành viên | Số phiên đã xác nhận | Tổng giờ | Nguồn |
|---|---|---|---|
| Nguyễn Trọng Nhân | [ĐIỀN SAU] | [ĐIỀN SAU] | docs/week4/Hours_Log_Nhan.md |
| Phan Văn Hải Luân | [ĐIỀN SAU] | [ĐIỀN SAU] | docs/week4/Hours_Log_Luan.md |

### 7. Vấn đề còn tồn tại

- Minh chứng Windows và giờ công tuần 4 chờ hai thành viên thực hiện.
- Sanitizer chỉ chạy trên Linux.
- Quyền phân phối lại danh sách từ chưa rõ nên dữ liệu được tải bằng script, không lưu trong repository.

### 8. Repository

- https://github.com/nguyennhan9854-png/Bloom-Filter/tree/week4 [ĐIỀN SAU: commit cuối]
- Chi tiết sử dụng AI: docs/AI_Usage_Log.md (mục 29), AI_DECLARATION_WEEK4.md.

---
