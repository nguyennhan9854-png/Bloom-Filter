# Mô phỏng vấn đáp chung (3 vòng)

Do Claude (AI) soạn ngày 26/12/2026. Một bạn hỏi, một bạn trả lời, rồi đổi vai. Câu trả lời không nhìn tài liệu; người hỏi đối chiếu với file đáp án tham khảo (Oral_Defense_Nhan_Final_Answers.md, Oral_Defense_Luan_Final_Answers.md).
Claude không chấm điểm. Trạng thái: ĐÃ LUYỆN theo xác nhận của nhóm (xem đoạn dưới).

Xác nhận của nhóm ngày 26/12/2026: Nhân và Luân đã luyện vấn đáp cùng nhau, trao đổi và phản biện về thuật toán, nghiên cứu cách giải thích mã nguồn, phân tích và thống nhất cách giải thích kết quả thực nghiệm, chuẩn bị cho buổi vấn đáp chính thức. Xác nhận bổ sung ngày 27/12/2026: hai bạn đã cùng nghiên cứu chuyên sâu, trao đổi câu hỏi, phản biện và thống nhất cách giải thích các kết quả kỹ thuật. Nhóm không lưu ngày giờ, số buổi, số vòng hay điểm, nên bảng nhật ký bên dưới không có dòng nào; Claude không tự điền. Đây là giới hạn minh chứng, không có nghĩa là chưa luyện. Chưa có kết quả vấn đáp chính thức.

## Vòng 1: Kiến thức cơ bản (10 phút)

| # | Câu hỏi | Người trả lời |
|---|---|---|
| 1 | Bloom filter là gì, vì sao có false positive mà không có false negative? | Nhân |
| 2 | m, n, k ảnh hưởng đến FPR thế nào? Công thức lý thuyết? | Luân |
| 3 | Double hashing: công thức Start, Step, vị trí thứ i; Step = 0 thì sao? | Nhân |
| 4 | TP, TN, FP, FN, FPR, FNR; mẫu số bằng 0 thì ghi gì? | Luân |
| 5 | Early exit là gì, ai được lợi (member hay non-member)? | Cả hai |
| 6 | FNV-1a và DJB2 tính thế nào? | Luân (hỏi chéo) |
| 7 | Seed và tính tái lập; vì sao member và non-member không giao nhau? | Nhân (hỏi chéo) |

## Vòng 2: Giải thích code và kết quả (15 phút)

| # | Câu hỏi | Người trả lời |
|---|---|---|
| 1 | Mở src/BloomFilter.cpp, giải thích Add và Inspectquery từng dòng | Nhân |
| 2 | Mở src/RealDataset.cpp, giải thích Loadwordlist và Splitwords | Nhân |
| 3 | Mở results/week3/week3_experiment_results.csv, đọc dòng E07 seed 42 Mixed, tự tính FPR | Luân |
| 4 | Giải thích biểu đồ 03_week3_hash_comparison.png | Luân |
| 5 | Giải thích T72 và T78: kết quả mong đợi lấy từ đâu | Luân |
| 6 | Vì sao chọn Mixed làm mặc định; số liệu E07 tuần 3 | Nhân |
| 7 | Đọc log results/week4/sanitizer/week3_baseline_sanitizer_build.txt: chỗ nào chứng minh có sanitizer? | Nhân |
| 8 | Log Windows gửi về được kiểm tra thế nào? | Luân (hỏi chéo) |

## Vòng 3: Phản biện và phát hiện sai sót (10 phút)

| # | Câu hỏi | Người trả lời |
|---|---|---|
| 1 | "E07 có FPR thấp nhất cả dự án" - đúng không? | Luân |
| 2 | "Early exit tiết kiệm 35,77% số probe của non-member" - đúng không? | Nhân |
| 3 | "Mixed luôn tốt hơn Standard" - đúng không? | Cả hai |
| 4 | Vì sao log sanitizer tuần 3 trùng SHA với log thường? | Nhân |
| 5 | Khoảng tin cậy gộp 5 seed có giới hạn gì? | Luân |
| 6 | Đổi hàm băm mà không xây lại filter thì sao? | Luân (hỏi chéo) |
| 7 | Code nào do AI viết, phần nào hai em tự làm? Trả lời trung thực | Cả hai |

## Rubric tự đánh giá (chỉ ghi nhận xét, không tự cho điểm)

| Tiêu chí | Đạt khi |
|---|---|
| Hiểu bản chất | Giải thích được "vì sao", không chỉ "cái gì" |
| Không nhìn tài liệu | Trả lời trọn câu mà không mở file hay ghi chú |
| Giải thích đúng code | Chỉ đúng dòng code và nói đúng nó làm gì |
| Tính toán chính xác | Tính tay đúng FPR, theory, tỉ lệ tiết kiệm |
| Đọc kết quả thực nghiệm | Đọc đúng CSV và biểu đồ, nêu đúng đơn vị |
| Nhận diện hạn chế | Tự nêu giới hạn (độc lập hàm băm, 2 bộ dữ liệu, khoảng tin cậy) |
| Trả lời phản biện | Không khẳng định tuyệt đối; trả lời có điều kiện |
| Trung thực về AI | Nói rõ AI viết code và tài liệu; phần mình làm là đọc hiểu, chạy, kiểm tra, luyện |

## Nhật ký buổi luyện (hai bạn tự điền)

Mỗi buổi một dòng. Giờ theo UTC+7. Ghi cùng buổi đó vào docs/week4/Hours_Log.csv với evidence là "Mock_Oral_Defense.md, buổi số ...".

| Buổi | Ngày | Bắt đầu | Kết thúc | Người tham gia | Vòng đã luyện | Không nhìn tài liệu (có/không/một phần) | Câu còn yếu | Xác nhận (tên) |
|---|---|---|---|---|---|---|---|---|
| 1 | | | | | | | | |
| 2 | | | | | | | | |
| 3 | | | | | | | | |
