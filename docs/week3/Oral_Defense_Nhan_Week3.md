# Luyện vấn đáp tuần 3 – Nguyễn Trọng Nhân (Core Algorithm)

Do Claude (AI) soạn ngày 22/12/2026 để hai bạn ôn. Đây là tài liệu ôn tập, không phải câu trả lời của sinh viên. Thầy yêu cầu luyện giải thích thuật toán, mã nguồn và kết quả mà không nhìn tài liệu, nên hãy đọc, gấp tài liệu lại, rồi tự nói thành tiếng.

Trạng thái luyện tập: **đã luyện** (nhóm xác nhận ngày 22/12/2026). Nhân và Luân đã cùng nhau luyện giải thích thuật toán, mã nguồn và kết quả, không nhìn tài liệu. Tài liệu này do AI chuẩn bị; việc luyện tập là của hai bạn. Chưa có kết quả vấn đáp chính thức do thầy đánh giá.

## 1. Bloom filter và mảng bit

Ý chính cần nói được:
- Mảng m bit, ban đầu toàn 0. Mỗi phần tử bật k bit.
- Truy vấn: nếu gặp một bit 0 thì chắc chắn không có. Nếu cả k bit đều là 1 thì "có thể có".
- Không có false negative, vì bit đã bật thì không bao giờ tắt (trừ khi Clear).
- Có false positive, vì các bit của một từ chưa chèn có thể đã bị các từ khác bật.

Câu hỏi luyện:
1. Vì sao Bloom filter không lưu chính các từ?
2. Giải thích bằng ví dụ vì sao một từ chưa chèn vẫn có thể trả lời "có thể có".
3. Vì sao không xóa được một phần tử khỏi Bloom filter thường?

## 2. Bốn hàm băm và double hashing

- Standard: h1 = FNV-1a 64, h2 = DJB2 64.
- Mixed: áp fmix64 (bước cuối của MurmurHash3) lên cả hai, trộn đều các bit.
- Toy: h1 = tổng mã ASCII, h2 = 1 + (mã ký tự đầu mod 7). Chỉ dùng cho tính tay.
- Vị trí: Start = h1 mod m, Step = h2 mod m (nếu 0 thì đổi thành 1), vị trí thứ i = (Start + i × Step) mod m, tính dần bằng Index = (Index + Step) mod m.

Câu hỏi luyện:
4. Vì sao chỉ cần 2 hàm băm mà vẫn có k vị trí?
5. Vì sao Step bằng 0 phải đổi thành 1?
6. Vì sao code cộng dồn `(Index + Step) % m` mà không tính `i * h2`?
7. Chứng minh ngắn: bit thấp nhất của FNV-1a và DJB2 luôn bằng nhau.
8. Khi m chẵn, vì sao chuyện đó làm Standard có FPR cao hơn lý thuyết?

## 3. Early exit và độ phức tạp

- Add: O(L + k). Truy vấn: tốt nhất O(L + 1), xấu nhất O(L + k). L là độ dài chuỗi.
- Early exit dừng ở bit 0 đầu tiên, nhưng không bỏ được chi phí O(L) để băm chuỗi.
- Số liệu tuần 3 (E07, Mixed, dữ liệu thật): mỗi truy vấn non-member đọc trung bình 1,992 bit thay vì 7, tức tiết kiệm 71,54% số lần dò của non-member.
- Cột saved_ratio trong CSV (35,77% ở E07) tính trên toàn bộ truy vấn, gồm cả member. Member luôn dò đủ k bit, nên với 50.000 member và 50.000 non-member, tỉ lệ trên toàn bộ chỉ bằng khoảng một nửa tỉ lệ của riêng non-member.

Câu hỏi luyện:
9. Vì sao member luôn phải đọc đủ k bit? Vì sao saved_ratio 35,77% và 71,54% đều đúng nhưng đo hai thứ khác nhau?
10. Vì sao từ thật dài hơn (trung bình 9,44 ký tự) làm thời gian mỗi phần tử tăng?

## 4. Lý do chọn Mixed làm mặc định (trọng tâm tuần 3)

