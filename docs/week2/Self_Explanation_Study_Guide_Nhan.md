# Tài liệu ôn Self-Explanation - Nguyễn Trọng Nhân (25110047)

Do Claude (AI) soạn ngày 2026-12-15, theo yêu cầu của nhóm trong prompt tuần 2. Đây là **tài liệu học**, không phải bài làm.

Cách dùng (quan trọng):

- File trả lời chính thức là `docs/Self_Explanation_Nhan.md`. File đó **chưa** được AI điền. Nhân phải tự viết câu trả lời bằng lời của mình (tiếng Anh, câu ngắn).
- Thầy đã yêu cầu: "Mỗi em tự giải thích được từng hàm băm và cơ chế Early Exit không nhìn code". Thầy sẽ hỏi vấn đáp, nên chép nguyên văn không giúp được gì.
- Cách học đề xuất: đọc giải thích, mở đúng file/hàm trong code, tự chạy ví dụ, gấp tài liệu lại rồi viết câu trả lời.
- Tên biến trong câu hỏi tuần 1 là tên cũ (ví dụ `setBitCount_`). Tên hiện tại trong code: `Setbitcount`, `Bitcount`, `Hashcount`...

---

## Phần 1. Thiết kế Bloom filter

### Câu 1. Bloom filter giải quyết bài toán gì tốt hơn hash set?

- **Giải thích:** Bloom filter trả lời câu hỏi "phần tử này có trong tập không?" với bộ nhớ rất nhỏ, vì nó **không lưu phần tử**, chỉ lưu m bit. Đổi lại, nó có thể trả lời sai theo một hướng: nói "có thể có" cho một phần tử chưa từng thêm (false positive). Nó không bao giờ nói "chắc chắn không có" cho phần tử đã thêm.
- **Ví dụ từ tuần 2:** 50.000 từ, m = 500.000 bit chỉ tốn 62.500 byte. Một `std::unordered_set<std::string>` chứa 50.000 từ tốn hơn 1,6 MB (mỗi đối tượng string đã 32 byte).
- **Dễ sai:** nói Bloom filter "nhanh hơn" hash set. Điểm mạnh chính là **bộ nhớ**; tốc độ hai bên cùng cỡ O(L).
- **Thầy có thể hỏi thêm:** Khi nào KHÔNG nên dùng Bloom filter? (Khi không chấp nhận false positive, hoặc khi cần xóa, hoặc cần lấy lại phần tử.)

### Câu 2. Trong đối tượng BloomFilter lưu những gì?

- **Trong code:** `include/BloomFilter.h`, phần `private`.
- `Bitcount`: m, số bit. `Hashcount`: k, số vị trí mỗi phần tử. `Hasher`: con trỏ hàm băm (tạo h1, h2). `Strategy`: tên chiến lược băm (STANDARD, MIXED, TOY, CUSTOM). `Bits`: mảng bit `std::vector<bool>`. `Setbitcount`: số bit đang là 1. `Insertcount`: số lần gọi Add().
- **Dễ sai:** nói filter lưu các từ. Không có từ nào được lưu.
- **Hỏi thêm:** Tại sao cần lưu `Strategy`? (Để biết hash nào đã đặt các bit, khi đổi hash phải xây lại filter.)

## Phần 2. Lưu mảng bit

### Câu 3. m = 500.000 tốn bao nhiêu byte với vector<bool> và vector<int>?

- `std::vector<bool>` gói 8 bit vào 1 byte: 500.000 / 8 = **62.500 byte**. Thực tế (đo tuần 2, `Getstoragebytes()`): 62.504 byte, vì nó cấp theo từng word 64 bit (7.813 word x 8 byte).
- `std::vector<int>`: 500.000 x 4 byte = **2.000.000 byte**, gấp 32 lần.
- **Trong code:** `BloomFilter::Getstoragebytes()`, test T59.
- **Hỏi thêm:** Vì sao số thật lớn hơn m/8 một chút? (Làm tròn lên bội số 64 bit.)

### Câu 4. Vì sao giữ biến đếm Setbitcount thay vì đếm lại mỗi lần?

- Đếm lại phải duyệt m bit, tốn O(m). Biến đếm cho kết quả O(1).
- Nó chỉ tăng khi một bit **đổi từ 0 sang 1** trong `Add()` (`if (!Bits[Index]) { Bits[Index] = true; ++Setbitcount; }`). Bit đã là 1 thì không tăng.
- **Dễ sai:** nghĩ Setbitcount = n x k. Sai, vì các vị trí trùng nhau. Ví dụ tuần 2 Part D: 2 từ x 4 vị trí = 8, và đúng 8 bit được bật vì không trùng; còn Part E: 4 x 3 = 12 vị trí nhưng chỉ 9 bit.

