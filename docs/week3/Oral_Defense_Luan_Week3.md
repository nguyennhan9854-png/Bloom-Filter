# Luyện vấn đáp tuần 3 – Phan Văn Hải Luân (Testing and Analysis)

Do Claude (AI) soạn ngày 22/12/2026 để hai bạn ôn. Đây là tài liệu ôn tập, không phải câu trả lời của sinh viên. Thầy yêu cầu luyện giải thích thuật toán, mã nguồn và kết quả mà không nhìn tài liệu, nên hãy đọc, gấp tài liệu lại, rồi tự nói thành tiếng.

Trạng thái luyện tập: **đã luyện** (nhóm xác nhận ngày 22/12/2026). Nhân và Luân đã cùng nhau luyện giải thích thuật toán, mã nguồn và kết quả, không nhìn tài liệu. Tài liệu này do AI chuẩn bị; việc luyện tập là của hai bạn. Chưa có kết quả vấn đáp chính thức do thầy đánh giá.

## 1. Nguồn gốc dữ liệu thật

Cần nói được:
- Tên: `words_alpha.txt` trong repo GitHub `dwyl/english-words`.
- Phiên bản cố định: commit `20f5cc9b...`, tải ngày 22/12/2026.
- Giấy phép: Unlicense (public domain), được chép và phân phối lại.
- Nguồn gốc theo README của repo: danh sách khoảng 350.000 từ tiếng Anh từ Infochimps.
- 370.105 dòng, 4.234.910 byte, đuôi dòng Windows, SHA-256 bắt đầu bằng `3ed0c946`.
- Không có dữ liệu cá nhân.
- Kiểm chứng: `tools/get_real_dataset.py` tải lại và so SHA-256, kết quả giống hệt.

Câu hỏi luyện:
1. Vì sao phải ghim một commit cố định?
2. SHA-256 dùng để làm gì ở đây?
3. Vì sao không dùng danh sách tên miền (Tranco)? (Mạng của môi trường làm việc chặn trang đó; nhóm không bịa dữ liệu thay thế.)

## 2. Tiền xử lý và chuẩn hóa

Quy tắc: bỏ CR, cắt khoảng trắng và tab, đổi A-Z thành a-z, bỏ dòng trống, chỉ giữ từ 1 đến 64 chữ a-z, bỏ từ trùng (giữ bản đầu).

Kết quả trên file thật: 0 dòng trống, 0 dòng sai, 0 dòng trùng, bỏ CR ở cả 370.105 dòng, giữ 370.105 từ. File gốc vốn đã sạch, nhưng các quy tắc vẫn cần cho file khác (T70 đến T74 kiểm tra bằng file nhỏ có lỗi).

Câu hỏi luyện:
4. Đổi chữ hoa thành chữ thường có làm sai ý nghĩa dữ liệu không? (Với từ điển tiếng Anh thì không; "Apple" và "apple" là một từ.)
5. Vì sao bỏ CR là quan trọng khi so sánh Windows và Linux?

## 3. Chia Members và Non-members

- Trộn bằng Fisher-Yates với `mt19937_64(seed)`, lấy 50.000 từ đầu làm member, 50.000 từ tiếp làm non-member. 270.105 từ còn lại không dùng.
- 5 seed: 42, 1001, 2026, 31337, 777777 (giống tuần 2).
- Non-member là từ thật nhưng không được chèn. Ground truth là "đã chèn hay chưa", lấy từ dữ liệu, không lấy từ filter.
- Không giao nhau: mỗi từ chỉ xuất hiện một lần trong danh sách đã bỏ trùng, và mỗi vị trí sau khi trộn chỉ thuộc một nhóm. Kiểm tra lại bằng `Isvaliddataset` và `std::set` (T78).

Câu hỏi luyện:
6. Non-member có bắt buộc phải là từ không tồn tại trong file gốc không?
7. Làm sao biết hai máy khác nhau chia giống nhau? (So digest; Python cũng ra cùng digest.)

## 4. Thực nghiệm công bằng

Standard và Mixed dùng chung: cùng member, cùng non-member, cùng thứ tự chèn và truy vấn, cùng m, k, cùng máy, cùng cách đo, cùng công thức. Thời gian lấy trung vị của 9 lần chạy, chỉ so sánh trong cùng một lần chạy trên một máy.

