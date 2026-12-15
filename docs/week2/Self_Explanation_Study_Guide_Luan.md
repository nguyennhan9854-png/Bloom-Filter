# Tài liệu ôn Self-Explanation - Phan Văn Hải Luân (25110040)

Do Claude (AI) soạn ngày 2026-12-15, theo yêu cầu của nhóm trong prompt tuần 2. Đây là **tài liệu học**, không phải bài làm.

Cách dùng (quan trọng):

- File trả lời chính thức là `docs/Self_Explanation_Luan.md`. File đó **chưa** được AI điền. Luân phải tự viết câu trả lời bằng lời của mình (tiếng Anh, câu ngắn).
- Thầy sẽ hỏi vấn đáp. Hãy hiểu từng bước, mở code và file kết quả để kiểm tra, rồi gấp tài liệu lại mà viết.
- Số liệu tuần 2 lấy từ `results/week2/` và `docs/week2/Experiment_Analysis.md`.

---

## Phần 1. Suy ra công thức xác suất

### Câu 1. Suy ra P(bit vẫn là 0 sau n lần thêm)

1. Một vị trí được chọn đều trong m bit, nên xác suất **không** trúng một bit cho trước là 1 - 1/m. (Giả định: vị trí phân bố đều.)
2. Mỗi lần thêm chọn k vị trí; n lần thêm là kn vị trí.
3. Nếu các vị trí độc lập (giả định độc lập), xác suất bit chưa bị trúng lần nào là (1 - 1/m)^(kn).
4. Xấp xỉ: (1 - 1/m)^(kn) ~= e^(-kn/m).

- **Dễ sai:** quên nói giả định nào dùng ở bước nào. Bước 1 dùng "phân bố đều", bước 3 dùng "độc lập".

### Câu 2. Vì sao cuối cùng mũ k?

- Một phần tử ngoài tập là false positive khi **cả k** bit của nó đều là 1. Xác suất một bit là 1: 1 - e^(-kn/m). Coi k bit là độc lập thì nhân k lần: (1 - e^(-kn/m))^k.

### Câu 3. Từ (1 - 1/m)^(kn) đến e^(-kn/m)

- Giới hạn: (1 - 1/m)^m tiến tới e^(-1) khi m lớn. Viết (1 - 1/m)^(kn) = ((1 - 1/m)^m)^(kn/m) ~= e^(-kn/m).
- Xấp xỉ tốt khi m lớn. Với m = 10: 0,9^10 = 0,3487 so với e^(-1) = 0,3679, còn lệch rõ. Với m = 500.000 thì sai khác không đáng kể.

### Câu 4. FPR lý thuyết cho m = 10, k = 3, n = 2, cả hai công thức

- Công thức hữu hạn: (1 - 0,9^6)^3 = (1 - 0,531441)^3 = 0,468559^3 ~= **0,1029 (10,29%)**.
- Công thức mũ: (1 - e^(-0,6))^3 = (1 - 0,548812)^3 = 0,451188^3 ~= **0,0918 (9,18%)**.
- Khác nhau vì m = 10 quá nhỏ, phép xấp xỉ e^(-1) chưa chính xác (câu 3).

### Câu 5. Vì sao công thức chỉ là xấp xỉ? (ít nhất 2 lý do cho code của mình)

1. Double hashing chỉ dùng 2 hash cơ sở, nên k vị trí **không độc lập**.
2. Với hash Standard, h1 và h2 có cùng bit thấp nhất (parity). Khi m chẵn, mảng bị lấp không đều. **Tuần 2 đo được:** E07 Standard 2,132% so với lý thuyết 0,819%.
3. Các vị trí của một phần tử có thể trùng nhau (m chẵn: khoảng 2 lần mỗi lần chạy).
4. Số bit 1 là ngẫu nhiên; trung bình của (X/m)^k lớn hơn (trung bình X / m)^k (câu 21).
5. e^(-1) thay cho (1 - 1/m)^m.

- **Tuần 2:** với hash Mixed, 8/8 cấu hình nằm sát lý thuyết (lệch tối đa 0,048 điểm phần trăm), nên lý do 1 không còn quan trọng khi không có liên hệ parity.

