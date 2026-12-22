# Nội dung điền biểu mẫu báo cáo tuần 3

Do Claude (AI) soạn ngày 2026-12-22. Copy phần giữa hai đường kẻ vào ô "Nội dung (hỗ trợ Markdown)". Các ô khai báo AI lấy từ AI_DECLARATION_WEEK3.md.

**Trước khi nộp:** đọc lại phần 2 (giờ) và phần 9 (việc của sinh viên). Các nội dung này lấy từ xác nhận của nhóm ngày 22/12/2026. Nếu có điểm chưa đúng thì sửa trước khi nộp.

- Tuần: Tuần 3
- Tệp đính kèm: tên gói ZIP cuối cùng (xem báo cáo của Claude); nếu form giới hạn dung lượng thì đính kèm docs/Week3_Report.pdf hoặc nộp link GitHub sau khi đã push
- Có dùng AI: Có

---

## TUẦN 3 - BLOOM FILTER FOR APPROXIMATE MEMBERSHIP

Môn: Data Structures and Algorithms (DASA240179E_01FIE). GVHD: Huỳnh Xuân Phụng.
Thành viên:
- Nguyễn Trọng Nhân - 25110047 (Core Algorithm)
- Phan Văn Hải Luân - 25110040 (Testing and Analysis)

### 1. Thực hiện nhận xét của thầy ở tuần 2
- Ghi giờ chi tiết từng thành viên: đã có bảng giờ theo từng người và từng việc (phần 2), nhóm đã xác nhận.
- Chọn chiến lược băm mặc định dựa trên kết quả: đã chọn Mixed (phần 3).
- Chạy dữ liệu thực tế có nguồn rõ thay vì chuỗi ngẫu nhiên: đã dùng danh sách từ tiếng Anh words_alpha.txt (phần 4).
- Luyện giải thích thuật toán, mã nguồn, kết quả không nhìn tài liệu: Nhân và Luân đã cùng luyện, không nhìn tài liệu (theo xác nhận của nhóm). Chưa có kết quả vấn đáp chính thức.

### 2. Bảng giờ làm việc (giờ thực tế ước tính, nhóm đã xác nhận)
Tổng: Nhân khoảng 15 giờ, Luân khoảng 16 giờ, nhóm khoảng 31 giờ công. Cách chia theo từng việc gần đúng với thực tế. Nhóm không ghi ngày giờ cụ thể của từng việc. Thời gian AI viết code và tài liệu không tính vào bảng này.

| Thành viên | Mã | Công việc của sinh viên | Giờ (ước tính) | Kết quả |
|---|---|---|---:|---|
| Nhân | N1 | Xem lại mã nguồn và kết quả tuần 2 | 2 | Đã đọc lại module Experiment và kết quả tuần 2 |
| Nhân | N2 | Cùng Luân phân tích chiến lược băm mặc định | 2 | Đã nghiên cứu căn cứ chọn Mixed |
| Nhân | N3 | Nghiên cứu cơ chế đọc và tích hợp dữ liệu thực tế | 4 | Đã đọc và kiểm tra Loadwordlist, Splitwords |
| Nhân | N4 | Nghiên cứu luồng chạy bloom_week3 | 3 | Đã đối chiếu kết quả chương trình với số liệu tuần 3 |
| Nhân | N5 | Kiểm tra các chức năng, chạy bộ kiểm thử | 2 | Kết quả phù hợp |
| Nhân | N6 | Luyện giải thích cùng Luân | 2 | Đã luyện, không nhìn tài liệu |
| Luân | L1 | Nghiên cứu nguồn gốc bộ dữ liệu | 3 | Đã nghiên cứu nguồn, phiên bản, giấy phép, SHA-256 |
| Luân | L2 | Nghiên cứu tiền xử lý và cách chia Members/Non-members | 3 | Đã nghiên cứu tính duy nhất, không giao nhau |
| Luân | L3 | Rà soát test case | 2 | Đã đọc và kiểm tra T70-T79 |
| Luân | L4 | Cùng Nhân chạy test, kiểm chứng kết quả | 3 | Kết quả phù hợp với thực nghiệm |
| Luân | L5 | Phân tích FPR, FNR, TP, TN, FP, FN, biểu đồ, so sánh tuần 2 và 3 | 3 | Đã nghiên cứu kết quả và biểu đồ |
| Luân | L6 | Luyện giải thích cùng Nhân | 2 | Đã luyện, không nhìn tài liệu |

