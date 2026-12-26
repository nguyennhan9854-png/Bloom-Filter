# Kịch bản demo cuối kỳ (khoảng 8 đến 10 phút)

Do Claude (AI) soạn ngày 26/12/2026. Mọi ví dụ dưới đây đã được chạy thử bằng chương trình thật (bloom_demo, build Release trên Linux, commit tuần 4) và cho đúng kết quả ghi ở đây. Nên chạy lại một lần trên máy Windows trước buổi demo.
Không thêm GUI hay tính năng mới: console hiện tại đủ cho demo.

## 0. Chuẩn bị (trước buổi demo)

```powershell
cd "C:\Users\NHAN\Downloads\Bloom-Filter-GitHub-Week3"
git checkout week4
powershell -ExecutionPolicy Bypass -File tools\run_week3_windows.ps1
```

Script trên build vào build-week3-windows\. Mở console bằng: `build-week3-windows\bloom_demo.exe`.

## 1. Giới thiệu bài toán (Nhân, 1 phút)

- Bài toán: kiểm tra "x có trong tập không" khi tập rất lớn, chấp nhận sai một phía.
- Bloom filter: m bit, k vị trí mỗi phần tử, trả lời "chắc chắn không có" hoặc "có thể có".

## 2. Cấu hình và chèn (Nhân, 2 phút)

Nhập lần lượt trong console:
- `1` (Configure), m = `10`, k = `3`, strategy = `3` (Toy, để tính tay được).
- `2`, `cat`: "New bits set: 3 of 3 positions", Set bits 3/10.
- `2`, `dog`: "New bits set: 2 of 3 positions" (một vị trí trùng với cat), Set bits 5/10.

## 3. Truy vấn, early exit, false positive (Nhân, 2 phút)

- `3`, `cat`: Probed bits [1, 1, 1], 3/3 probe, POSSIBLY PRESENT (đúng là member).
- `3`, `bird`: Probed bits [1, 0, -], dừng ở probe 2 (early exit), DEFINITELY NOT PRESENT.
- `3`, `sun`: Probed bits [1, 1, 1], POSSIBLY PRESENT nhưng "sun" chưa từng chèn: đây là false positive thật (cùng ví dụ với ảnh minh chứng tuần 1 05_False_Positive_Sun.png).
- `4`: xem mảng bit.

## 4. Hand trace (Luân, 1 phút)

- `6`: chương trình in Hand-Trace A đến E. Luân giải thích một bước của Part E (bài tính tay của Luân tuần 2) và so với kết quả in ra.

## 5. Reset (Nhân, 30 giây)

- `7`, `y`: mọi bit về 0, m, k và chiến lược giữ nguyên.

## 6. Thực nghiệm và kết quả (Luân, 2 phút)

- Không chạy lại toàn bộ 80 lần trong buổi demo (mất vài phút). Mở file kết quả đã xác minh: results\week3\week3_experiment_results.txt và biểu đồ docs\week3\charts\01_week3_fpr_vs_theory.png, 03_week3_hash_comparison.png.
- Nếu muốn chạy trực tiếp một cấu hình: `9` (Experiment Lab), `1`, chọn E07, Mixed, dữ liệu `2` (danh sách từ thật), Enter cho các câu còn lại. Kết quả seed 42: FPR 0,720% (360 FP). Làm lại với Standard: 2,234%.
- Giải thích: Mixed khớp lý thuyết 8/8 cấu hình, Standard với m chẵn bị parity effect; E07 tuần 3: 2,1636% xuống 0,7900%.
- Dữ liệu thật: words_alpha.txt (dwyl/english-words, commit cố định, SHA-256), tải bằng tools/get_real_dataset.py.

## 7. Minh chứng kiểm thử (Luân, 1 phút)

- 81/81 test PASS (results\week4\regression\tests_release.txt).
- Sanitizer thật (results\week4\sanitizer\): canary bị phát hiện, 81/81, 0 lỗi.
- Log Windows của nhóm (results\week4\windows\...), sau khi đã chạy.

## 8. Kết luận (cả hai, 30 giây)

- Bloom filter hoạt động đúng, FN = 0, FPR đo khớp lý thuyết với Mixed.
- Hạn chế: double hashing không cho k hàm băm độc lập; mới thử 2 bộ dữ liệu.
- Công việc của AI và của sinh viên được khai báo trong docs/AI_Usage_Log.md.

## Phương án dự phòng

- Build lỗi: dùng lệnh trong README (cmake hoặc g++ trực tiếp); nếu vẫn lỗi, mở các log đã xác minh trong results\ và nói rõ là chương trình không chạy được trên máy lúc đó.
- Không tải được danh sách từ (không có mạng): bỏ phần chạy trực tiếp ở mục 6, chỉ mở file kết quả đã lưu; tests T77-T79 sẽ báo cần tải file, đó là hành vi đúng.
- Không bao giờ nói kết quả đã chạy nếu chưa chạy; nói "đây là kết quả đã lưu ngày ..." và chỉ đường dẫn file.
