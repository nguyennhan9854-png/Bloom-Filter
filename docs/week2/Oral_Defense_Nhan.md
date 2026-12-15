# Chuẩn bị vấn đáp tuần 2 - Nguyễn Trọng Nhân (25110047)

Do Claude (AI) soạn ngày 2026-12-15. Phạm vi: lõi Bloom filter, hàm băm, double hashing, Early Exit, Query Trace, console.

Cách luyện: che phần trả lời, tự nói thành tiếng, rồi mới so. Thầy yêu cầu giải thích **không nhìn code**.

## A. Câu hỏi cơ bản

1. **Bloom filter là gì?** Một mảng m bit và k vị trí băm cho mỗi phần tử. Thêm: bật k bit. Hỏi: nếu có bit 0 thì chắc chắn không có; nếu cả k bit là 1 thì có thể có.
2. **Mảng bit là gì, lưu thế nào?** `std::vector<bool>`, mỗi phần tử 1 bit, gói vào word 64 bit. m = 500.000 bit tốn 62.504 byte.
3. **Bloom filter có lưu từ không?** Không. Chỉ lưu bit, nên không lấy lại được từ và không xóa được.

## B. Từng hàm băm (nói không nhìn code)

4. **FNV-1a:** bắt đầu từ offset basis; với mỗi byte thì XOR byte vào rồi nhân với số nguyên tố FNV, tràn số quay vòng mod 2^64.
5. **DJB2:** bắt đầu 5381; với mỗi byte, h = h x 33 + byte.
6. **Standard:** h1 = FNV-1a, h2 = DJB2. Là hash mặc định của tuần 1.
7. **Mixed:** cho cả h1 và h2 qua fmix64 của MurmurHash3 (XOR dịch phải 33 bit, nhân hằng số, lặp lại). Mục đích: phá liên hệ bit thấp giữa h1 và h2.
8. **Toy:** h1 = tổng mã ASCII; h2 = 1 + (chữ đầu mod 7). Chỉ để tính tay, phân bố kém.
9. **Vì sao h2 của Toy cộng 1?** Để h2 không bao giờ bằng 0. Sau mod m vẫn có thể ra 0, nên code còn có quy tắc "Step = 0 thì đổi thành 1".

## C. Double hashing và vị trí

10. **Công thức?** Start = h1 mod m, Step = h2 mod m (0 thành 1), vị trí i = (Start + i x Step) mod m. Code cộng dồn Step để tránh tràn số.
11. **Vì sao không tính k hàm băm?** Băm chuỗi tốn O(L); double hashing chỉ băm 1 lần. Kirsch và Mitzenmacher chứng minh FPR gần như nhau.
12. **Các vị trí có độc lập không?** Không. Tuần 2 chứng minh: hash Standard với m chẵn có 71,5% vị trí rơi vào bit chẵn (lý tưởng 50%).
13. **m nguyên tố giúp gì?** Mọi Step từ 1 đến m-1 cho chu kỳ m, nên k vị trí khác nhau, và parity không còn bị giữ. Tuần 2: m = 500.009 cho 0 vị trí lặp, FPR 0,812% (lý thuyết 0,819%).

## D. Add, Mightcontain, Inspectquery, Early Exit

14. **Add làm gì?** Tính Start, Step một lần, đi k bước, bật bit nào đang 0 và tăng Setbitcount. O(L + k).
15. **Inspectquery làm gì?** Đi k bước; tăng Checkedbits trước khi đọc; gặp bit 0 thì trả về ngay (Early Exit); đủ k bit 1 thì trả "possibly present".
16. **Mightcontain khác Inspectquery?** Mightcontain gọi Inspectquery và chỉ lấy câu trả lời. Một thuật toán duy nhất, T50 kiểm tra.
17. **Vì sao Early Exit đúng?** Phần tử đã thêm có cả k bit là 1, bit không bao giờ về 0. Một bit 0 chứng minh chưa thêm.
18. **Early Exit tiết kiệm bao nhiêu?** Phần tử ngoài tập trung bình (1 - f^k)/(1 - f) lần kiểm tra. E07 Mixed: 2,0 thay vì 7. Tính trên toàn bộ 100.000 truy vấn tiết kiệm 35,7%. Phần tử thuộc tập không bao giờ tiết kiệm được.
19. **Khi nào không có Early Exit?** Phần tử thuộc tập, false positive, và trường hợp bị loại ở lần kiểm tra cuối ("box" trong Part D, "aac" trong T54).
20. **Early Exit có tiết kiệm thời gian băm không?** Không. Phải băm xong cả chuỗi mới biết vị trí đầu tiên.

## E. Test mới (tuần 2, do AI viết)

21. **T56 kiểm tra gì?** Hand-Trace D: các truy vấn dừng ở lần 1, 2, 3, 4, một false positive, tổng 18 lần kiểm tra.
22. **T57?** Với 3 hàm băm và 6 giá trị m: mọi vị trí < m, và khoảng cách giữa các vị trí luôn là cùng một Step khác 0.
23. **T58?** 50.000 phần tử thuộc tập đều được tìm thấy và mỗi phần tử kiểm tra đủ 7 bit: Early Exit không bao giờ cắt nhầm.
24. **T60?** Tỷ lệ bit chẵn: m chẵn khoảng 0,7143 (đúng mô hình), m nguyên tố khoảng 0,5.
25. **Test của chính em là test nào?** Phần này em phải tự viết (yêu cầu của thầy). Chưa có trong code.

## F. Hand-Trace và kết quả

26. **Part D: vì sao "pen" là false positive?** 4 vị trí [11, 12, 0, 1] đều đã được "hat" và "ram" bật.
27. **Tính Start, Step của "hat" (m = 13)?** h1 = 317, 317 = 13 x 24 + 5 nên Start = 5. Chữ h = 104, 104 mod 7 = 6 nên h2 = 7, Step = 7.
28. **Vì sao Standard với m chẵn có FPR cao hơn lý thuyết?** h1, h2 luôn cùng parity; với m chẵn thì Start, Step cùng parity; bit chẵn bị dồn tải. E07: 2,132% so với 0,819%.

## G. Độ phức tạp và hạn chế

29. **Độ phức tạp?** Constructor O(m); Add O(L + k); query tốt nhất O(L + 1), xấu nhất O(L + k); bộ nhớ phụ O(1). Không phụ thuộc n.
30. **Hạn chế của Bloom filter?** Có false positive; không xóa được; m cố định khi tạo; muốn đổi hash phải xây lại; double hashing không độc lập thật.
31. **Vì sao đổi hash phải xây lại?** Bit cũ được đặt bởi hash cũ, nên phần tử đã thêm có thể gặp bit 0 ở vị trí mới: false negative.

## H. Chạy chương trình trước mặt thầy

- Build: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Release` rồi `cmake --build build`.
- Test: `build/bloom_tests` (69 test, exit code 0).
- Console: `build/bloom_demo`. [6] để xem Part D; [9] rồi [1] để chạy E07 với Mixed (Enter 3 lần cho giá trị mặc định).
- Trên Windows: `tools/run_week2_windows.ps1` chạy tất cả một lần.
