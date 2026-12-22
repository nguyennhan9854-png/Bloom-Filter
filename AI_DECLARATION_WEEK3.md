# Khai báo sử dụng AI - Tuần 3

Do Claude (AI) soạn ngày 2026-12-22 từ lịch sử làm việc thực tế và xác nhận của nhóm. Mỗi khối ứng với một mục "Công cụ AI" trong biểu mẫu. Nhóm đọc lại và sửa nếu có điểm chưa đúng.

## Câu hỏi: Có dùng LLM/AI code/AI agent không?

Có.

## Khối 1: Claude

**Công cụ AI:** Claude (Anthropic)

**Phiên bản / model:** Claude Opus 5.5

**Prompt đã dùng:**

```
2026-12-22, trong cùng phiên chat với tuần 1 và tuần 2 (toàn văn có trong lịch sử chat):
1. "TRIỂN KHAI HOÀN CHỈNH BLOOM FILTER – WEEK 3", kèm nhận xét tuần 2 của thầy:
   (1) ghi giờ chi tiết cho Nhân và Luân; (2) chọn chiến lược băm mặc định dựa trên kết quả,
   chạy dữ liệu thực tế có nguồn rõ thay vì chuỗi ngẫu nhiên; (3) luyện giải thích không nhìn
   tài liệu. Yêu cầu: bảng giờ, chọn hash mặc định, bộ dữ liệu công khai có nguồn, giấy phép,
   SHA-256, script tái lập; tích hợp vào module Experiment; so sánh Standard và Mixed; so sánh
   với tuần 2; test mới; báo cáo; tài liệu luyện vấn đáp; kiểm tra chất lượng; nhánh git week3;
   đóng gói ZIP; không tạo số liệu giả, không push, không nộp.
2. Prompt rà soát và hoàn thiện tuần 3 (soạn với ChatGPT GPT-6.2): xác nhận giờ và việc luyện
   vấn đáp của Nhân và Luân; kết quả kiểm tra độc lập của ChatGPT; sửa diễn giải Early Exit,
   script Windows, lỗi bộ dữ liệu quá nhỏ, chú thích lỗi thời, tình trạng giấy phép dữ liệu,
   giả định thống kê; kiểm thử lại và đóng gói.
```

**Nội dung AI tạo ra:**

```
Tìm, tải và ghi nguồn bộ dữ liệu words_alpha.txt (dwyl/english-words, commit cố định), file
SHA256SUMS và script tải lại để kiểm tra. Code tuần 3: include/RealDataset.h, src/RealDataset.cpp,
chương trình bloom_week3, DEFAULT_HASH_STRATEGY = MIXED và chỗ dùng nó, lựa chọn dữ liệu thật
trong menu 9; 10 test mới T70-T79 và ghi rõ HashStrategy::STANDARD trong T17, T25, T45, T60;
chạy build, test, sanitizer và thực nghiệm trên Linux; kết quả results/week3; kiểm tra độc lập
bằng Python; 4 biểu đồ; script run_week3_windows.ps1; báo cáo tuần 3 (MD, DOCX, PDF); tài liệu
chọn hash, tài liệu dữ liệu, bảng giờ, hướng dẫn test, 2 tài liệu luyện vấn đáp, danh mục minh
chứng; nội dung form và bản khai báo này. Sau đợt kiểm tra độc lập: sửa diễn giải Early Exit,
sửa script Windows, thêm kiểm tra đầu vào cho bloom_week3 và console, sửa chú thích, cập nhật
tài liệu và kiểm tra lại.
```

**Phần sinh viên đã sửa / hoàn thiện:**

```
Nguyễn Trọng Nhân soạn và gửi các prompt tuần 3 kèm nhận xét của thầy.
Theo xác nhận của nhóm ngày 22/12/2026:
- Nguyễn Trọng Nhân cùng Luân nghiên cứu thuật toán Bloom Filter; đọc, kiểm tra mã nguồn; kiểm
  tra các chức năng và chạy bộ kiểm thử; đối chiếu kết quả chương trình với số liệu thực nghiệm
  tuần 3 (phù hợp); luyện giải thích. Khoảng 15 giờ.
- Phan Văn Hải Luân cùng Nhân nghiên cứu thuật toán; đọc và rà soát mã nguồn; cùng chạy test;
  kiểm chứng kết quả với thực nghiệm; nghiên cứu dữ liệu thực tế, cách xử lý dữ liệu và kết quả
  phân tích; luyện giải thích. Khoảng 16 giờ.
- Hai bạn đã cùng luyện giải thích thuật toán, mã nguồn và kết quả, không nhìn tài liệu.
Hai bạn không tự viết mã nguồn, test hay tài liệu tuần 3; các phần này do AI tạo.
```

## Khối 2: ChatGPT

**Công cụ AI:** ChatGPT (OpenAI)

**Phiên bản / model:** GPT-6.2

**Prompt đã dùng:**

```
Nhóm dùng ChatGPT để phân tích nhận xét của thầy, xây dựng master prompt cho tuần 3 và kiểm tra
độc lập gói Bloom-Filter-Week3-Technical-Package.zip cùng Week3_Report.pdf (toàn văn prompt nằm
trong lịch sử chat ChatGPT của nhóm).
```

**Nội dung AI tạo ra:**

```
Phân tích yêu cầu và master prompt. Báo cáo kiểm tra độc lập: biên dịch g++ 14.2.0 không cảnh
báo, 81/81 test PASS, bloom_week3 và bloom_week2 chạy thành công, các dòng CSV khớp, digest dữ
liệu khớp, kiểm tra Python 16/16, sanitizer không báo lỗi, xác minh nguồn dữ liệu và Git blob
SHA trên GitHub, đối chiếu 71 test tuần 2. Phát hiện: diễn giải sai tỉ lệ Early Exit, script
Windows có thể báo đạt sai, bloom_week3 dừng bất thường khi file quá ít từ, chú thích lỗi thời,
lưu ý về giấy phép dữ liệu.
```

**Phần sinh viên đã sửa / hoàn thiện:**

```
Nhóm đưa kết quả kiểm tra của ChatGPT cho Claude để sửa; Claude sửa và kiểm tra lại.
```