### Câu 5. Vì sao code bên ngoài không sửa được bit?

- `Bits` là `private`. Các hàm public chỉ đọc (`const`): `Getbit()` trả về **bản sao** bool, không trả về tham chiếu. Chỉ `Add()` (đặt bit lên 1) và `Clear()` (xóa hết) được đổi mảng.
- **Tính năng C++:** `private`, hàm thành viên `const`, trả về giá trị thay vì tham chiếu.
- **Hỏi thêm:** Nếu có hàm cho đặt bit về 0 thì sao? (Có thể gây false negative.)

## Phần 3. Hàm băm

### Câu 6. Viết vòng lặp FNV-1a và DJB2 bằng mã giả

- **FNV-1a 64:** `h = 14695981039346656037` (offset basis). Với mỗi byte b: `h = h XOR b`, rồi `h = h * 1099511628211` (FNV prime), lấy mod 2^64.
- **DJB2 64:** `h = 5381`. Với mỗi byte b: `h = h * 33 + b`, mod 2^64.
- **Mixed:** lấy h1, h2 của Standard rồi cho mỗi giá trị qua `Mix64` (MurmurHash3 fmix64): `x ^= x >> 33; x *= 0xff51afd7ed558ccd; x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53; x ^= x >> 33`.
- **Toy:** h1 = tổng mã ASCII; h2 = 1 + (mã chữ đầu mod 7). Chỉ dùng để tính tay.
- **Trong code:** `src/HashFunctions.cpp`: `Fnv1a64`, `Djb2_64`, `Mix64`, `Productionbasehashes`, `Mixedbasehashes`, `Toybasehashes`.
- **Độ phức tạp:** O(L) cho mỗi hàm (một lần qua các byte).
- **Dễ sai:** FNV-1a là XOR **trước** rồi mới nhân (FNV-1 thì ngược lại).

### Câu 7. Tính Djb2_64("ab") bằng tay

- Bắt đầu h = 5381.
- 'a' = 97: h = 5381 x 33 + 97 = 177.573 + 97 = **177.670**.
- 'b' = 98: h = 177.670 x 33 + 98 = 5.863.110 + 98 = **5.863.208**.
- Số nhỏ nên chưa tràn 64 bit. Đã kiểm tra bằng Python.

### Câu 8. Vì sao hàm băm phải tất định?

- Add("cat") và Mightcontain("cat") phải ra **cùng k vị trí**. Nếu hash lần sau khác lần trước, query sẽ kiểm tra những bit chưa từng được đặt, nên gặp bit 0 và trả lời "chắc chắn không có" cho phần tử đã thêm. Đó là **false negative**, điều Bloom filter không được phép có.
- **Hỏi thêm:** Vì sao không dùng `std::hash`? (Kết quả không được chuẩn quy định, khác nhau giữa trình biên dịch, khó kiểm chứng độc lập.)

### Câu 9. Vì sao dùng unsigned char?

- `char` có thể là số có dấu. Byte >= 128 (ví dụ chữ có dấu UTF-8) sẽ thành số âm, khi đổi sang 64 bit bị mở rộng dấu, nên hash sai so với định nghĩa chuẩn (định nghĩa trên byte 0..255).
- `unsigned char` luôn cho 0..255. Test T39 kiểm tra chuỗi có byte không phải ASCII.

### Câu 10. Vì sao tràn số an toàn ở đây mà không an toàn với signed int?

- Số **không dấu** tràn thì quay vòng mod 2^64: chuẩn C++ quy định rõ. FNV-1a và DJB2 được thiết kế dựa trên tính chất này.
- Số **có dấu** tràn là undefined behavior: trình biên dịch được phép làm bất cứ gì. Sanitizer UBSan sẽ báo lỗi.

## Phần 4. Double hashing

### Câu 11. Vì sao 2 hash cơ sở là đủ?

- Từ h1, h2 tạo k vị trí: index(i) = (h1 + i x h2) mod m. Kirsch và Mitzenmacher (2006) chứng minh cách này cho FPR tiệm cận giống k hàm băm riêng.
- Lợi: chỉ băm chuỗi **một lần** (O(L)) thay vì k lần (O(kL)).
- **Dễ sai:** nói k vị trí "độc lập". Không độc lập. Tuần 2 cho thấy khi h1, h2 có liên hệ (parity) thì FPR tăng rõ.

### Câu 12. "mod m" để làm gì?

- Đưa số 64 bit rất lớn về khoảng 0..m-1, tức một vị trí hợp lệ trong mảng bit.