### 3. Chiến lược băm mặc định: Mixed
- Mixed = MurmurHash3 fmix64 áp lên FNV-1a và DJB2. Standard (FNV-1a + DJB2) vẫn giữ làm baseline để so sánh. Toy giữ cho tính tay.
- Lý do: trên cả dữ liệu ngẫu nhiên (tuần 2) và dữ liệu thật (tuần 3), FPR lý thuyết nằm trong khoảng tin cậy 95% của Mixed ở 8/8 cấu hình; của Standard chỉ 1/8 (k = 1).
- E07 (m = 500.000, k = 7, n = 50.000) trên dữ liệu thật: Standard 2,1636%, Mixed 0,7900%, lý thuyết xấp xỉ 0,819%. Mixed giảm FPR khoảng 63,49%.
- Nguyên nhân: bit thấp nhất của FNV-1a và DJB2 luôn bằng nhau; với m chẵn, Standard dồn 71,4% vị trí vào chỉ số chẵn (Mixed 50,0%).
- Thời gian gần như bằng nhau (Mixed/Standard: chèn 0,96, truy vấn 1,03). Bộ nhớ như nhau.
- m nguyên tố cũng sửa được Standard (0,818%) nhưng người dùng phải nhớ chọn số nguyên tố. Mixed phù hợp hơn trong những cấu hình đã khảo sát (cả m chẵn và m nguyên tố đều gần lý thuyết), nên được chọn làm mặc định.
- Chỉ đổi chiến lược băm; m = 10, k = 3 mặc định của console và các cấu hình E01-E08 giữ nguyên.
- Kết quả cho thấy Mixed phù hợp hơn trong các cấu hình đã khảo sát và bỏ được tương quan chẵn lẻ đã phát hiện; không khẳng định Mixed luôn tốt hơn với mọi dữ liệu và mọi m.

