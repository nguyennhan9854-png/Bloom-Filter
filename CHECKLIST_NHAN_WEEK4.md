# Checklist tuần 4 – Nguyễn Trọng Nhân (25110047)

Do Claude (AI) soạn ngày 26/12/2026, cập nhật 23:20 theo minh chứng và xác nhận của nhóm. [x] = đã có minh chứng hoặc đã được Nhân xác nhận (ghi rõ loại nào).

## 1. Push nhánh week4 (khoảng 5 phút)

- [x] Đã làm: GitHub có nhánh week4 tại commit d83efa6 (minh chứng: GitHub, reflog 22:09:45 và 22:10:17).
- [ ] Lần cập nhật này: lấy bundle mới và push tiếp (xem mục 8).
- Cách đã dùng: Lấy nhánh week4 từ file bundle Claude gửi (`bloom-filter-week4.bundle`, đặt trong Downloads):

```powershell
cd "C:\Users\NHAN\Downloads\Bloom-Filter-GitHub-Week3"
git status
git fetch "C:\Users\NHAN\Downloads\bloom-filter-week4.bundle" week4:week4
git checkout week4
git log --oneline -3
git push -u origin week4
```

- Hoàn thành khi: https://github.com/nguyennhan9854-png/Bloom-Filter/tree/week4 hiện commit giống dòng đầu của `git log`.
- Không push lên main, không tạo tag week4 hay final khi chưa được thầy duyệt.

## 2. Chạy minh chứng Windows (W4-R02, khoảng 15 phút)

- [x] Đã chạy lúc 22:17:53 ngày 26/12/2026: ALL CHECKS PASSED, Claude kiểm tra lại PASS (14/14 SHA-256).
- [ ] Chưa commit thư mục minh chứng: bản cập nhật của Claude đã chứa đúng thư mục này (giống từng byte), xem mục 8.
- Lệnh chính: `powershell -NoProfile -ExecutionPolicy Bypass -File tools\collect_week4_windows_evidence.ps1 -Student nhan`
- Lưu ở: `results\week4\windows\nhan\run_<ngày>_<giờ>\` (script tự tạo), thêm 2 ảnh và SCREENSHOTS_SHA256.txt.
- Hoàn thành khi: exit code 0, commit và push thư mục đó, Claude chạy verify và báo PASS.

## 3. Ghi giờ công thật (W4-R03, sau mỗi phiên làm việc)

- [x] Tổng giờ đã xác nhận: 15 giờ (tự khai; docs/week4/Hours_Confirmation.md).
- [ ] Nên làm (không bắt buộc): tự thêm dòng W4-N-01 gợi ý trong Hours_Confirmation.md mục 3 nếu đồng ý, và từ nay ghi mỗi phiên một dòng.
- Cách ghi: Mở docs/week4/Hours_Log.csv bằng VS Code hoặc Notepad (không dùng Excel), thêm một dòng cho mỗi phiên thật: ngày, giờ bắt đầu, giờ kết thúc, phút nghỉ, việc đã làm, kết quả, minh chứng.
- Minh chứng gợi ý: thư mục run Windows (environment.txt có giờ bắt đầu và kết thúc), mã commit, ảnh chụp có đồng hồ, nhật ký luyện vấn đáp.
- Kiểm tra: `python tools/summarize_hours.py` (nếu máy có Python) hoặc gửi file CSV cho Claude kiểm tra.
- Hoàn thành khi: mọi dòng của Nhân ở trạng thái CONFIRMED và script báo 0 lỗi.
- Không ghi phiên đã qua mà không có minh chứng; không ghi thời gian AI tự chạy.

## 4. Luyện vấn đáp (khoảng 2 giờ, chia nhiều buổi)

- [x] Nhóm xác nhận đã luyện vấn đáp cùng nhau (chưa có nhật ký buổi luyện).
- [ ] Nên làm: Tự trả lời docs/week4/Oral_Defense_Nhan_Final.md không nhìn tài liệu, rồi đối chiếu Oral_Defense_Nhan_Final_Answers.md.
- [ ] Luyện chéo với Luân theo docs/week4/Mock_Oral_Defense.md; điền nhật ký buổi luyện ở cuối file.
- [ ] Đọc hiểu log sanitizer: results/week4/sanitizer/week3_baseline_sanitizer_build.txt (chỉ ra được dòng có -fsanitize, ldd và 3 canary).
- Hoàn thành khi: nhật ký có ít nhất một buổi do cả hai xác nhận.

## 5. Đọc và xác nhận báo cáo

- [x] Nhóm xác nhận đã rà soát kết quả cuối cùng.
- [ ] Đọc bản cập nhật docs/Final_Report.pdf và docs/Week4_Report.pdf; báo cho Claude chỗ nào chưa đúng với việc nhóm đã làm.
- [ ] Đọc AI_DECLARATION_WEEK4.md, điền phần "Phần sinh viên đã sửa / hoàn thiện".

## 6. Demo

- [ ] Chạy thử kịch bản docs/week4/Final_Demo_Guide.md trên máy Windows một lần.

## 7. Nộp bài (chỉ sau khi xong mục 1 đến 5)

- [ ] Claude cập nhật báo cáo, quality gate và đóng gói lại với số liệu thật.
- [ ] Điền form theo WEEK4_SUBMISSION_CONTENT.md (thay các chỗ [ĐIỀN SAU]).

## 8. Đưa bản cập nhật lên GitHub (việc còn lại chính)

Bản cập nhật có thư mục minh chứng Windows của Nhân (giống từng byte bản trên máy). Vì thư mục đó đang nằm trên máy dưới dạng file chưa commit, git sẽ không cho ghi đè. Làm theo thứ tự:

```powershell
cd "C:\Users\NHAN\Downloads\Bloom-Filter-GitHub-Week3"
Move-Item results\week4\windows\nhan\run_20261226_221753 "$HOME\Desktop\run_20261226_221753_backup"
git fetch "C:\Users\NHAN\Downloads\bloom-filter-week4.bundle" week4:week4-update
git merge --ff-only week4-update
git log --oneline -3
git push origin week4
```

Sau đó kiểm tra bản trên máy vẫn giống bản sao lưu (hai mã phải bằng nhau):

```powershell
(Get-FileHash results\week4\windows\nhan\run_20261226_221753\environment.txt).Hash
(Get-FileHash "$HOME\Desktop\run_20261226_221753_backup\environment.txt").Hash
```
