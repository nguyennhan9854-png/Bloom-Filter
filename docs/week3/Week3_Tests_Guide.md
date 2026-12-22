# Hướng dẫn test tuần 3 (T70 đến T79)

Tài liệu cho Nhân và Luân. Do Claude (AI) soạn ngày 22/12/2026. Code của 10 test này cũng do Claude viết; hai bạn chịu trách nhiệm hiểu, tự chạy và giải thích được khi vấn đáp.

## Cách chạy

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
build/bloom_tests          (Linux)   hoặc   build\bloom_tests.exe   (Windows)
```

Hoặc trên Windows chạy một lệnh: `powershell -ExecutionPolicy Bypass -File tools\run_week3_windows.ps1`.

Trước khi chạy test, tải danh sách từ: `python tools/get_real_dataset.py` (script Windows tự tải nếu thiếu). Kết quả đúng: 81 test, 81 PASS, exit code 0. T77 đến T79 đọc file `data/real/words_alpha.txt`, nên nếu chạy không qua CMake thì phải đứng ở thư mục gốc của dự án.

## Bảng tóm tắt

| Test | Kiểm tra gì | Lỗi mà nó bắt được | Kết quả mong đợi lấy từ đâu |
|---|---|---|---|
| T70 | Làm sạch một dòng: bỏ CR, bỏ khoảng trắng đầu cuối, đổi A-Z thành a-z | Quên bỏ `\r` của file Windows, quên đổi chữ hoa | Tính tay |
| T71 | Quy tắc từ hợp lệ: 1 đến 64 chữ a-z | Nhận nhầm số, dấu nháy, ký tự không phải ASCII, từ quá dài | Tính tay |
| T72 | Đọc nhiều dòng: dòng trống, trùng, dòng sai, đếm thống kê | Đếm sai, không bỏ trùng, giữ dòng sai | Tính tay từng dòng |
| T73 | Lỗi file: không có file, file rỗng, file toàn dòng trống | Chương trình chạy tiếp với dữ liệu rỗng thay vì báo lỗi | Quy định trong RealDataset.h |
| T74 | Đọc file thật trên đĩa có đuôi dòng Windows (CR LF) | Đọc file ở chế độ text làm khác kết quả giữa Windows và Linux | Tính tay |
| T75 | Chia tập: kích thước, không giao nhau, tái lập, báo lỗi | Trộn sai, chia trùng, không báo lỗi khi thiếu từ | Python mt19937_64 (độc lập) |
| T76 | Chiến lược mặc định là Mixed ở mọi nơi | Đổi mặc định không đồng bộ, Reset làm mất chiến lược | Quyết định tuần 3 |
| T77 | File dữ liệu thật đọc đúng như tài liệu | File bị thay đổi, đọc sai số dòng | Python (tools/week3_independent_check.py) |
| T78 | Chia 50.000 + 50.000 từ thật: không trùng, không giao, digest | Chia sai trên dữ liệu lớn, khác giữa các máy | Python |
| T79 | Standard và Mixed trên cùng dữ liệu thật (E07, seed 42) | So sánh không công bằng, FN khác 0, CSV ghi sai | Python |

## Giải thích từng test

**T70.** Hàm `Normalizeword`. Ví dụ `"  Apple\r"` thành `"apple"`: bỏ 2 dấu cách đầu, bỏ `\r` cuối, đổi `A` thành `a`. `"Don't"` thành `"don't"`: hàm chỉ làm sạch, còn việc từ chối dấu nháy là của `Isvalidword`.

**T71.** Hàm `Isvalidword`. Hợp lệ: `a`, `word`, 64 chữ `z`. Không hợp lệ: chuỗi rỗng, `abc1`, `don't`, `naïve` (chữ ï là 2 byte UTF-8), `Word` (chữ hoa, vì hàm này kiểm tra sau khi đã làm sạch), 65 chữ `z`.

**T72.** Đầu vào 8 dòng: `"Cat\r"`, `""`, `"  dog "`, `" cat"`, `"DOG"`, `"123"`, `"bird"`, `"\r"`. Đếm tay:
- 8 dòng đọc được.
- 2 dòng trống: `""` và `"\r"` (sau khi bỏ CR thì rỗng).
- 1 dòng sai: `"123"`.
- 2 dòng trùng: `" cat"` (đã có cat) và `"DOG"` (đã có dog).
- 1 dòng có CR được giữ: `"Cat\r"`.
- 2 dòng bị đổi khi làm sạch: `Cat` thành `cat`, `"  dog "` thành `dog`.
- Giữ 3 từ: cat, dog, bird.