### Câu 6. k tối ưu cho m/n = 10. k quá nhỏ hoặc quá lớn thì sao?

- k_opt = (m / n) x ln 2 = 10 x 0,693 = **6,93**, nên chọn k = 7.
- **Tuần 2 (Mixed, m = 500.000, n = 50.000):** k = 1 cho 9,47%; k = 3 cho 1,76%; k = 5 cho 0,95%; k = 7 cho **0,84% (thấp nhất)**; k = 10 cho 1,05%.
- k nhỏ: mỗi phần tử chỉ kiểm tra ít bit, dễ trúng ngẫu nhiên. k lớn: mảng đầy nhanh (k = 10 bật 63% bit), mỗi bit dễ là 1.

## Phần 2. Độ phức tạp

### Câu 7. Thời gian add() và might_contain() với chuỗi dài L

- Add: O(L + k). Might_contain: tốt nhất O(L + 1), xấu nhất O(L + k).
- L có mặt vì hàm băm phải đọc **từng byte** của chuỗi trước khi biết vị trí. Viết O(k) là thiếu.

### Câu 8. Bộ nhớ khái niệm (m bit) khác bộ nhớ thật thế nào?

- Khái niệm: m / 8 byte. m = 500.000 thì 62.500 byte.
- Thật: `std::vector<bool>` cấp theo word 64 bit: **62.504 byte** (đo bằng `Getstoragebytes()`). Thêm đối tượng BloomFilter 88 byte (m, k, bộ đếm, con trỏ hash, phần đầu của vector) trên Linux 64 bit.
- Dữ liệu thử nghiệm (100.000 chuỗi) không thuộc filter.

## Phần 3. Quyết định kiểm thử

### Câu 9. Vì sao giá trị kỳ vọng phải từ nguồn độc lập?

- Nếu chép output của chính chương trình làm kỳ vọng thì test luôn đúng, kể cả khi code sai. Test như vậy chỉ kiểm tra "code giống chính nó".
- Tuần 2: giá trị của T56, T62, T64, T65 tính bằng Python; `tools/week2_independent_check.py` viết lại toàn bộ thuật toán bằng Python và khớp 16/16 kết quả với C++.

### Câu 10. Chọn 3 test, mỗi test bắt lỗi gì?

Gợi ý (hãy tự chọn và tự giải thích):

- T13 (giá trị FNV-1a chuẩn): bắt lỗi sai hằng số hoặc sai thứ tự XOR/nhân.
- T58 (50.000 phần tử, đủ k lần kiểm tra): bắt lỗi Early Exit dừng sai với phần tử thuộc tập, tức false negative.
- T63 (bộ đếm thực nghiệm): bắt lỗi cộng nhầm TP/FN hoặc sai mẫu số FPR.

### Câu 11. T30 chấp nhận FP nhưng bắt buộc FN = 0. Vì sao không được đòi mọi phần tử ngoài tập đều trả false?

- False positive là **tính chất hợp lệ** của Bloom filter. Đòi FP = 0 là đặc tả sai: một filter đúng vẫn sẽ trượt test, hoặc phải gian lận (ví dụ lưu cả tập). Còn FN thì không bao giờ được phép.

### Câu 12. T18 dùng hasher h2 = 20 và m = 10. Kiểm tra quy tắc gì?

- Quy tắc **Step = 0 thì đổi thành 1**. 20 mod 10 = 0; nếu không sửa thì vị trí là [3, 3, 3]; có sửa thì [3, 4, 5].

### Câu 13. Đã có những trường hợp biên nào? Còn thiếu gì?

- Đã có: m = 0, k = 0 (T02, T03); m = 1 (T20); m quá lớn (T32); hash null (T31); chuỗi rỗng (T10); chữ hoa/thường (T11); byte không phải ASCII (T39); step = 0 (T18); vị trí trùng (T51); tập rỗng (T33, T46); dữ liệu không thể tạo (T36); danh sách rỗng và số lần lặp = 0 cho thực nghiệm (T68).
- Có thể còn thiếu (tự đánh giá): chuỗi rất dài; danh sách từ thật thay vì từ ngẫu nhiên; chạy trên Windows với cùng seed để so digest dữ liệu (script tuần 2 sẽ làm).

