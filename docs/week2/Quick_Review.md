# Ôn nhanh tuần 2 (cả nhóm, 5 phút trước khi gặp thầy)

Do Claude (AI) soạn ngày 2026-12-15. Mọi con số lấy từ `results/week2/`.

## Công thức

- Thêm: bật k bit tại (Start + i x Step) mod m, Start = h1 mod m, Step = h2 mod m (0 thành 1).
- Hỏi: gặp bit 0 thì dừng ngay, trả "chắc chắn không có" (Early Exit); đủ k bit 1 thì trả "có thể có".
- FPR lý thuyết ~= (1 - e^(-kn/m))^k. k_opt = (m/n) ln 2. Fill kỳ vọng = 1 - e^(-kn/m).
- FPR đo = FP / (FP + TN). FNR = FN / (FN + TP). Accuracy = (TP + TN) / tổng.
- Số lần kiểm tra trung bình cho phần tử ngoài tập ~= (1 - f^k) / (1 - f).

## Ba hàm băm

- Standard = FNV-1a (XOR rồi nhân) + DJB2 (x 33 + byte). Mặc định.
- Mixed = fmix64 áp lên cả hai. Phá liên hệ parity.
- Toy = tổng ASCII, 1 + chữ đầu mod 7. Chỉ để tính tay.

## Kết quả cần nhớ (n = 50.000, 5 seed)

- Mixed khớp lý thuyết ở 8/8 cấu hình (lệch tối đa 0,048 điểm phần trăm).
- Standard với m chẵn: cao gấp 1,2 đến 4,1 lần khi k > 1. E07: 2,132% so với 0,819%.
- Lý do: bit thấp của FNV-1a và DJB2 luôn bằng nhau, nên 71,5% vị trí rơi vào bit chẵn. m nguyên tố 500.009 sửa được: 0,812%.
- FPR thấp nhất tại k = 7 (0,84%), gần k_opt = 6,93.
- m tăng 4 lần (250k lên 1000k, k = 3): FPR từ 9,21% xuống 0,28%.
- FN = 0 trong cả 80 lần chạy. 69/69 test PASS.
- Early Exit: phần tử ngoài tập chỉ tốn khoảng 2 lần kiểm tra ở E07 thay vì 7.
- Bộ nhớ: 500.000 bit = 62.500 byte (thực tế 62.504).

## Câu dễ bị bắt lỗi

- "Bloom filter có false negative không?" Không, khi dùng đúng (không xóa, không đổi hash).
- "Double hashing có độc lập không?" Không. Chỉ là đủ tốt khi hai hash không liên hệ.
- "Mixed tốt hơn m nguyên tố?" Không kết luận được, hai kết quả chồng nhau.
- "Lệch 1,3% hay 1,3 điểm phần trăm?" 1,3 **điểm phần trăm**.
- "Code ai viết?" AI viết; hai em chịu trách nhiệm hiểu, kiểm tra, chạy và giải thích. Ghi trong AI_Usage_Log và AI_DECLARATION_WEEK2.
