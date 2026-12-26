# Khai báo sử dụng AI - Tuần 4

Do Claude (AI) soạn ngày 26/12/2026 từ lịch sử làm việc thực tế. Mỗi khối ứng với một mục "Công cụ AI" trong biểu mẫu. Nhóm đọc lại, sửa nếu chưa đúng, và bổ sung phần sinh viên đã làm sau khi hoàn thành.

## Câu hỏi: Có dùng LLM/AI code/AI agent không?

Có.

## Khối 1: Claude

**Công cụ AI:** Claude (Anthropic)

**Phiên bản / model:** Claude Opus 5.5

**Prompt đã dùng:**

```
26/12/2026: "MASTER PROMPT – WEEK 4 FINALIZATION, VERIFICATION & ORAL DEFENSE" (toàn văn lưu tại
docs/week4/Week4_Master_Prompt.md). Nội dung chính: xử lý 3 nhận xét tuần 3 của thầy (log sanitizer trùng
SHA với log test thường; log Windows tuần 3 chưa xác minh, cần export đầy đủ kèm SHA; giờ công tuần 4 phải
có mốc thời gian hoặc bằng chứng), kiểm định mã nguồn, regression, kiểm tra thực nghiệm, báo cáo tổng kết,
tài liệu vấn đáp, demo, evidence index, quality gate; không tạo dữ liệu, log, giờ công giả; không push,
không nộp bài.
```

**Nội dung AI tạo ra:**

```
Script chạy sanitizer có ghi log đầy đủ (tools/run_week4_sanitizers.sh) và lần chạy thật trên commit tuần 3
(results/week4/sanitizer/); sửa mô tả W3-03. Script thu minh chứng Windows cho từng sinh viên kèm SHA-256
(tools/collect_week4_windows_evidence.ps1), script kiểm tra log Windows (tools/verify_week4_windows_evidence.py),
sửa nhỏ tools/run_week3_windows.ps1. Hệ thống ghi giờ công theo phiên (docs/week4/Hours_Log.csv,
tools/summarize_hours.py) - không điền giờ thay sinh viên. Kiểm định mã nguồn, regression, kiểm tra lại số
liệu thực nghiệm (không đổi mã nguồn, không đổi kết quả cũ). Báo cáo tổng kết và báo cáo tuần 4 (MD, DOCX,
PDF), ma trận yêu cầu, phản hồi nhận xét của thầy, bộ câu hỏi vấn đáp (đáp án tách riêng), mô phỏng vấn đáp,
kịch bản demo, evidence index, quality gate, checklist cho Nhân và Luân, nội dung form (bản nháp) và bản
khai báo này.
```

**Phần sinh viên đã sửa / hoàn thiện:**

```
Nguyễn Trọng Nhân soạn và gửi master prompt tuần 4 (soạn cùng ChatGPT GPT-6.2).
[Điền sau khi làm: chạy script Windows (ngày giờ, commit, kết quả), ghi giờ công theo phiên, luyện vấn đáp,
đọc và xác nhận báo cáo, push GitHub.]
```

## Khối 2: ChatGPT

**Công cụ AI:** ChatGPT (OpenAI)

**Phiên bản / model:** GPT-6.2

**Prompt đã dùng:**

```
Nhóm dùng ChatGPT để phân tích nhận xét tuần 3 của thầy và soạn master prompt tuần 4 (toàn văn prompt nằm
trong lịch sử chat ChatGPT của nhóm; bản cuối lưu tại docs/week4/Week4_Master_Prompt.md).
```

**Nội dung AI tạo ra:**

```
Phân tích yêu cầu và master prompt tuần 4.
```

**Phần sinh viên đã sửa / hoàn thiện:**

```
[Nhóm điền: phần đã tự sửa trong master prompt, nếu có.]
```

Nếu tuần 4 có dùng thêm công cụ AI khác (ví dụ khi luyện vấn đáp), thêm một khối mới với tên công cụ, phiên bản, prompt, nội dung tạo ra và phần đã tự sửa.