### Câu 14. Vì sao chương trình test trả exit code 1 khi có test sai?

- Để script và công cụ tự động (CTest, `run_week2_windows.ps1`) biết là thất bại mà không cần đọc chữ. Script tuần 2 dừng lại nếu exit code khác 0.

## Phần 4. Hand trace

### Câu 15. Làm lại Part A trên giấy

- Đây là phần **tự làm**. Lưu ý: tuần 1 nhóm quyết định chỉ làm Part C viết tay. Tuần 2 thầy yêu cầu bài viết tay mới phải tự tính, có tên, MSSV, ngày: xem `docs/week2/Hand_Trace_Luan_Guide.md` (Part E).

### Câu 16. Vì sao dùng toy hash cho Part A? Vì sao không dùng trong thực nghiệm?

- Toy hash (tổng ASCII, chữ đầu mod 7) tính được bằng tay trong vài phút. FNV-1a là số 64 bit, không tính tay được.
- Phân bố rất kém: các từ cùng chữ cái và cùng chữ đầu cho cùng vị trí. Tuần 1: toy với m = 11 và 100 từ làm mảng đầy 100%, FPR 100%. Vì vậy thực nghiệm tuần 2 không dùng toy.

### Câu 17. Vì sao "sun" là FP và "pig" là TN (Part A, toy m = 10, đã thêm cat, dog)?

- cat: [2, 4, 6]; dog: [4, 7, 0]. Bit bật: 0, 2, 4, 6, 7.
- sun: h1 = 342, Start = 2; h2 = 1 + (115 mod 7) = 1 + 3 = 4. Vị trí [2, 6, 0], cả ba là 1 nên POSSIBLY PRESENT, nhưng sun chưa từng được thêm: **FP**.
- pig: h1 = 320, Start = 0; h2 = 1 + (112 mod 7) = 1 + 0 = 1. Vị trí [0, 1, 2]; bit 1 = 0 nên dừng: **TN**.

## Phần 5. DataGenerator

### Câu 18. Làm sao đảm bảo phần tử thuộc tập và ngoài tập không trùng?

- Dùng **một tập Used chung** cho cả hai danh sách. Từ nào đã có trong Used (dù là phần tử thuộc tập hay ngoài tập) thì bị bỏ. Vì vậy không có từ trùng trong một danh sách, và hai danh sách không giao nhau.
- **Trong code:** `Generaterandom()` trong `src/DataGenerator.cpp`. Kiểm tra: `Isvaliddataset()`, T28, T61 (dùng std::set đếm 100.000 từ khác nhau).

### Câu 19. Vì sao tránh std::uniform_int_distribution? Seed cố định cho ta gì?

- Chuẩn C++ quy định chính xác `mt19937_64` nhưng **không** quy định cách `uniform_int_distribution` biến đổi số. Mỗi thư viện (GCC, MSVC) có thể cho từ khác nhau. Code dùng `Rng() % 26` nên kết quả phụ thuộc chỉ vào mt19937_64.
- Seed cố định cho cùng một bộ dữ liệu mỗi lần chạy, giúp **tái tạo** và so sánh được. Tuần 2: digest của seed 42 là 0x51cca0553ff3b55e; Python tạo lại được đúng digest này.

### Câu 20. Từ ngẫu nhiên hay danh sách từ tiếng Anh thật?

- Ngẫu nhiên: tạo được số lượng tùy ý, không trùng, có seed, không cần giấy phép dữ liệu. Tuần 2 đã dùng cách này.
- Từ thật: giống ứng dụng thực tế hơn (từ có tiền tố, hậu tố chung). Cần ghi nguồn và giấy phép, và có thể không đủ 100.000 từ khác nhau.
- Hãy tự chọn và nêu lý do.

## Phần 6. Bổ sung tuần 1.1

### Câu 21. Vì sao E[(X/m)^k] khác (E[X]/m)^k? Bên nào lớn hơn?