### 4. Dữ liệu thực tế
- Tên: words_alpha.txt, repo GitHub dwyl/english-words (https://github.com/dwyl/english-words).
- Phiên bản cố định: commit 20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c, tải ngày 22/12/2026.
- Giấy phép: repo phát hành theo Unlicense. README của repo ghi danh sách từ có nguồn gốc Infochimps và quyền tác giả vẫn thuộc Infochimps, nên quyền phân phối lại bản thân danh sách từ chưa được xác minh đầy đủ. Vì vậy nhóm không phân phối lại file trong repository và ZIP; script tools/get_real_dataset.py tải đúng phiên bản vào data/real/ và kiểm tra SHA-256 (script Windows tự tải nếu thiếu).
- 370.105 dòng, 4.234.910 byte, SHA-256 3ed0c946...e572da48. Không có dữ liệu cá nhân.
- Làm sạch trong chương trình: bỏ CR, cắt khoảng trắng, đổi chữ thường, bỏ dòng trống, chỉ giữ 1-64 chữ a-z, bỏ trùng. Kết quả: 0 dòng trống, 0 sai, 0 trùng, giữ 370.105 từ.
- Chia tập: trộn bằng mt19937_64 theo seed, 50.000 từ đầu làm member, 50.000 từ tiếp làm non-member, không giao nhau. 5 seed: 42, 1001, 2026, 31337, 777777.
- Chương trình Python độc lập tính lại SHA-256, cách làm sạch, 5 cách chia và số FP: khớp hoàn toàn.

### 5. Kết quả trên dữ liệu thật (gộp 5 seed, 250.000 non-member mỗi ô)
| Cấu hình | m | k | Lý thuyết | Mixed | Standard |
|---|---:|---:|---:|---:|---:|
| E01 | 250.000 | 3 | 9,185% | 9,250% | 11,396% |
| E02 | 500.000 | 3 | 1,741% | 1,725% | 2,363% |
| E03 | 750.000 | 3 | 0,596% | 0,599% | 0,841% |
| E04 | 1.000.000 | 3 | 0,270% | 0,273% | 0,386% |
| E05 | 500.000 | 1 | 9,516% | 9,511% | 9,541% |
| E06 | 500.000 | 5 | 0,943% | 0,953% | 1,854% |
| E07 | 500.000 | 7 | 0,819% | 0,790% | 2,164% |
| E08 | 500.000 | 10 | 1,019% | 1,034% | 4,076% |

- FN = 0 trong cả 80 lần chạy.
- Mixed: đo/lý thuyết 0,964 đến 1,016. Standard: 1,003 đến 4,001.
- Early Exit (Mixed): với k > 1, một truy vấn non-member chỉ dò trung bình 1,2 đến 2,7 bit, tiết kiệm 44,82% đến 73,13% số lần dò của non-member (E07: 71,54%); tính trên toàn bộ truy vấn (gồm member luôn dò đủ k bit) thì tiết kiệm 22,41% đến 36,57%. Ngoại lệ: E05 có k = 1 nên mỗi truy vấn chỉ dò 1 bit, tiết kiệm 0%.
- Công thức lý thuyết dựa trên giả định băm đều và độc lập; khoảng tin cậy Wilson gộp 5 seed là ước lượng tham khảo.

### 6. So sánh với tuần 2
- Dữ liệu ngẫu nhiên và dữ liệu thật cho cùng một kết quả: Mixed 8/8, Standard 1/8. E07 Standard 2,132% (tuần 2) và 2,164% (tuần 3); Mixed 0,840% và 0,790%.
- Kết luận: vấn đề của Standard nằm ở hàm băm, không phải ở dữ liệu.
- Thời gian mỗi phần tử trên từ thật cao hơn một chút (từ dài hơn, trung bình 9,44 ký tự).

### 7. Kiểm thử
- 71 test cũ: 71/71 PASS trước khi sửa (giống log tuần 2).
- 10 test mới T70-T79 (làm sạch, quy tắc từ hợp lệ, đọc file, lỗi file, file CRLF, chia tập, mặc định Mixed, file thật, chia 50.000 + 50.000, so sánh Standard/Mixed).
- Tổng 81/81 PASS, exit code 0, CTest đạt, 0 warning, AddressSanitizer và UBSan không báo lỗi (Linux, g++ 13.3.0).
- T17, T25, T45, T60 kiểm tra hàm Standard nên được ghi rõ HashStrategy::STANDARD; giá trị mong đợi không đổi.
- Cố ý làm hỏng code: các test mới đều bắt được lỗi.
- ChatGPT GPT-6.2 kiểm tra độc lập gói tuần 3 (g++ 14.2.0): 0 warning, 81/81 PASS, bloom_week3 và bloom_week2 chạy thành công, dữ liệu và nguồn khớp. Các lỗi ChatGPT phát hiện đã được sửa: diễn giải tỉ lệ Early Exit, script Windows có thể báo đạt sai, bloom_week3 bị dừng bất thường khi file quá ít từ (nay báo lỗi rõ ràng, exit code 2). Sau khi sửa đã kiểm tra lại trên Linux: 81/81 PASS, kết quả thực nghiệm không đổi.
- Windows: chưa có log tuần 3 được Claude kiểm tra, nên không ghi kết quả Windows.

### 8. Tài liệu
- Báo cáo tuần 3: docs/Week3_Report.md (.docx, .pdf), 4 biểu đồ.
- docs/week3/: Hash_Strategy_Decision.md, Real_Dataset.md, Hours_Log.md, Week3_Tests_Guide.md, Oral_Defense_Nhan_Week3.md, Oral_Defense_Luan_Week3.md, Evidence_Index.md.

### 9. Phần việc của sinh viên (theo xác nhận của nhóm)
- Nhân: cùng Luân nghiên cứu thuật toán Bloom Filter; đọc, kiểm tra mã nguồn; kiểm tra các chức năng và chạy bộ kiểm thử; đối chiếu kết quả chương trình với số liệu thực nghiệm tuần 3 (phù hợp); luyện giải thích. Khoảng 15 giờ.
- Luân: cùng Nhân nghiên cứu thuật toán; đọc và rà soát mã nguồn; cùng chạy test; kiểm chứng kết quả với thực nghiệm; nghiên cứu dữ liệu thực tế, cách xử lý dữ liệu và kết quả phân tích; luyện giải thích. Khoảng 16 giờ.
- Mã nguồn, test và tài liệu tuần 3 do AI (Claude) viết; hai bạn không ghi là tự lập trình độc lập.
- Luyện vấn đáp không nhìn tài liệu: đã thực hiện. Kết quả vấn đáp chính thức do thầy đánh giá.

### 10. Hạn chế
- Mới dùng một bộ dữ liệu thật (từ tiếng Anh).
- Thời gian đo trên một máy Linux, chỉ so sánh trong cùng lần chạy.
- Mixed bỏ được liên kết chẵn lẻ nhưng không làm các vị trí độc lập hoàn toàn.
- Chưa có log Windows tuần 3 được kiểm tra.

### 11. Repository
- GitHub: https://github.com/nguyennhan9854-png/Bloom-Filter (tag week1, tag week2 là các bản đã duyệt).
- Phần tuần 3: nhánh week3 trên GitHub: https://github.com/nguyennhan9854-png/Bloom-Filter/tree/week3
- Code, test, kết quả và tài liệu tuần 3 do AI (Claude) tạo theo yêu cầu của nhóm; ChatGPT GPT-6.2 hỗ trợ phân tích yêu cầu, viết prompt và kiểm tra độc lập; chi tiết trong docs/AI_Usage_Log.md (mục 25 đến 28) và AI_DECLARATION_WEEK3.md.

---
