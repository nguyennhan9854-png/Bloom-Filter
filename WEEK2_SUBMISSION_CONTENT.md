# Nội dung điền biểu mẫu báo cáo tuần 2

Do Claude (AI) soạn ngày 2026-12-15. Copy phần giữa hai đường kẻ vào ô "Nội dung (hỗ trợ Markdown)". Các ô khai báo AI lấy từ AI_DECLARATION_WEEK2.md.

**Trước khi nộp:** các mục "Chưa hoàn thành" ở phần 7 là việc của sinh viên. Làm xong mục nào thì sửa dòng đó cho đúng sự thật.

- Tuần: Tuần 2
- Tệp đính kèm: Bloom-Filter-Week2-Technical-Package.zip (khoảng 64 MB; nếu form giới hạn dung lượng thì đính kèm docs/Week2_Report.pdf, khoảng 4 MB, hoặc nộp link GitHub)
- Có dùng AI: Có

---

## TUẦN 2 - BLOOM FILTER FOR APPROXIMATE MEMBERSHIP

Môn: Data Structures and Algorithms (DASA240179E_01FIE). GVHD: Huỳnh Xuân Phụng.
Thành viên:
- Nguyễn Trọng Nhân - 25110047
- Phan Văn Hải Luân - 25110040

### 1. Công việc đã hoàn thành (code do AI hỗ trợ viết)
- Thực nghiệm chính thức 50.000 phần tử thuộc tập + 50.000 phần tử ngoài tập.
- 8 cấu hình m/k (E01-E08), 2 hàm băm (Standard, Mixed), 5 seed: 80 lần chạy, 8 triệu truy vấn.
- Module Experiment và chương trình bloom_week2: đo TP, TN, FP, FN, Accuracy, FPR, FNR, FPR lý thuyết, chênh lệch, khoảng tin cậy Wilson 95%, fill ratio, bộ nhớ, thời gian, số lần kiểm tra bit và Early Exit; xuất CSV.
- So sánh hàm băm: m chẵn 500.000 và m nguyên tố 500.009, Standard và Mixed, k = 7.
- Console BLOOM LAB: menu [9] Week 2 Experiment Lab (chạy 1 cấu hình hoặc cả bộ E01-E08, so sánh hàm băm, xuất CSV); menu [6] thêm Hand-Trace Part D và Part E.
- 14 test mới (T56-T69). 55 test tuần 1 giữ nguyên. Nhân thêm test riêng T-NHAN-01, Luân thêm T-LUAN-01 (tổng 71 test).

### 2. Cấu hình (n = 50.000)
- E01-E04: m = 250.000 / 500.000 / 750.000 / 1.000.000, k = 3 (ảnh hưởng của m).
- E05-E08 cùng E02: k = 1 / 3 / 5 / 7 / 10, m = 500.000 (ảnh hưởng của k). k tối ưu = (m/n) ln 2 = 6,93.

### 3. Kết quả kiểm thử
- 69 test: 69 PASS, 0 FAIL, exit code 0 (Linux, g++ 13.3.0). CTest đạt.
- Sau khi thêm T-NHAN-01: 70/70 PASS trên Windows (Nhân chạy) và trên Linux.
- Hiện tại, sau khi thêm T-LUAN-01: 71/71 PASS trên Windows và trên Linux, 0 warning, sanitizer không báo lỗi.
- Windows (Nhân chạy tools/run_week2_windows.ps1, g++ 16.2.0 MSYS2, Windows 11): 0 warning, 69/69 test PASS, 80/80 dòng thực nghiệm có TP, TN, FP, FN, số bit, FPR giống Linux, digest dữ liệu giống nhau, ALL CHECKS PASSED. Chỉ thời gian chạy và số byte làm tròn của vector<bool> khác.
- 0 warning (-Wall -Wextra -Wpedantic -Wshadow). AddressSanitizer và UBSan không báo lỗi.
- Cố ý bỏ Early Exit: 12 test FAIL, exit code 1 (bộ test bắt được lỗi).
- FN = 0 trong cả 80 lần chạy (4 triệu truy vấn phần tử thuộc tập).
- Một chương trình Python viết lại toàn bộ thuật toán cho cùng bộ dữ liệu và cùng số FP với C++ (16/16 lần chạy seed 42).

### 4. FPR thực nghiệm và lý thuyết (gộp 5 seed, 250.000 phần tử ngoài tập mỗi ô)
| Cấu hình | m | k | Lý thuyết | Mixed | Standard |
|---|---:|---:|---:|---:|---:|
| E01 | 250.000 | 3 | 9,185% | 9,208% | 11,296% |
| E02 | 500.000 | 3 | 1,741% | 1,759% | 2,306% |
| E03 | 750.000 | 3 | 0,596% | 0,624% | 0,863% |
| E04 | 1.000.000 | 3 | 0,270% | 0,278% | 0,385% |
| E05 | 500.000 | 1 | 9,516% | 9,468% | 9,550% |
| E06 | 500.000 | 5 | 0,943% | 0,947% | 1,840% |
| E07 | 500.000 | 7 | 0,819% | 0,840% | 2,132% |
| E08 | 500.000 | 10 | 1,019% | 1,046% | 4,152% |