- X là số bit 1 (ngẫu nhiên). Hàm x^k là **lồi** với k >= 1, nên theo bất đẳng thức Jensen: E[(X/m)^k] >= (E[X]/m)^k. Vậy FPR thật hơi **lớn hơn** công thức dùng giá trị trung bình. Với m lớn, X dao động rất ít nên chênh lệch nhỏ.

### Câu 22. Suy ra k_opt = (m/n) ln 2

1. Đặt p = e^(-kn/m), tức xác suất một bit còn 0. Khi đó FPR = (1 - p)^k.
2. Từ p = e^(-kn/m) có k = -(m/n) ln p.
3. ln FPR = k ln(1 - p) = -(m/n) x ln p x ln(1 - p).
4. Biểu thức ln p x ln(1 - p) đối xứng khi đổi p với 1 - p, và lớn nhất tại p = 1/2. Vậy FPR nhỏ nhất khi p = 1/2.
5. e^(-kn/m) = 1/2 nên kn/m = ln 2, tức **k = (m/n) ln 2**.

- Ý nghĩa: ở k tối ưu, khoảng một nửa số bit là 1. Tuần 2 E07 Mixed: fill 50,32%.

### Câu 23. Mô hình mất cân bằng tải khi m chẵn. Có khớp số đo không?

- Hash Standard với m chẵn: một nửa phần tử có mọi vị trí chẵn; nửa còn lại xen kẽ lẻ, chẵn. Bit chẵn nhận tải lambda_even = n(k + floor(k/2)) / m; bit lẻ nhận lambda_odd = n x ceil(k/2) / m.
- FPR ~= 0,5 x p_even^k + 0,5 x p_odd^ceil(k/2) x p_even^floor(k/2), với p = 1 - e^(-lambda).
- **Tuần 2 (50.000 từ, 5 seed):** E07 mô hình 2,166%, đo 2,132%; E08 mô hình 4,137%, đo 4,152%. Khớp trong 0,05 điểm phần trăm ở mọi k >= 3. Tỷ lệ vị trí rơi vào bit chẵn: mô hình 71,43%, đo 71,5%.

### Câu 24. Vì sao DataGenerator(42, 1, 1).Generate(13, 1) bị từ chối ở tuần 1? Tuần 1.1 xử lý thế nào?

- Từ dài 1 chữ chỉ có 26 từ. Cần 13 + 1 = 14 từ: vẫn làm được. Nhưng code tuần 1 đòi yêu cầu phải **không quá một nửa** số từ có thể có (14 > 13), nên từ chối nhầm.
- Tuần 1.1: chỉ từ chối yêu cầu **không thể** thực hiện. Yêu cầu dày đặc thì liệt kê hết các từ, xáo trộn theo seed rồi chia (`Generatebyenumeration`). Test T35.

## Phần 7. ExperimentStats, Membership Evaluation, Part C

### Câu 25. Phân loại 4 truy vấn Part C (ant, bee, atn, fox)

- ant: đã thêm, POSSIBLY PRESENT: **TP**. bee: đã thêm: **TP**.
- atn: chưa thêm nhưng cùng vị trí với ant (cùng chữ cái, cùng chữ đầu): **FP**.
- fox: chưa thêm, gặp bit 0 ở lần 2: **TN**.

### Câu 26. Vì sao mẫu số FPR là FP + TN?

- FPR hỏi: "Trong các phần tử **ngoài tập**, bao nhiêu bị báo nhầm?". Chỉ phần tử ngoài tập mới có thể là FP hay TN, nên FP + TN là số phần tử ngoài tập.
- Part C: FP / (FP + TN) = 1 / 2 = 50%. Nếu chia cho tất cả truy vấn thì 1 / 4 = 25%: sai, vì phần tử thuộc tập không bao giờ có thể là FP.

### Câu 27. Vì sao "sự thật" phải lấy từ bộ dữ liệu, không từ filter?

- Filter chính là thứ đang được đánh giá. Nếu hỏi filter để biết "có thuộc tập không" thì sẽ coi mọi câu trả lời là đúng và không bao giờ thấy FP. Bộ dữ liệu biết chắc từ nào đã được thêm.
- **Trong code:** `Runexperiment()` gọi `Stats.Recordresult(true, ...)` cho danh sách Members và `(false, ...)` cho danh sách Nonmembers.

