# Chuẩn bị vấn đáp tuần 2 - Phan Văn Hải Luân (25110040)

Do Claude (AI) soạn ngày 2026-12-15. Phạm vi: DataGenerator, ExperimentStats, thực nghiệm 50.000 + 50.000, FPR, phân tích.

Cách luyện: che phần trả lời, tự nói thành tiếng, rồi mới so. Thầy hỏi để kiểm tra em hiểu, không phải để nghe đọc thuộc.

## A. Câu hỏi cơ bản

1. **Bloom filter có thể sai kiểu nào?** Chỉ false positive (nói "có thể có" cho phần tử chưa thêm). Không bao giờ false negative nếu dùng đúng.
2. **TP, TN, FP, FN là gì?** TP: thuộc tập, filter nói có. FN: thuộc tập, filter nói không (không được xảy ra). FP: ngoài tập, filter nói có. TN: ngoài tập, filter nói không.
3. **"Sự thật" lấy từ đâu?** Từ hai danh sách của bộ dữ liệu (Members, Nonmembers), không bao giờ từ filter.

## B. Dữ liệu

4. **Tạo dữ liệu thế nào?** DataGenerator(seed): từ chữ thường dài 5 đến 10, mt19937_64, dùng phép %. Một tập Used chung giữ mọi từ khác nhau.
5. **Làm sao biết có đúng 50.000 + 50.000, không trùng, không giao?** `Isvaliddataset()` và T61 (std::set đếm được 100.000 từ khác nhau). File `week2_dataset_validation.txt` ghi kết quả cho cả 5 seed.
6. **Tái tạo được không?** Có. Cùng seed cho cùng digest. Seed 42 cho digest 0x51cca0553ff3b55e. Python viết lại bộ sinh và cho đúng digest này.
7. **Vì sao cùng một bộ dữ liệu cho mọi cấu hình?** Để so sánh công bằng: chỉ m, k và hash thay đổi.

## C. Công thức

8. **FPR đo được?** FP / (FP + TN), mẫu số là số phần tử ngoài tập.
9. **FNR?** FN / (FN + TP). Tuần 2 luôn bằng 0.
10. **Accuracy?** (TP + TN) / tổng truy vấn. E07 Mixed seed 42: 99,601%.
11. **FPR lý thuyết?** (1 - e^(-kn/m))^k. Là xấp xỉ: giả định vị trí độc lập, phân bố đều, và thay (1 - 1/m)^m bằng e^(-1).
12. **k tối ưu?** (m/n) ln 2. m/n = 10 cho 6,93.
13. **Fill ratio?** Số bit 1 / m. Kỳ vọng 1 - e^(-kn/m). Ở k tối ưu khoảng 50%.
14. **Điểm phần trăm khác phần trăm?** 2,132% so với 0,819%: lệch 1,313 **điểm phần trăm**, và gấp 2,6 lần (cao hơn 160%).
15. **Khoảng tin cậy Wilson để làm gì?** Cho biết sai số do mẫu. Gộp 5 seed (250.000 phần tử ngoài tập), E07 Mixed: 0,840% (0,805% đến 0,876%), chứa lý thuyết 0,819%.

## D. Kết quả thực nghiệm

16. **Các cấu hình?** E01-E04: m = 250k, 500k, 750k, 1000k với k = 3 (ảnh hưởng của m). E05-E08 cùng E02: k = 1, 3, 5, 7, 10 với m = 500k (ảnh hưởng của k).
17. **Ảnh hưởng của m?** m tăng thì FPR giảm mạnh: 9,21%, 1,76%, 0,62%, 0,28% (Mixed).
18. **Ảnh hưởng của k?** FPR thấp nhất ở k = 7 (0,84%), gần k_opt = 6,93. k = 1 cho 9,47%; k = 10 cho 1,05% (mảng đầy 63%).
19. **Mixed so với lý thuyết?** Khớp ở 8/8 cấu hình, lệch tối đa 0,048 điểm phần trăm.
20. **Standard so với lý thuyết?** Cao hơn 1,2 đến 4,1 lần khi k > 1 (m chẵn). E08: 4,152% so với 1,019%.
21. **Vì sao Standard lệch?** Bit thấp của FNV-1a và DJB2 luôn bằng nhau; m chẵn giữ parity, nên Start và Step cùng chẵn hoặc cùng lẻ, và bit chẵn bị dồn tải. Mô hình parity dự đoán 2,166% cho E07; đo được 2,132%.
22. **Bằng chứng nào cho thấy đúng là parity?** (a) 71,5% vị trí rơi vào bit chẵn (mô hình 71,43%); (b) m nguyên tố 500.009 làm Standard về 0,812%; (c) k = 1 không bị ảnh hưởng (chỉ có 1 vị trí, không có Step); (d) mô hình khớp trong 0,05 điểm phần trăm.
23. **Mixed có tốt hơn m nguyên tố không?** Không kết luận được: 0,840% so với 0,812%, hai khoảng tin cậy chồng nhau. Mixed cũng không làm các vị trí độc lập thật.
24. **Vì sao Mixed vẫn lệch một chút?** Chủ yếu là sai số mẫu: lý thuyết nằm trong khoảng tin cậy 95% ở cả 8 cấu hình. Jensen thêm một sai lệch dương rất nhỏ.
25. **Vì sao Hand-Trace E cho 25% còn lý thuyết 12,98%?** Chỉ có 4 phần tử ngoài tập; thêm hay bớt 1 FP làm FPR đổi 25 điểm phần trăm. Mẫu quá nhỏ, và toy hash kém.

## E. Thời gian, bộ nhớ, Early Exit

26. **Đo thời gian thế nào?** `std::chrono::steady_clock`; không tính thời gian tạo dữ liệu và ghi file; lấy trung vị của 9 lần đo (file benchmark). Máy Linux dùng chung nên số đo có nhiễu; chỉ so trong cùng một lần chạy.
27. **Thời gian tăng theo k?** Thêm: khoảng 25 ns (k = 1) lên khoảng 128 ns (k = 10) mỗi phần tử. Truy vấn tăng chậm hơn nhờ Early Exit.
28. **Bộ nhớ?** m/8 byte theo lý thuyết, thực tế cấp theo word 64 bit: 500.000 bit tốn 62.504 byte.
29. **Early Exit theo loại truy vấn?** TP và FP luôn đủ k lần; TN dừng ở bit 0 đầu tiên. Fill càng cao thì càng phải đọc nhiều bit mới gặp 0.

## F. Test (do AI viết) và độ phức tạp

30. **T61-T69 kiểm tra gì?** Dữ liệu (T61), Hand-Trace E (T62), quan hệ giữa các bộ đếm (T63), Wilson (T64), lý thuyết và k_opt (T65), số nguyên tố (T66), CSV (T67), đầu vào sai (T68), Mixed khớp và Standard lệch lý thuyết (T69).
31. **Test của chính em?** Em phải tự viết ít nhất 1 test (yêu cầu của thầy). Chưa có trong code.
32. **Độ phức tạp một lần thực nghiệm?** O(m + n(L + k) + q(L + k)) thời gian; bộ nhớ O(m/8) cho filter cộng bộ dữ liệu. Tạo dữ liệu khoảng O(N x L) nhờ unordered_set.

## G. Hạn chế

33. **Hạn chế của thực nghiệm?** Chỉ một kiểu dữ liệu (từ ngẫu nhiên); 5 seed; thời gian đo trên một máy dùng chung; chưa chạy lại trên Windows (script đã có).
