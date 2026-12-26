# Checklist tuần 4 – Phan Văn Hải Luân (25110040)

Do Claude (AI) soạn ngày 26/12/2026, cập nhật 23:20 theo xác nhận của nhóm. [x] = đã được nhóm xác nhận.

## 1. Chạy minh chứng Windows trên máy của Luân (không bắt buộc theo yêu cầu của thầy; nhóm chọn để tăng độ tin cậy, khoảng 30 phút)

- Trạng thái: không làm (tùy chọn, thầy không yêu cầu). Không có log nên báo cáo không ghi Luân đã chạy Windows.
- [ ] Chỉ làm sau khi Nhân đã push nhánh week4.
- [ ] Làm theo docs/week4/Windows_Guide_Luan.md.
- Lệnh chính: `powershell -NoProfile -ExecutionPolicy Bypass -File tools\collect_week4_windows_evidence.ps1 -Student luan`
- Lưu ở: `results\week4\windows\luan\run_<ngày>_<giờ>\`, thêm Luan_check_notes.txt (tự viết), 2 ảnh và SCREENSHOTS_SHA256.txt.
- Hoàn thành khi: exit code 0, đã gửi file zip và mã SHA cho Nhân, Claude chạy verify và báo PASS.

## 2. Tự đối chiếu số liệu (phần Testing & Analysis)

- [ ] Trong CSV của lần chạy Windows: 80 dòng, fn = 0, tự tính FPR và FNR cho dòng E07 seed 42 Mixed, so với Linux (results\week3\week3_experiment_results.csv).
- [ ] Ghi bằng lời của mình vào Luan_check_notes.txt.

## 3. Ghi giờ công thật (W4-R03, sau mỗi phiên làm việc)

- [x] Tổng giờ đã xác nhận: 15 giờ (tự khai; chưa có mốc thời gian, docs/week4/Hours_Confirmation.md).
- [ ] Từ nay: thêm một dòng cho mỗi phiên thật vào docs/week4/Hours_Log.csv (có thể gửi các dòng cho Nhân để commit): ngày, bắt đầu, kết thúc, phút nghỉ, việc làm, kết quả, minh chứng, trạng thái.
- Hoàn thành khi: mọi dòng của Luân ở trạng thái CONFIRMED và kiểm tra báo 0 lỗi.
- Không ghi phiên không có minh chứng; không ghi thời gian AI tự chạy.

## 4. Luyện vấn đáp (khoảng 2 giờ, chia nhiều buổi)

- [x] Nhóm xác nhận đã luyện vấn đáp cùng Nhân.
- [ ] Nên làm: Tự trả lời docs/week4/Oral_Defense_Luan_Final.md không nhìn tài liệu, rồi đối chiếu Oral_Defense_Luan_Final_Answers.md. Làm các bài tính tay ở mục D trên giấy.
- [ ] Luyện chéo với Nhân theo docs/week4/Mock_Oral_Defense.md; cùng điền nhật ký buổi luyện.
- [ ] Đọc hiểu results/week4/experiment_audit.txt và docs/week4/Final_Experiment_Analysis.md (đặc biệt mục 5 về hai mẫu số của Early Exit và mục 6 đính chính E07/E04).

## 5. Đọc và xác nhận

- [ ] Đọc docs/Final_Report.pdf, phần Testing, Results, Individual contributions; báo chỗ chưa đúng.
- [ ] Kiểm tra SHA-256 của 2 file bất kỳ trong docs/week4/Evidence_Index.md bằng Get-FileHash và so với bảng.
