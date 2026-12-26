# Hướng dẫn chạy Windows tuần 4 – Nguyễn Trọng Nhân (25110047)

Mục đích: đáp ứng yêu cầu W4-R02 của thầy ("Log chạy trên Windows tuần 3 ... tuần 4 em chụp lại hoặc export log đầy đủ kèm SHA").
Script do Claude (AI) viết. Việc chạy trên máy Windows là việc Nhân trực tiếp làm.
Thời gian dự kiến: khoảng 10 đến 15 phút.

## Bước 0. Ghi giờ bắt đầu

Ghi lại giờ bắt đầu vào docs/week4/Hours_Log.csv (xem docs/week4/Hours_Log_Nhan.md). Script cũng tự ghi giờ bắt đầu và kết thúc của lần chạy.

## Bước 1. Mở PowerShell tại thư mục dự án

Mở Windows PowerShell (không cần quyền Administrator), dán từng dòng:

```powershell
cd "C:\Users\NHAN\Downloads\Bloom-Filter-GitHub-Week3"
git --version
git status
```

Nếu `git status` báo có file thay đổi mà bạn không muốn giữ, dừng lại và hỏi trước khi làm tiếp.

## Bước 2. Lấy nhánh week4

Cách A, khi Claude gửi file `bloom-filter-week4.bundle` (đặt trong Downloads):

```powershell
git fetch "C:\Users\NHAN\Downloads\bloom-filter-week4.bundle" week4:week4
git checkout week4
git log --oneline -3
```

Cách B, khi nhánh week4 đã có trên GitHub:

```powershell
git fetch origin
git checkout week4
git pull
```

Dòng đầu của `git log --oneline -3` là commit sẽ được kiểm tra. Ghi lại mã commit này.

## Bước 3. Kiểm tra trình biên dịch MSYS2 UCRT64

```powershell
g++ --version
```

Nếu báo không tìm thấy g++: script sẽ tự thêm `C:\msys64\ucrt64\bin` vào PATH cho cửa sổ này. Nếu MSYS2 cài ở chỗ khác, chạy trước:

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
```

## Bước 4. Chạy script thu thập minh chứng

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\collect_week4_windows_evidence.ps1 -Student nhan
echo "Exit code: $LASTEXITCODE"
```

Script sẽ:
- tải danh sách từ (nếu máy chưa có) và kiểm tra SHA-256;
- build, chạy 81 test, chạy 80 thực nghiệm tuần 3;
- so sánh với kết quả Linux trong results\week3;
- lưu tất cả vào `results\week4\windows\nhan\run_<ngày>_<giờ>\` kèm `SHA256SUMS.txt`.

Kết quả đúng: dòng cuối là `RESULT: ALL CHECKS PASSED (exit code 0)` và `Exit code: 0`.
Nếu báo FAILED, vẫn giữ nguyên thư mục và gửi cho Claude. Không sửa, không xóa file trong thư mục đó.

## Bước 5. Chụp màn hình

Chụp 2 ảnh, lưu vào cùng thư mục run vừa tạo:
- `01_ket_qua_script.png`: cửa sổ PowerShell có dòng RESULT và `Exit code: 0`.
- `02_thu_muc_minh_chung.png`: File Explorer mở thư mục run, thấy các file environment.txt, console_output.txt, exit_code.txt, SHA256SUMS.txt, week3_run.

Ảnh chụp sau khi script đã tính SHA, nên cần bổ sung SHA của ảnh. Chạy (thay `run_...` bằng tên thư mục thật):

```powershell
$Run = (Get-ChildItem results\week4\windows\nhan -Directory | Sort-Object Name | Select-Object -Last 1).FullName
Get-ChildItem $Run -Filter *.png | ForEach-Object { (Get-FileHash -Algorithm SHA256 $_.FullName).Hash.ToLower() + "  " + $_.Name } | Out-File -Encoding ascii (Join-Path $Run "SCREENSHOTS_SHA256.txt")
Get-Content (Join-Path $Run "SCREENSHOTS_SHA256.txt")
```

## Bước 6. Commit và push

```powershell
git add results/week4/windows/nhan
git commit -m "Week 4: Windows evidence run by Nhan"
git push -u origin week4
```

Nếu Luân gửi thư mục của Luân (file zip), giải nén vào `results\week4\windows\luan\` rồi:

```powershell
git add results/week4/windows/luan
git commit -m "Week 4: Windows evidence run by Luan"
git push
```

## Bước 7. Báo lại cho Claude

Gửi: mã commit ở Bước 2, dòng RESULT, và (nếu được) cả thư mục run nén zip. Claude sẽ chạy `python tools/verify_week4_windows_evidence.py <thư mục run>` để kiểm tra lại SHA và đối chiếu với Linux.

## Tiêu chí hoàn thành

- Có thư mục `results\week4\windows\nhan\run_...\` với đủ: environment.txt, console_output.txt, exit_code.txt, week3_run\, SHA256SUMS.txt, 2 ảnh và SCREENSHOTS_SHA256.txt.
- exit_code.txt ghi 0.
- Claude kiểm tra lại và báo PASS.
- Giờ bắt đầu và kết thúc được ghi vào Hours_Log.csv.
