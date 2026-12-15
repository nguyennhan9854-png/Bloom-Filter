# Khai báo sử dụng AI - Tuần 2

Do Claude (AI) soạn ngày 2026-12-15 từ lịch sử làm việc thực tế. Mỗi khối ứng với một mục "Công cụ AI" trong biểu mẫu. Nhóm đọc lại và sửa nếu có điểm chưa đúng.

## Câu hỏi: Có dùng LLM/AI code/AI agent không?

Có.

## Khối 1: Claude

**Công cụ AI:** Claude (Anthropic)

**Phiên bản / model:** Claude Opus 5.5

**Prompt đã dùng:**

```
2026-12-15, trong cùng phiên chat với tuần 1 (toàn văn có trong lịch sử chat):
1. "MASTER PROMPT: BLOOM FILTER FOR APPROXIMATE MEMBERSHIP - WEEK 2": tiếp tục từ bản tuần 1
   đã được duyệt; thực nghiệm 50.000 + 50.000 với ít nhất 4 (ưu tiên 8) cấu hình m/k; so sánh
   Standard/Mixed với m chẵn và m nguyên tố; thu thập 30 chỉ số; test mới; hướng dẫn Hand-Trace;
   tài liệu ôn 69 câu Self-Explanation; tài liệu vấn đáp; biểu đồ; script Windows; báo cáo tuần 2
   (MD, DOCX, PDF); nội dung nộp bài; khai báo AI; đóng gói ZIP; không tạo số liệu giả,
   không làm tuần 3, không tự nộp hoặc push.
2. Kèm ảnh nhận xét tuần 1 của thầy (các việc cần làm ở tuần 2).
```

**Nội dung AI tạo ra:**

```
Toàn bộ code tuần 2: module Experiment, chương trình bloom_week2, menu [9] Week 2 Lab và Hand-Trace
Part D/E trong console, hàm Getstoragebytes(); 14 test mới T56-T69; chạy build, test, sanitizer
và 80 lần thực nghiệm trên Linux; file kết quả results/week2; chương trình kiểm tra độc lập bằng
Python; 8 biểu đồ; script run_week2_windows.ps1; báo cáo tuần 2 (MD, DOCX, PDF); tài liệu thiết kế,
phân tích, đề Hand-Trace và đáp án, tài liệu ôn Self-Explanation, tài liệu vấn đáp, danh mục
minh chứng; nội dung form và bản khai báo này.
```

**Phần sinh viên đã sửa / hoàn thiện:**

```
Nguyễn Trọng Nhân soạn và gửi prompt tuần 2 (dựa trên nhận xét của thầy) và gửi ảnh nhận xét.
Nguyễn Trọng Nhân viết tay Hand-Trace Part D (5 trang, có tên, MSSV, ngày, chữ ký), có tham khảo
tài liệu AI, tự sửa các lỗi tính toán trong bài (Start của "hat", bit 5, kết quả "pen") và đối chiếu
với chương trình bloom_demo (khớp).
Nguyễn Trọng Nhân chạy tools/run_week2_windows.ps1 trên Windows (g++ 16.2.0): 0 warning, 69/69 test,
80/80 kết quả khớp Linux, ALL CHECKS PASSED.
Nguyễn Trọng Nhân thêm test T-NHAN-01 vào tests/test_bloom.cpp với sự hỗ trợ của ChatGPT, biên dịch
và chạy 70/70 PASS, lưu log results/week2/windows/Nhan_Personal_Test.txt.
Phan Văn Hải Luân thêm test T-LUAN-01 vào tests/test_bloom.cpp với sự hỗ trợ của ChatGPT GPT-6.2,
biên dịch và chạy 71/71 PASS, lưu log results/week2/windows/Luan_Personal_Test.txt.
Phan Văn Hải Luân viết tay Hand-Trace Part E (4 trang, có tên, MSSV, ngày, chữ ký) với sự hỗ trợ của
tài liệu tham khảo và lời giải do ChatGPT GPT-6.2 hỗ trợ, rồi chạy bloom_demo option 6 để đối chiếu
(khớp). Không ghi nhận là tự tính hoàn toàn độc lập.
Hai bạn đã trả lời Self-Explanation (Nhân 37/37 câu, Luân 32/32 câu) ngày 15/12/2026, có sử dụng
AI để soạn và sắp xếp lời giải thích, như đã khai báo ở cuối mỗi file.
```

Công cụ AI khác: ChatGPT (OpenAI) được Nhân dùng để hỗ trợ viết test T-NHAN-01 (tên phiên bản và
prompt chưa được ghi lại; Nhân bổ sung nếu form yêu cầu). ChatGPT GPT-6.2 được Luân dùng để hỗ trợ
viết test T-LUAN-01. Hai test này không phải mã nguồn hoàn toàn tự viết độc lập.

## Khối 2: ChatGPT (chỉ điền nếu nhóm có dùng trong tuần 2)

Nhóm có dùng ChatGPT ở tuần 2 (theo thông tin nhóm cung cấp):
- Nguyễn Trọng Nhân: ChatGPT hỗ trợ viết test T-NHAN-01 (tên phiên bản chưa ghi lại).
- Phan Văn Hải Luân: ChatGPT GPT-6.2 hỗ trợ viết test T-LUAN-01 và tạo tài liệu tham khảo, lời giải cho Hand-Trace Part E.
Prompt cụ thể không được lưu trong dự án. Nếu form yêu cầu, hai bạn tự bổ sung prompt thật; không tự điền.