Nói được 4 ý, mỗi ý có số liệu:
- Trên cả dữ liệu ngẫu nhiên (tuần 2) và dữ liệu thật (tuần 3), Mixed có FPR lý thuyết nằm trong khoảng tin cậy 95% ở 8/8 cấu hình. Standard chỉ 1/8 (cấu hình k = 1).
- E07 dữ liệu thật: Standard 2,164%, Mixed 0,790%, lý thuyết 0,819%.
- Nguyên nhân: Standard với m chẵn dồn 71,4% vị trí vào chỉ số chẵn; Mixed 50,0%.
- Thời gian gần như bằng nhau (Mixed/Standard 0,96 khi chèn, 1,03 khi truy vấn, một lần đo trên một máy; chênh lệch nhỏ này không đủ để kết luận nguyên nhân).
- E07: Mixed giảm FPR khoảng 63,49% so với Standard (2,1636% xuống 0,7900%). Đây là kết quả của các cấu hình đã khảo sát, không phải bằng chứng Mixed luôn tốt hơn với mọi dữ liệu và mọi m.
- m nguyên tố (500.009) cũng sửa được (Standard 0,818%) nhưng người dùng phải nhớ chọn số nguyên tố. Mixed phù hợp hơn trong những cấu hình đã khảo sát (cả m chẵn và m nguyên tố), nên an toàn hơn làm mặc định.
- Chỉ đổi chiến lược băm; m và k mặc định giữ nguyên.

Câu hỏi luyện:
11. Chọn chiến lược băm mặc định khác gì với chọn m và k mặc định?
12. Vì sao không chọn "Standard với m nguyên tố"?
13. Mixed có làm các vị trí độc lập hoàn toàn không? (Không. Hãy giải thích.)

## 5. Chương trình đọc dữ liệu thật (code tuần 3)

Luồng chạy cần kể được:
1. `Loadwordlist(Path, Stats)`: mở file ở chế độ nhị phân, đọc từng dòng, gọi `Normalizeword` (bỏ CR, cắt khoảng trắng, đổi chữ hoa), bỏ dòng trống, bỏ dòng không phải 1 đến 64 chữ a-z, bỏ từ trùng (dùng `unordered_set`), giữ thứ tự xuất hiện. Không mở được file thì ném `runtime_error`; không có từ hợp lệ thì ném `invalid_argument`.
2. `Splitwords(Words, 50000, 50000, Seed)`: trộn bản sao bằng Fisher-Yates với `mt19937_64` và phép `%`, lấy 50.000 từ đầu làm member, 50.000 từ tiếp làm non-member.
3. Kết quả là `Dataset` bình thường, nên `Runexperiment` của tuần 2 dùng lại được nguyên vẹn.
4. `bloom_week3` chạy E01-E08 × 2 chiến lược × 5 seed trên cùng các bộ dữ liệu, ghi CSV, tự kiểm tra (FN = 0, các tổng, CSV đọc lại khớp), lỗi thì trả exit code khác 0.
5. Menu 9 của console: chọn nguồn dữ liệu `[2] real word list file`.

Câu hỏi luyện:
14. Vì sao mở file ở chế độ nhị phân?
15. Vì sao không dùng `std::uniform_int_distribution` để trộn?
16. Mặc định mới nằm ở những chỗ nào trong code? (HashFunctions.h, BloomFilter.h, Experiment.h, main.cpp.)
17. Vì sao Hand-Trace Part B phải ghi rõ STANDARD?

## 6. Đọc kết quả

Câu hỏi luyện:
18. Đọc biểu đồ `docs/week3/charts/01_week3_fpr_vs_theory.png`: cột nào cao hơn vạch lý thuyết, vì sao?
19. Vì sao E05 (k = 1) thì Standard lại khớp lý thuyết?
20. Kết quả tuần 3 có giống tuần 2 không? Điều đó nói lên gì về nguyên nhân?

## Thuật ngữ

- False positive (FP): không chèn nhưng trả lời "có thể có".
- False negative (FN): đã chèn nhưng trả lời "không có". Bloom filter chuẩn luôn có FN = 0.
- FPR = FP / (FP + TN). FNR = FN / (FN + TP).
- Fill ratio: tỉ lệ bit bằng 1.
- Wilson 95%: khoảng tin cậy cho một tỉ lệ đo được.
- Parity: tính chẵn lẻ.

## Tự kiểm chứng

- Chạy `build/bloom_tests` và xem 81/81 PASS.
- Chạy `build/bloom_demo`, chọn 9, rồi 1, chọn E07, chọn Mixed, chọn dữ liệu 2, nhấn Enter cho các câu còn lại. FPR phải là 0,720% (360 FP với seed 42). Làm lại với Standard thì ra 2,234%.
- Mở `src/RealDataset.cpp` và tự giải thích từng hàm, không nhìn tài liệu này.