Câu hỏi luyện:
8. Nếu Mixed dùng seed 42 còn Standard dùng seed 1001 thì so sánh sai ở đâu?
9. Vì sao không so thời gian tuần 2 với tuần 3 như cùng điều kiện?

## 5. Công thức và ý nghĩa m, n, k

- FPR = FP / (FP + TN), mẫu số chỉ gồm non-member.
- FNR = FN / (FN + TP).
- FPR lý thuyết ≈ (1 - e^(-kn/m))^k. k tối ưu ≈ (m/n) × ln 2. Với m = 500.000, n = 50.000 thì k_opt ≈ 6,93.
- Tăng m thì FPR giảm (E01 đến E04). k quá nhỏ hoặc quá lớn đều làm FPR tăng (E05 đến E08).

Câu hỏi luyện:
10. Tính lại FPR lý thuyết của E07 (m = 500.000, k = 7, n = 50.000).
11. Vì sao công thức chỉ là xấp xỉ? Nêu ít nhất 2 lý do trong chương trình của nhóm.

## 6. Đọc biểu đồ

- `01_week3_fpr_vs_theory.png`: FPR đo được (cột) và lý thuyết (vạch). Mixed sát vạch; Standard cao hơn ở các cấu hình k > 1.
- `02_week2_vs_week3_ratio.png`: tỉ số đo/lý thuyết. Đường liền là dữ liệu thật, đường đứt là dữ liệu ngẫu nhiên. Hai loại dữ liệu cho cùng một hình dạng.
- `03_week3_hash_comparison.png`: k = 7, m chẵn và m nguyên tố. Chỉ Standard với m chẵn cao bất thường (2,164%, 71,4% vị trí chẵn).
- `04_week3_timing.png`: thời gian mỗi phần tử của hai chiến lược gần nhau.

## 7. So sánh dữ liệu ngẫu nhiên và dữ liệu thật

| | Tuần 2 (ngẫu nhiên) | Tuần 3 (từ thật) |
|---|---|---|
| Mixed: lý thuyết nằm trong khoảng 95% | 8/8 | 8/8 |
| Standard: lý thuyết nằm trong khoảng 95% | 1/8 | 1/8 |
| E07 Standard | 2,132% | 2,164% |
| E07 Mixed | 0,840% | 0,790% |
| FN | 0 | 0 |

Kết luận cần nói: vấn đề của Standard nằm ở hàm băm (liên kết chẵn lẻ), không phải ở dữ liệu. Dữ liệu thật có cấu trúc (tiền tố, hậu tố chung) nhưng kết quả vẫn giống.

Câu hỏi luyện:
12. Vì sao kết quả giống nhau trên hai loại dữ liệu lại là bằng chứng mạnh?
13. E07 Mixed tuần 3 là 0,790%, thấp hơn lý thuyết 0,819%. Có phải lỗi không? (Không; lý thuyết vẫn nằm trong khoảng tin cậy [0,756%; 0,825%].)
14. Vì sao khoảng Wilson gộp 5 seed chỉ là ước lượng tham khảo? (Công thức lý thuyết dựa trên giả định băm đều và độc lập; 5 seed lấy mẫu từ cùng một bộ từ nên các lần chạy không hoàn toàn độc lập.)

## 8. Test tuần 3

Đọc `docs/week3/Week3_Tests_Guide.md`. Phải giải thích được T72 (đếm tay 8 dòng), T75 (vì sao lấy kết quả từ Python), T78 (kiểm tra không giao nhau) và T79 (so sánh công bằng).

## Thuật ngữ

- Ground truth: đáp án đúng lấy từ dữ liệu.
- Seed: số khởi tạo để trộn ra cùng kết quả mỗi lần.
- Digest: dấu vân tay ngắn của cả danh sách từ.
- Khoảng tin cậy Wilson 95%.

## Tự kiểm chứng

- Chạy `build/bloom_week3` rồi `python tools/week3_independent_check.py`; dòng cuối phải là "all match".
- Chạy `python tools/make_week3_charts.py` rồi mở `results/week3/week3_analysis.txt`.
- Tự tính lại T72 trên giấy trước khi xem đáp án.