### 5. Phân tích chênh lệch
- Hash Mixed khớp lý thuyết ở cả 8 cấu hình (lệch tối đa 0,048 điểm phần trăm; lý thuyết nằm trong khoảng tin cậy 95%). FPR thấp nhất tại k = 7, gần k tối ưu 6,93.
- Hash Standard (mặc định tuần 1) với m chẵn cao hơn lý thuyết 1,2 đến 4,1 lần khi k > 1. Nguyên nhân là bit thấp nhất của FNV-1a và DJB2 luôn bằng nhau; với m chẵn, Start và Step luôn cùng chẵn lẻ, nên 71,5% vị trí rơi vào bit chẵn.
- Mô hình parity (đã ghi từ tuần 1) dự đoán FPR của Standard sai lệch không quá 0,05 điểm phần trăm. Với m nguyên tố 500.009, Standard về 0,812% (lý thuyết 0,819%). Với k = 1 không có lệch.
- Early Exit: một truy vấn phần tử ngoài tập chỉ đọc trung bình 1 đến 3 bit, khớp công thức (1 - f^k)/(1 - f).
- Bộ nhớ: 500.000 bit = 62.500 byte (thực tế cấp 62.504 byte).

### 6. Tài liệu
- Báo cáo tuần 2: docs/Week2_Report.md (.docx, .pdf), 30 mục, 8 biểu đồ.
- Thiết kế và phân tích thực nghiệm: docs/week2/Experiment_Design.md, docs/week2/Experiment_Analysis.md.
- Đề Hand-Trace tuần 2 (không kèm đáp án): Part D cho Nhân (m = 13, k = 4, Early Exit), Part E cho Luân (m = 17, k = 3, TP/TN/FP/FN và lý thuyết).
- Tài liệu ôn 69 câu Self-Explanation và tài liệu vấn đáp (do AI soạn, tách riêng khỏi bài làm của sinh viên).

### 7. Phần việc của sinh viên theo yêu cầu của thầy
- Tự giải thích từng hàm băm và Early Exit không nhìn code: đang chuẩn bị.
- Mỗi bạn tự đặt và viết ít nhất 1 test:
  - Nguyễn Trọng Nhân: đã thêm T-NHAN-01 "Query before and after insertion" (có sự hỗ trợ của ChatGPT), 70/70 PASS.
  - Phan Văn Hải Luân: đã thêm T-LUAN-01 "FPR after additional true negatives" (có sự hỗ trợ của ChatGPT GPT-6.2), 71/71 PASS. FPR từ 75% (3 FP, 1 TN) giảm còn 25% sau khi ghi thêm TN (3 FP, 9 TN, 12 truy vấn).
- Hoàn thành docs/Self_Explanation: đã hoàn thành ngày 15/12/2026. Nhân trả lời đủ 37/37 câu, Luân 32/32 câu. Có sử dụng AI để soạn và sắp xếp lời giải thích (đã khai báo ở cuối mỗi file); hai bạn chịu trách nhiệm hiểu và trình bày lại khi vấn đáp.
- Giải thích hàm băm và Early Exit không nhìn tài liệu (vấn đáp): chưa thực hiện.
- Yêu cầu làm test và bài viết tay độc lập: cả 4 phần (2 test, 2 bài viết tay) đều có hỗ trợ của AI, nên không ghi là đã đáp ứng hoàn toàn yêu cầu độc lập.
- Bài viết tay tuần 2, có tên, MSSV, ngày:
  - Nguyễn Trọng Nhân: đã làm Hand-Trace Part D (5 trang, ngày 15/12/2026). Có tham khảo tài liệu AI; trong bài có tự sửa lỗi (giá trị Start của "hat", bit 5, kết quả của "pen"). Mọi giá trị khớp với chương trình. Ảnh: docs/week2/evidence/.
  - Phan Văn Hải Luân: đã làm Hand-Trace Part E (4 trang, ngày 15/12/2026, có chữ ký) và chạy bloom_demo option 6 để đối chiếu. Có sử dụng tài liệu tham khảo và lời giải do ChatGPT GPT-6.2 hỗ trợ, không phải tự tính hoàn toàn độc lập. Mọi giá trị khớp với chương trình: mảng bit 00100110111010011, TP 4, TN 3, FP 1, FN 0, FPR 25%, FNR 0%, fill 52,94%, lý thuyết 12,98%, Early Exit tiết kiệm 5/12 lần dò. Ảnh: docs/week2/evidence/.
- Chạy script Windows (tools/run_week2_windows.ps1): Nguyễn Trọng Nhân đã chạy ngày 15/12/2026, tất cả kiểm tra đạt (results/week2/windows/).

### 8. Hạn chế
- Dữ liệu là từ ngẫu nhiên, chưa dùng danh sách từ thật.
- Thời gian đo trên một máy Linux dùng chung, chỉ để so sánh trong cùng lần chạy.
- Hash mặc định vẫn là Standard (có vấn đề parity với m chẵn). Việc đổi mặc định để nhóm quyết định ở tuần 3.

### 9. Kế hoạch tuần 3
- Chọn cấu hình hash mặc định (m nguyên tố hoặc Mixed) dựa trên số liệu tuần 2.
- Ứng dụng thực tế với danh sách từ thật, ghi rõ nguồn dữ liệu.

### 10. Repository
- GitHub: https://github.com/nguyennhan9854-png/Bloom-Filter (tag week1 = bản tuần 1 đã duyệt).
- Code, test, kết quả và tài liệu do AI (Claude) tạo theo yêu cầu của nhóm; chi tiết trong docs/AI_Usage_Log.md (mục 18) và AI_DECLARATION_WEEK2.md.

---
