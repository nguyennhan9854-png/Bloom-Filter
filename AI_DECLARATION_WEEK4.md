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
26/12/2026 (23:16): "HOÀN THIỆN VÀ KIỂM ĐỊNH CUỐI CÙNG DỰ ÁN BLOOM FILTER – TUẦN 4" (lưu tại
docs/week4/Week4_Completion_Prompt.md): xác nhận của Nhân và Luân, tích hợp và kiểm tra log Windows của Nhân,
cập nhật giờ công 15 + 15 giờ kèm giới hạn minh chứng, cập nhật tài liệu và đóng gói.
27/12/2026 (00:02): "CHỈ THỊ HOÀN THIỆN TOÀN BỘ HỒ SƠ CUỐI KỲ – BLOOM FILTER WEEK 4" (lưu tại
docs/week4/Week4_Final_Completion_Prompt.md): xác nhận bổ sung của Nhân, hồ sơ đóng góp từng người, kiểm định
lần cuối, đồng bộ tài liệu và đóng gói.
27/12/2026 (01:15): "BLOOM FILTER WEEK 4 — FINAL COMPLETION & SUBMISSION" (lưu tại
docs/week4/Week4_Submission_Prompt.md): sửa trạng thái lỗi thời sau khi Nhân push, bổ sung mốc merge, kiểm tra
kỹ thuật lần cuối, build lại báo cáo và đóng gói.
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
khai báo này. Sau đó: kiểm tra lại SHA-256 và nội dung log Windows của Nhân, đưa vào repository nguyên vẹn, sửa lỗi
trình bày trong script thu minh chứng, tìm mốc thời gian có thật (reflog git, log Windows) cho giờ công, cập nhật
tài liệu và đóng gói lại.
```

**Phần sinh viên đã sửa / hoàn thiện:**

```
Nguyễn Trọng Nhân soạn và gửi master prompt tuần 4 (soạn cùng ChatGPT GPT-6.2).
Theo xác nhận ngày 26/12/2026:
- Nhân push nhánh week4 lên GitHub; chạy script thu minh chứng Windows trên máy cá nhân lúc 22:17:53
  (commit d83efa6, ALL CHECKS PASSED, Claude đã kiểm tra lại SHA-256); tự kiểm tra log và SHA-256; cùng Luân rà
  soát mã nguồn, thuật toán, chiến lược băm và kết quả; luyện vấn đáp cùng Luân. Tổng 15 giờ (tự khai).
- Luân cùng Nhân rà soát thuật toán, mã nguồn, dữ liệu, phương pháp và kết quả, phân tích minh chứng, kiểm tra
  nội dung trước khi nộp, luyện vấn đáp. Tổng 15 giờ (tự khai).
Xác nhận bổ sung ngày 27/12/2026: cả hai đã hoàn thành công việc được phân công; Nhân nghiên cứu thuật toán, mã nguồn,
double hashing, early exit, chiến lược băm và kiểm tra test, thực nghiệm, đối chiếu Windows và Linux; Luân nghiên cứu
phương pháp kiểm thử, dataset, TP, TN, FP, FN, FPR, FNR, Standard và Mixed; cả hai rà soát báo cáo và luyện vấn đáp
cùng nhau (chi tiết: docs/week4/Individual_Contribution_Nhan.md và Individual_Contribution_Luan.md).
Hai bạn không tự viết mã nguồn hay tài liệu tuần 4; các phần này do AI tạo.
```

## Khối 2: ChatGPT

**Công cụ AI:** ChatGPT (OpenAI)

**Phiên bản / model:** GPT-6.2

**Prompt đã dùng:**

```
Nhóm dùng ChatGPT để phân tích nhận xét tuần 3 của thầy, soạn master prompt tuần 4 và prompt hoàn thiện cuối
cùng (toàn văn prompt nằm trong lịch sử chat ChatGPT của nhóm; master prompt lưu tại
docs/week4/Week4_Master_Prompt.md, prompt hoàn thiện lưu tại docs/week4/Week4_Completion_Prompt.md).
```

**Nội dung AI tạo ra:**

```
Phân tích yêu cầu, master prompt tuần 4 và prompt hoàn thiện cuối cùng.
```

**Phần sinh viên đã sửa / hoàn thiện:**

```
Nhóm chưa nêu riêng phần đã tự sửa trong các prompt. Phần xác nhận trong prompt (công việc đã làm, giờ công,
giới hạn minh chứng) là thông tin do Nhân và Luân cung cấp. Nếu có phần tự sửa khác, nhóm bổ sung vào đây
trước khi nộp.
```

Nếu tuần 4 có dùng thêm công cụ AI khác (ví dụ khi luyện vấn đáp), thêm một khối mới với tên công cụ, phiên bản, prompt, nội dung tạo ra và phần đã tự sửa.