### Câu 13. Step = 0 thì sao?

- Mọi vị trí đều bằng Start. Phần tử chỉ dùng **1 bit** thay vì k bit, FPR tăng mạnh.
- **Ví dụ (test T18):** hasher thử cho h1 = 3, h2 = 20, m = 10. Step = 20 mod 10 = 0, nên các vị trí là [3, 3, 3]. Code đổi Step thành 1, ra [3, 4, 5].
- **Trong code:** `Makeprobesequence()`: `if (Sequence.Step == 0) { Sequence.Step = 1; }`.

### Câu 14. "fox" ra 3, 8, 3 (toy, m = 10). Khi nào k vị trí chắc chắn khác nhau?

- fox: h1 = 102 + 111 + 120 = 333, Start = 3. h2 = 1 + (102 mod 7) = 1 + 4 = 5, Step = 5. Vị trí: 3, 8, 13 mod 10 = 3.
- Chu kỳ = m / gcd(Step, m) = 10 / 5 = 2, nên sau 2 bước quay lại.
- Với m **nguyên tố**: mọi Step từ 1 đến m-1 có gcd(Step, m) = 1, chu kỳ = m. Vậy nếu k <= m thì k vị trí khác nhau.
- **Số liệu tuần 2:** m chẵn 500.000 có khoảng 2 vị trí lặp mỗi lần chạy; m = 500.009 (nguyên tố) có 0.

### Câu 15. Vì sao viết index = (index + step) % m?

- Tránh tính i x h2: tích hai số 64 bit có thể tràn, cho kết quả khác công thức toán.
- Phép cộng rẻ hơn phép nhân.
- Vì Index < m và Step < m nên Index + Step < 2m. Constructor cấm m > SIZE_MAX / 2, nên phép cộng không bao giờ tràn.
- Kết quả bằng (Start + i x Step) mod m (tính chất của phép mod).

### Câu 16. Hai từ trùng một vị trí? Trùng tất cả vị trí?

- Trùng **một** vị trí: bình thường, bit dùng chung. Chính điều này làm mảng đầy dần và gây false positive.
- Trùng **tất cả** vị trí: filter không phân biệt được hai từ. Thêm từ này thì từ kia luôn là false positive. Ví dụ tuần 1: "ant" và "atn" (toy, cùng chữ cái, cùng chữ đầu).

## Phần 5. Add()

### Câu 17. Mã giả Add()

```
Add(item):
    (start, step) = Makeprobesequence(item)   // hash once
    index = start
    repeat k times:
        if bit[index] == 0: bit[index] = 1, setbitcount += 1
        index = (index + step) mod m
    insertcount += 1
```

- **Độ phức tạp:** O(L + k) thời gian, O(1) bộ nhớ phụ.

### Câu 18. Thêm cùng một từ hai lần có sao không?

- Không. Lần hai đặt đúng các bit đã là 1, mảng không đổi. Setbitcount không tăng; chỉ Insertcount tăng (đếm số lần gọi). Test T08.

## Phần 6. Mightcontain()

### Câu 19. Mã giả Mightcontain()

```
Inspectquery(item):
    (start, step) = Makeprobesequence(item)
    index = start, checked = 0
    repeat k times:
        checked += 1
        if bit[index] == 0: return (false, checked)   // early exit
        index = (index + step) mod m
    return (true, checked)

Mightcontain(item) = Inspectquery(item).Possiblypresent
```

### Câu 20. Vì sao trả false ngay ở bit 0 đầu tiên?

- Nếu từ đã được thêm thì **tất cả** k bit của nó đã thành 1, và bit không bao giờ quay về 0 (chỉ Clear() mới xóa). Một bit 0 chứng minh từ chưa từng được thêm. Đọc tiếp các bit còn lại cũng không đổi được kết luận.
- **Số liệu tuần 2 (E07, Mixed):** trung bình chỉ 2,0 lần kiểm tra cho một phần tử không thuộc tập, thay vì 7.

### Câu 21. Vì sao "true" chỉ là "possibly present"?

- Các bit 1 có thể do **nhiều từ khác** bật lên. Ví dụ tuần 2 Part D: "pen" chưa từng được thêm, nhưng 4 bit của nó đều do "hat" và "ram" bật. Demo không bao giờ in "DEFINITELY PRESENT" vì filter không thể biết chắc.

### Câu 22. Chứng minh phần tử đã thêm không bao giờ bị false negative