**T73.** Ba trường hợp lỗi phải báo lỗi rõ ràng: không có file thì `runtime_error`, file rỗng hoặc chỉ có dòng trống thì `invalid_argument`. Test tạo file tạm rồi xóa sau khi chạy.

**T74.** File `"alpha\r\nBeta\r\nalpha\r\n\r\ngamma\r\n"`: 5 dòng, 1 dòng trống, 1 dòng trùng (alpha), 3 dòng có CR được giữ, 1 dòng đổi chữ hoa (Beta). Giữ alpha, beta, gamma.

**T75.** 20 từ `a` đến `t`, chia 5 + 5 với seed 42. Kết quả `h,b,l,n,c | t,q,o,a,p` được tính bằng một bản mt19937_64 viết lại hoàn toàn bằng Python, không dùng code C++. Nếu C++ ra giống Python thì cách trộn đúng và chạy giống nhau ở mọi máy. Test còn kiểm tra: chia lại ra giống hệt, seed 43 ra khác, và 3 trường hợp sai (0 member, 0 non-member, cần 21 từ mà chỉ có 20) đều bị từ chối.

**T76.** `BloomFilter(1009, 7)` không ghi chiến lược thì phải là Mixed và cho cùng vị trí với `BloomFilter(1009, 7, HashStrategy::MIXED)`. `ExperimentConfig` mặc định cũng là Mixed. Sau `Clear()` chiến lược vẫn là Mixed. Standard và Toy vẫn tạo được.

**T77.** Đọc file thật: 370.105 dòng, 0 trống, 0 sai, 0 trùng, 370.105 dòng có CR, giữ 370.105 từ, digest `0xf5ecdb358601833b`. Nếu ai đó sửa file dữ liệu thì test này báo FAIL.

**T78.** Chia thật với seed 42: 50.000 member, 50.000 non-member. `std::set` chứa member có 50.000 phần tử (không trùng), thêm non-member vào thì thành 100.000 (không giao nhau). Digest của cách chia khớp với Python.

**T79.** Cùng một bộ member và non-member, cùng m = 500.000, k = 7, chạy Standard rồi Mixed. Cả hai phải có FN = 0 và các tổng đúng. FP: Standard 1.117, Mixed 360, hai số này do Python tính độc lập. Mixed phải thấp hơn Standard. Cột `fp` trong dòng CSV phải bằng 360.

## Những test cũ đã chỉnh

Khi đổi mặc định sang Mixed, 3 test cũ báo FAIL: T17, T25 và T60. Lý do là chúng kiểm tra chính hàm Standard nhưng trước đây dựa vào mặc định ngầm. Cách sửa là ghi rõ `HashStrategy::STANDARD` trong 4 test T17, T25, T45 và T60. Kết quả mong đợi của các test này không đổi một con số nào.

T30 không ghi chiến lược nên giờ chạy bằng Mixed. Kết quả mong đợi vẫn là "0 false negatives". Con số in ra đổi từ 109 thành 132 trên 200. Theo lý thuyết, với m = 64, k = 3 và 40 member thì khoảng 121 trên 200.

## Kiểm tra test có thật sự bắt lỗi không (mutation check)

Claude đã cố ý làm hỏng code, chạy test, rồi trả code về như cũ:
- Bỏ đổi chữ hoa: T70, T72, T74 FAIL.
- Bỏ loại trùng: T72, T74 FAIL.
- Trộn sai (`Rng() % (i + 1)`): T75, T78, T79 FAIL.
- Đổi mặc định về Standard: T76 FAIL.

## Câu hỏi tự kiểm tra

1. Vì sao T75 lấy kết quả mong đợi từ Python mà không lấy từ chính chương trình C++?
2. Trong T72, vì sao `"\r"` được tính là dòng trống chứ không phải dòng sai?
3. Nếu đọc file ở chế độ text trên Windows thì T74 có thể khác gì?
4. Vì sao T79 phải dùng cùng một bộ dữ liệu cho Standard và Mixed?
5. Vì sao sửa T17 bằng cách ghi rõ STANDARD là đúng, còn sửa con số mong đợi là sai?
