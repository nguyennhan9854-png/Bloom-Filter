# Hướng dẫn chạy Windows tuần 4 – Phan Văn Hải Luân (25110040)

Mục đích: lần chạy thứ hai, độc lập với Nhân, để tăng độ tin cậy cho minh chứng W4-R02. Thầy không yêu cầu bắt buộc chạy trên hai máy; đây là lựa chọn của nhóm.
Script do Claude (AI) viết. Việc chạy, kiểm tra và đối chiếu là việc Luân trực tiếp làm.
Thời gian dự kiến: khoảng 20 đến 30 phút (gồm phần đối chiếu số liệu).

## Bước 0. Ghi giờ bắt đầu

Ghi giờ bắt đầu vào bảng giờ của Luân (docs/week4/Hours_Log_Luan.md hướng dẫn cách ghi).

## Bước 1. Lấy dự án về máy (chỉ làm sau khi Nhân đã push nhánh week4)

Mở Windows PowerShell, dán từng dòng:

```powershell
cd $HOME\Documents
git clone -b week4 https://github.com/nguyennhan9854-png/Bloom-Filter.git Bloom-Filter-Week4
cd Bloom-Filter-Week4
git log --oneline -3
g++ --version
```

Nếu đã clone trước đó: `cd $HOME\Documents\Bloom-Filter-Week4` rồi `git pull`.
Nếu `g++` không có: `$env:Path = "C:\msys64\ucrt64\bin;$env:Path"` (đổi đường dẫn nếu MSYS2 cài chỗ khác).

## Bước 2. Chạy script

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools\collect_week4_windows_evidence.ps1 -Student luan
echo "Exit code: $LASTEXITCODE"
```

Kết quả đúng: `RESULT: ALL CHECKS PASSED (exit code 0)`. Thư mục minh chứng: `results\week4\windows\luan\run_<ngày>_<giờ>\`.

## Bước 3. Tự đối chiếu số liệu (phần Testing & Analysis)

Mở file `results\week4\windows\luan\run_...\week3_run\week3_experiment_results.csv` bằng Excel và tự kiểm tra:
- Có 80 dòng dữ liệu (không tính dòng tiêu đề).
- Cột fn đều bằng 0.
- Chọn dòng E07, seed 42, Mixed: tp + fn = 50000, tn + fp = 50000. Tự tính FPR = fp / (fp + tn) và so với cột fpr.
- Cùng dòng đó: FNR = fn / (fn + tp) = 0.
- So với cùng dòng trong `results\week3\week3_experiment_results.csv` (kết quả Linux): tp, tn, fp, fn, set_bits phải giống nhau. Cột thời gian được phép khác.

Ghi kết quả tự kiểm tra vào file `results\week4\windows\luan\run_...\Luan_check_notes.txt` bằng lời của bạn (ví dụ: "E07 seed 42 Mixed: fp = 360, tn = 49640, FPR = 0.72%, giống Linux"). Đây là ghi chú của chính Luân; Claude không viết hộ.

Kiểm tra SHA-256 của một file bất kỳ và so với SHA256SUMS.txt:

```powershell
$Run = (Get-ChildItem results\week4\windows\luan -Directory | Sort-Object Name | Select-Object -Last 1).FullName
(Get-FileHash -Algorithm SHA256 (Join-Path $Run "environment.txt")).Hash.ToLower()
Select-String -Path (Join-Path $Run "SHA256SUMS.txt") -Pattern "environment.txt"
```

Hai giá trị phải giống nhau.

## Bước 4. Chụp màn hình và tính SHA ảnh

Lưu vào thư mục run: `01_ket_qua_script.png` (dòng RESULT và Exit code) và `02_doi_chieu_csv.png` (Excel mở dòng E07 seed 42). Sau đó:

```powershell
Get-ChildItem $Run -Filter *.png | ForEach-Object { (Get-FileHash -Algorithm SHA256 $_.FullName).Hash.ToLower() + "  " + $_.Name } | Out-File -Encoding ascii (Join-Path $Run "SCREENSHOTS_SHA256.txt")
```

Ghi chú: Luan_check_notes.txt được viết sau khi script tính SHA nên không nằm trong SHA256SUMS.txt; nhóm có thể tính SHA riêng cho nó bằng lệnh Get-FileHash như trên.

## Bước 5. Gửi minh chứng cho Nhân

```powershell
Compress-Archive -Path $Run -DestinationPath "$HOME\Desktop\Luan_week4_windows_evidence.zip" -Force
(Get-FileHash -Algorithm SHA256 "$HOME\Desktop\Luan_week4_windows_evidence.zip").Hash.ToLower()
```

Gửi file zip và mã SHA vừa in cho Nhân. Nhân giải nén vào `results\week4\windows\luan\` (giữ nguyên tên thư mục run) và commit.

## Tiêu chí hoàn thành

- Có thư mục `results\week4\windows\luan\run_...\` với đủ file và SHA256SUMS.txt, exit code 0.
- Có Luan_check_notes.txt do Luân tự viết.
- Claude kiểm tra lại bằng tools/verify_week4_windows_evidence.py và báo PASS.
- Giờ làm được ghi vào bảng giờ của Luân.