1. Add(x) tính đúng k vị trí của x và đặt tất cả lên 1.
2. Không thao tác nào (Add, query) đặt bit về 0. Chỉ Clear() làm vậy, và sau Clear() filter là filter mới.
3. Query(x) tính lại **đúng** k vị trí đó (hash tất định, cùng m, k, cùng hash).
4. Vậy cả k bit đều là 1, query trả "possibly present".

- Điều kiện: không đổi hash hay m giữa chừng (xem câu 35). Tuần 2: FN = 0 trong cả 80 lần chạy (4 triệu truy vấn phần tử thuộc tập).

## Phần 7. Độ phức tạp

### Câu 23. Thời gian của Add, Mightcontain, constructor

- Add: O(L + k). Mightcontain: tốt nhất O(L + 1), xấu nhất O(L + k). Constructor: O(m) (khởi tạo m bit về 0).
- L xuất hiện vì phải băm cả chuỗi trước khi biết vị trí nào.

### Câu 24. Thời gian Add() có phụ thuộc n không?

- Không. Add chỉ băm từ và đặt k bit, không duyệt các phần tử đã thêm. n chỉ ảnh hưởng **FPR** (mảng đầy hơn), không ảnh hưởng thời gian.

## Phần 8. Hạn chế

### Câu 25. Vì sao không xóa phần tử được?

- Một bit có thể thuộc nhiều từ. Đặt bit về 0 để xóa từ A có thể làm từ B (vẫn còn trong tập) có một bit 0, tức **false negative**.
- Cách sửa đã biết: Counting Bloom filter (mỗi ô là bộ đếm thay vì 1 bit). Đây là ngoài phạm vi đồ án hiện tại.

### Câu 26. Chọn một hạn chế và cách sửa

- Gợi ý nên chọn hạn chế parity, vì tuần 2 đã có số liệu. Hash Standard với m chẵn cho FPR 2,132% so với lý thuyết 0,819% (E07). Có hai cách sửa đã đo được: m nguyên tố (500.009 cho 0,812%) hoặc hash Mixed (0,840%).
- Hãy tự chọn và giải thích bằng lời của mình.

## Phần 9. Bổ sung tuần 1.1

### Câu 27. Vì sao Add và Mightcontain không gọi Gethashindices nữa?

- Gethashindices tạo một `std::vector` k phần tử mỗi lần gọi (cấp phát bộ nhớ, O(k) bộ nhớ). Add và query giờ dùng `Makeprobesequence()` và tính từng vị trí trong vòng lặp, nên bộ nhớ phụ là **O(1)** và query có thể dừng sớm mà không tính hết k vị trí.
- Gethashindices vẫn còn, chỉ dùng cho hiển thị và test. T38 kiểm tra hai cách cho cùng kết quả.

### Câu 28. Chứng minh bit thấp nhất của FNV-1a và DJB2 luôn bằng nhau

- Bit thấp nhất = tính chẵn lẻ (parity).
- FNV-1a: h = (h XOR b) x P, P lẻ. Nhân với số lẻ giữ parity, nên parity mới = parity(h) XOR parity(b). Giá trị ban đầu 14695981039346656037 là số lẻ.
- DJB2: h = h x 33 + b, 33 lẻ. Parity mới = parity(h) XOR parity(b) (cộng mod 2 chính là XOR). Giá trị ban đầu 5381 là số lẻ.
- Hai hàm bắt đầu cùng parity (lẻ) và cập nhật parity giống hệt nhau với mỗi byte, nên **luôn bằng nhau** với mọi chuỗi. Test T40.

### Câu 29. Vì sao m nguyên tố bỏ được vấn đề parity? Nó chưa đảm bảo điều gì?

- Với m chẵn: x mod m giữ nguyên parity của x, nên Start và Step luôn cùng chẵn hoặc cùng lẻ, và bit chẵn bị dùng nhiều hơn (tuần 2 đo được 71,5% vị trí rơi vào bit chẵn).
- Với m lẻ (nguyên tố): parity của x mod m còn phụ thuộc vào floor(x / m), nên mối liên hệ bị phá. Tuần 2 đo được: bit chẵn 50,0%, FPR 0,812% gần lý thuyết 0,819%.
- **Chưa đảm bảo:** h1, h2 độc lập thật; các mối liên hệ khác (nếu có) cũng không bị loại. Dữ liệu chỉ cho thấy vấn đề parity đã hết.

## Phần 10. QueryResult, Query Trace, hash strategy

### Câu 30. Vì sao Inspectquery trả về struct QueryResult?

- Cần hai thông tin: câu trả lời (`Possiblypresent`) và **số lần kiểm tra** (`Checkedbits`). Số lần kiểm tra dùng cho Query Trace, thống kê Early Exit của tuần 2 (probes tiết kiệm) và test T42, T43, T54, T56.

