# Checklist tuần 4 – Nguyễn Trọng Nhân (25110047), Core Algorithm Developer

Do Claude (AI) soạn, cập nhật ngày 27/12/2026 theo minh chứng và xác nhận của Nhân. Mỗi mục [x] ghi rõ là "có minh chứng" hay "Nhân xác nhận".

## 1. Việc đã xong

- [x] Push nhánh week4 lần đầu (có minh chứng: GitHub week4 = d83efa6; reflog 22:09:45 và 22:10:17 ngày 26/12).
- [x] Chạy minh chứng Windows lúc 22:17:53 ngày 26/12 (có minh chứng: ALL CHECKS PASSED, Claude kiểm tra 14/14 SHA-256).
- [x] Kiểm tra 81 test, kết quả thực nghiệm, đối chiếu Windows và Linux, log và SHA-256 (Nhân xác nhận).
- [x] Nghiên cứu thuật toán, mã nguồn, m, n, k, double hashing, early exit, chiến lược băm (Nhân xác nhận).
- [x] Luyện vấn đáp cùng Luân (Nhân và nhóm xác nhận; không lưu ngày giờ, số vòng, điểm).
- [x] Rà soát báo cáo tuần 4, báo cáo tổng kết và sản phẩm cuối (Nhân xác nhận).
- [x] Tổng giờ công: 15 giờ (tự khai; khoảng 10 phút có mốc thời gian).

## 2. Việc còn phải làm trước khi nộp

- [ ] Đưa bản cập nhật lên GitHub (mục 3). Đây là việc kỹ thuật duy nhất còn lại.
- [ ] Đọc lại docs/Week4_Report.pdf, docs/Final_Report.pdf, docs/week4/Individual_Contribution_Nhan.md. Nếu có chỗ không đúng với việc mình đã làm, báo Claude sửa trước khi nộp.
- [ ] Cùng Luân quyết định cách trình bày giới hạn giờ công với thầy (đã viết sẵn trung thực trong WEEK4_SUBMISSION_CONTENT.md, mục 1 và 6).
- [ ] Tự nộp lên hệ thống của trường: dán nội dung WEEK4_SUBMISSION_CONTENT.md, đính kèm docs/Final_Report.pdf và docs/Week4_Report.pdf, khai báo AI theo AI_DECLARATION_WEEK4.md.
- [ ] Không bắt buộc: tự thêm dòng W4-N-01 (docs/week4/Hours_Confirmation.md, mục 3) vào Hours_Log.csv nếu thấy đúng.
- [ ] Nên làm trước buổi vấn đáp: tự trả lời docs/week4/Oral_Defense_Nhan_Final.md không nhìn tài liệu rồi đối chiếu đáp án.
- [ ] Từ nay: mỗi phiên làm việc ghi một dòng vào docs/week4/Hours_Log.csv (giờ bắt đầu, kết thúc, minh chứng).

## 3. Đưa bản cập nhật lên GitHub

File bundle mới: `C:\Users\NHAN\Downloads\bloom-filter-week4.bundle` (Claude đã ghi đè bản cũ; commit HEAD và SHA-256 có trong tin nhắn bàn giao).
Thư mục minh chứng Windows trên máy đang là file chưa commit, còn bản cập nhật đã có đúng thư mục đó (giống từng byte). Vì vậy phải chuyển thư mục ra ngoài trước, nếu không git sẽ báo lỗi.

```powershell
cd "C:\Users\NHAN\Downloads\Bloom-Filter-GitHub-Week3"
git status
Move-Item results\week4\windows\nhan\run_20261226_221753 "$HOME\Desktop\run_20261226_221753_backup"
git fetch "C:\Users\NHAN\Downloads\bloom-filter-week4.bundle" week4:week4-update
git merge --ff-only week4-update
git log --oneline -3
git push origin week4
```

Kiểm tra:

```powershell
git rev-parse HEAD
git ls-remote origin week4
(Get-FileHash results\week4\windows\nhan\run_20261226_221753\environment.txt).Hash
(Get-FileHash "$HOME\Desktop\run_20261226_221753_backup\environment.txt").Hash
```

- Hai dòng đầu phải ra cùng một mã commit (bằng commit trong tin nhắn bàn giao).
- Hai dòng cuối phải ra cùng một mã. Nếu bằng nhau thì có thể xóa bản sao lưu trên Desktop; nếu khác, giữ lại và báo Claude.
- Không dùng force push. Không push lên main. Không tạo tag week4 hay final khi thầy chưa duyệt.