### Câu 28. Vì sao Getfalsepositiverate() trả std::optional? Vì sao N/A tốt hơn 0%?

- Khi không có phần tử ngoài tập thì FP + TN = 0, phép chia không xác định. Trả 0% là nói sai rằng "không có FP" trong khi thật ra **chưa đo**. `std::optional` rỗng buộc người gọi xử lý trường hợp này; console in "N/A". Test T46, T52.

### Câu 29. Toy (m = 11, 100 phần tử thuộc tập) cho FPR 100%. Giải thích bằng fill ratio.

- 100 từ x 3 vị trí, chỉ có 11 bit: cả 11 bit đều thành 1 (fill 100%). Mọi truy vấn đều thấy toàn bit 1, nên mọi phần tử ngoài tập là FP. Filter đã **bão hòa**.

### Câu 30. Vì sao 0 FP trên 100 phần tử ngoài tập không chứng minh FPR = 0?

- 100 là mẫu nhỏ. Khoảng tin cậy Wilson 95% cho 0/100 là **từ 0% đến 3,7%**. FPR thật có thể tới vài phần trăm mà vẫn ra 0 trong mẫu này. Tuần 2 dùng 50.000 phần tử ngoài tập mỗi lần chạy và gộp 5 seed để có khoảng tin cậy hẹp.

### Câu 31. Vì sao dùng n = số phần tử thuộc tập, không dùng số lần gọi Add?

- Công thức dùng n là số phần tử **khác nhau**. Thêm trùng không bật bit mới. Insertcount đếm số lần gọi, có thể lớn hơn n nếu thêm trùng. Trong thực nghiệm các từ đều khác nhau, nên n = 50.000.

### Câu 32. T45 kiểm tra bộ đếm mà không tin hoàn toàn Evaluatemembership() thế nào? Thiết kế thêm 1 test

- T45 tự đếm lại số FP bằng một vòng lặp riêng gọi `Mightcontain()` cho từng phần tử ngoài tập, rồi so với số FP của `Evaluatemembership()`. Nó cũng kiểm tra TP = 200, FN = 0, tổng = 500, FPR = FP / 300, và số bit không đổi sau truy vấn.
- **Phần "thiết kế 1 test" là việc của Luân.** Thầy yêu cầu ít nhất 1 test tự đặt ra. Xem `docs/week2/Task_Assignment_Week2.md`, mục 4.

---

## Kiến thức tuần 2 cần nắm thêm (phạm vi của Luân)

- **Dữ liệu 50.000 + 50.000:** đúng số lượng, không trùng, không giao nhau, tái tạo được (digest). Xem `results/week2/week2_dataset_validation.txt` và T61.
- **8 cấu hình E01-E08:** E01-E04 đổi m (k = 3), E05-E08 cùng E02 đổi k (m = 500.000). Nói được mục đích từng nhóm.
- **FPR, FNR, Accuracy, khoảng tin cậy Wilson:** công thức và ý nghĩa. Phân biệt **điểm phần trăm** với **phần trăm** (2,132% so với 0,819%: lệch +1,313 điểm phần trăm, gấp 2,6 lần).
- **Giải thích chênh lệch:** Mixed khớp lý thuyết; Standard với m chẵn cao hơn vì parity; m nguyên tố thì khớp. Không kết luận Mixed "tốt hơn" m nguyên tố: hai kết quả chồng lên nhau.
- **Fill ratio:** đo được so với kỳ vọng 1 - e^(-kn/m). Standard với m chẵn bật ít bit hơn (48,08% so với 50,34%), vì vị trí dồn vào bit chẵn.
- **Hand-Trace B tuần 2 (Part E):** m = 17, k = 3, 4 phần tử thuộc tập, 4 phần tử ngoài tập. Phải **tự tính**: `docs/week2/Hand_Trace_Luan_Guide.md`.
- **Test của chính mình:** ít nhất 1 test tự đặt ra (yêu cầu của thầy).