### Câu 31. Vì sao tăng Checkedbits trước khi đọc bit? "aab" sẽ ra sao nếu tăng sau?

- Lần kiểm tra phát hiện bit 0 cũng là một lần đọc, phải được đếm.
- "aab" (toy, m = 11, đã thêm ant, bee): vị trí [6, 2, 9]; bit 6 = 0. Đếm trước cho 1 lần kiểm tra (đúng). Nếu chỉ tăng sau khi thấy bit 1 thì hiện **0** lần, sai, vì thật ra đã đọc 1 bit.

### Câu 32. Trace Inspectquery("fox"), m = 11, đã thêm ant và bee

- fox: h1 = 333, Start = 333 mod 11 = 3; h2 = 5, Step = 5. Vị trí [3, 8, 2].
- Bit đang bật: 0, 3, 4, 5, 7.
- Lần 1: bit 3 = 1, đi tiếp. Lần 2: bit 8 = 0, **dừng**. Bit 2 không được đọc. Kết quả: 2/3 lần kiểm tra, "definitely not present", TN.

### Câu 33. Tốt nhất / xấu nhất của Inspectquery. Vì sao Early Exit không tiết kiệm được O(L)?

- Tốt nhất O(L + 1) (bit đầu là 0); xấu nhất O(L + k) (phần tử thuộc tập, false positive, hoặc bị loại ở lần cuối).
- Phải băm **xong cả chuỗi** mới biết Start và Step, tức trước khi đọc bit nào. Early Exit chỉ tiết kiệm phần đọc bit.

### Câu 34. "aac" bị loại ở lần kiểm tra cuối. Đó có phải Early Exit không?

- aac: [7, 3, 10]; bit 7 = 1, bit 3 = 1, bit 10 = 0. Dừng ở lần 3/3.
- Câu trả lời vẫn đúng (bit 0 vẫn chứng minh không có), nhưng **tiết kiệm 0 lần**, vì đã đọc đủ k bit. Test T54. Tương tự "box" trong Part D tuần 2 (4/4).

### Câu 35. Vì sao đổi hash strategy phải xây lại filter?

- Các bit hiện có được đặt theo hash **cũ**. Hash mới cho vị trí khác. Một từ đã thêm có thể có vị trí mới trùng bit 0, nên query trả "definitely not present", tức **false negative**.
- **Trong code:** đổi cấu hình trong console tạo `BloomFilter` mới (`Configurefilter`); test T55 kiểm tra Clear() giữ nguyên cấu hình.

### Câu 36. Query Trace khác query thường thế nào về chi phí? Hàm nào là query thật?

- Trace gọi thêm `Gethashindices()`: tính đủ k vị trí (kể cả sau bit 0), cấp phát vector O(k), và in ra màn hình. Query thật là `Inspectquery()` / `Mightcontain()`: O(1) bộ nhớ, dừng sớm.

### Câu 37. Vì sao Mightcontain gọi Inspectquery?

- Chỉ có **một** thuật toán query. Nếu viết hai vòng lặp, một vòng có thể bị sửa mà vòng kia không, làm hai hàm trả lời khác nhau. T50 kiểm tra Inspectquery, Mightcontain và might_contain luôn giống nhau.

---

## Kiến thức tuần 2 cần nắm thêm (phạm vi của Nhân)

- **Ba hàm băm:** Standard (FNV-1a + DJB2, mặc định), Mixed (fmix64 của cả hai), Toy (chỉ để tính tay). Nói được mỗi hàm làm gì, không nhìn code (câu 6).
- **Early Exit có số liệu:** phần tử thuộc tập luôn tốn k lần kiểm tra (T58). Phần tử ngoài tập tốn trung bình (1 - f^k) / (1 - f) với f là fill ratio: E07 Mixed đo 1,998, công thức 1,997.
- **Hand-Trace A tuần 2 (Part D):** m = 13, k = 4, có các truy vấn dừng ở lần kiểm tra 1, 2, 3, 4 và một false positive. Phải **tự tính**: `docs/week2/Hand_Trace_Nhan_Guide.md`.
- **Tích hợp console:** menu [9] Week 2 Experiment Lab (`Week2lab()` trong `src/main.cpp`): chạy một cấu hình, chạy bộ E01-E08, so sánh hash, xuất CSV. Biết chạy trước mặt thầy.
- **Hàm mới trong lõi:** `Getstoragebytes()` (bộ nhớ thật của mảng bit).
- **Test của chính mình:** thầy yêu cầu ít nhất 1 test do em tự đặt ra (xem `docs/week2/Task_Assignment_Week2.md`, mục 4).
