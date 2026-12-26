# Đáp án tham khảo – vấn đáp cuối kỳ của Nhân

Do Claude (AI) soạn ngày 26/12/2026, bám theo mã nguồn ở commit 8cde18d (mã không đổi trong tuần 4). Đây là đáp án tham khảo của AI, không phải câu trả lời của Nhân. Khi vấn đáp, hãy nói bằng lời của mình.

## A. Cơ bản

1. Bloom filter là cấu trúc dữ liệu xác suất trả lời câu hỏi "phần tử x có trong tập không?". Câu trả lời là "chắc chắn không có" hoặc "có thể có". "Approximate membership" là kiểm tra thành viên gần đúng: cho phép sai một phía (false positive), không sai phía còn lại.
2. Bảng băm phải lưu chính các chuỗi (với 50.000 từ trung bình 9,44 ký tự là vài trăm KB, cộng chi phí con trỏ và bucket). Bloom filter chỉ lưu m bit, ví dụ 500.000 bit = 62.500 byte, không phụ thuộc độ dài chuỗi.
3. Các bit của một từ chưa chèn có thể đều đã bị bật bởi các từ khác. Ví dụ Toy, m = 10, k = 3: "cat" bật 2, 4, 6. Nếu một từ khác cũng rơi vào đúng 2, 4, 6 thì sẽ được trả lời "có thể có" dù chưa chèn.
4. Add bật k bit của phần tử; không thao tác nào tắt bit (trừ Clear). Khi truy vấn chính phần tử đó, cùng hàm băm cho cùng k vị trí, các bit đó vẫn là 1. Mất tính chất nếu: đổi hàm băm hoặc m sau khi chèn, xóa bit, hoặc truy vấn làm thay đổi filter.
5. m = số bit, n = số phần tử đã chèn, k = số vị trí mỗi phần tử. Tăng m: FPR giảm. Tăng n: FPR tăng. Tăng k: lúc đầu giảm, qua k_opt ≈ (m/n) ln 2 thì tăng lại.
6. std::vector<bool>, khoảng m/8 byte: 62.500 byte cho m = 500.000 (trên Linux cấp phát thực tế 62.504 byte).

## B. Mã nguồn lõi

7. Add gọi Makeprobesequence (băm 1 lần, lấy Start và Step), rồi lặp k lần: nếu bit tại Index là 0 thì bật và tăng Setbitcount; Index = (Index + Step) % m. Cuối cùng tăng Insertcount. Setbitcount chỉ đếm bit mới bật để fill ratio = Setbitcount / m đúng (một bit có thể bị nhiều phần tử dùng chung).
8. Inspectquery trả về QueryResult (Checkedbits, Possiblypresent) để hiển thị Query Trace và đếm probe; Mightcontain chỉ trả về bool, gọi Inspectquery. Cả hai là const vì truy vấn không được thay đổi filter (test T09, T49).
9. Clear đặt toàn bộ bit về 0, Setbitcount = 0, Insertcount = 0; giữ m, k và chiến lược băm (T26, T55).
10. m = 0, k = 0, m > SIZE_MAX/2, hàm băm null đều ném std::invalid_argument. Kiểm tra trước khi Bits.assign để không cấp phát bộ nhớ khổng lồ khi tham số sai.
11. Index và Step đều < m, nên Index + Step < 2m. Nếu m <= SIZE_MAX/2 thì 2m không tràn size_t.

## C. Hàm băm và double hashing

12. Bắt đầu với offset basis 14695981039346656037; với mỗi byte: Hash ^= byte, rồi Hash *= 1099511628211 (tràn mod 2^64 là chủ ý). XOR trước, nhân sau là đặc điểm của FNV-1a.
13. Bắt đầu 5381; mỗi byte: Hash = Hash * 33 + byte.
14. Mixed = Mix64(FNV-1a) và Mix64(DJB2). Mix64 là bước fmix64 của MurmurHash3: XOR với chính nó dịch phải 33, nhân hằng số lẻ 0xff51afd7ed558ccd, lặp lại với 0xc4ceb9fe1a85ec53, rồi XOR dịch 33. Mỗi bit đầu ra phụ thuộc vào gần như mọi bit đầu vào.
15. Toy: h1 = tổng mã ASCII, h2 = 1 + (mã ký tự đầu mod 7). Dễ tính tay cho hand trace, nhưng phân bố rất kém (các hoán vị chữ cái có cùng h1), nên không dùng cho thực nghiệm.
16. Start = h1 mod m, Step = h2 mod m (0 thì đổi thành 1), vị trí i = (Start + i·Step) mod m. Cộng dồn để không bao giờ tạo tích i·Step có thể tràn, và mỗi bước chỉ một phép cộng và một phép mod.
17. Step = 0 làm cả k vị trí trùng Start, filter thực chất chỉ dùng 1 bit. Chương trình đổi Step = 1 (T18, T57). Hệ quả: vị trí khi đó khác công thức (h1 + i·h2) mod m thuần túy; tài liệu có ghi rõ.
18. Collision: hai chuỗi khác nhau cho cùng giá trị băm hoặc cùng vị trí bit. Càng nhiều trùng vị trí, các bit 1 càng dồn, FPR càng tăng.
19. Parity effect: với Standard và m chẵn, Start và Step luôn cùng tính chẵn lẻ, nên vị trí dồn về chỉ số chẵn. Chứng minh: FNV-1a: XOR với byte đổi bit thấp nhất theo bit thấp nhất của byte; nhân với số lẻ giữ nguyên bit thấp nhất. DJB2: nhân 33 (lẻ) giữ bit thấp nhất, cộng byte đổi bit thấp nhất theo bit thấp nhất của byte. Cả hai bắt đầu từ số lẻ (offset basis và 5381 đều lẻ) và mỗi bước đổi bit thấp nhất giống nhau, nên bit thấp nhất của hai hash luôn bằng nhau (test T40).
20. m chẵn: h mod m giữ bit thấp nhất của h, nên Start và Step cùng chẵn hoặc cùng lẻ. Cùng chẵn: mọi vị trí chẵn. Cùng lẻ: lẻ, chẵn, lẻ... Kết quả: 71,4% vị trí rơi vào ô chẵn ở k = 7 (tuần 3), FPR 2,164% so với lý thuyết 0,819%. m nguyên tố: h mod m không còn giữ bit thấp nhất. Mixed: fmix64 xáo trộn bit nên mất liên kết.
21. Không. Cả k vị trí sinh từ 2 hash gốc, nên chúng phụ thuộc nhau. Mixed hay m nguyên tố chỉ bỏ được liên kết chẵn lẻ đã quan sát.

## D. Early exit và độ phức tạp

22. Truy vấn dừng ngay ở bit 0 đầu tiên vì đã chắc chắn "không có". Member có cả k bit là 1 nên không bao giờ gặp bit 0, phải đọc đủ k bit.
23. Add O(L + k); truy vấn tốt nhất O(L + 1) (bit đầu tiên là 0), xấu nhất O(L + k). L là độ dài chuỗi: băm FNV-1a và DJB2 phải đọc từng ký tự, nên chi phí O(L) luôn có, early exit không bỏ được.
24. O(m) bit là riêng mảng bit của filter. Chương trình còn giữ danh sách từ (O(tổng ký tự)), unordered_set khi loại trùng, các dòng CSV.

## E. Chiến lược mặc định và dữ liệu thật

25. Mixed khớp lý thuyết (lý thuyết nằm trong khoảng tin cậy 95%) ở 8/8 cấu hình trên cả dữ liệu ngẫu nhiên và dữ liệu thật; Standard chỉ 1/8 (k = 1). E07 tuần 3: Standard 2,1636%, Mixed 0,7900%, lý thuyết ≈ 0,819%, giảm khoảng 63,49%. Thời gian gần như bằng nhau. Mixed đúng cả với m chẵn lẫn m nguyên tố đã thử.
26. Không khẳng định được. Kết quả chỉ cho thấy Mixed phù hợp hơn trong 8 cấu hình và 2 bộ dữ liệu đã thử, và bỏ được tương quan chẵn lẻ. Với m nguyên tố, Standard cũng gần lý thuyết (0,818%).
27. Normalizeword: bỏ CR, cắt khoảng trắng và tab, đổi A-Z thành a-z. Isvalidword: chỉ nhận 1 đến 64 chữ a-z. Loadwordlist: đọc từng dòng, chuẩn hóa, bỏ dòng trống, dòng sai, từ trùng; đếm thống kê; lỗi mở file ném runtime_error, không có từ hợp lệ ném invalid_argument. Splitwords: trộn bản sao bằng Fisher-Yates với mt19937_64(seed), lấy n từ đầu làm member, n từ tiếp làm non-member.
28. Nhị phân để Windows không tự đổi CRLF, Windows và Linux đọc cùng byte. File không lưu trong repo vì README gốc ghi quyền tác giả vẫn thuộc Infochimps, quyền phân phối lại chưa rõ; script tools/get_real_dataset.py tải đúng commit và kiểm tra SHA-256.
29. Đọc file (Loadwordlist) → kiểm tra đủ 100.000 từ → tạo thư mục kết quả → với 5 seed: Splitwords → với 8 cấu hình × 2 chiến lược: Runexperiment (chèn, truy vấn, đếm TP/TN/FP/FN, probe, thời gian) → so sánh m chẵn/m nguyên tố → benchmark → ghi CSV → đọc lại CSV và tự kiểm tra (FN = 0, các tổng, số dòng). Exit 0: mọi kiểm tra đạt; 1: một kiểm tra sai; 2: đầu vào sai (file, thư mục, quá ít từ); 3: lỗi khác.
30. Menu 9 hỏi nguồn dữ liệu; chọn [2] thì hỏi đường dẫn (Enter = data/real/words_alpha.txt), đọc file, in thống kê, chia theo seed rồi chạy một cấu hình. Nếu file quá ít từ: in "Error: the file has ... distinct words, but ... are needed" và quay về menu, không crash.

## F. Sanitizer và minh chứng

31. ASan: tràn bộ đệm heap/stack, dùng vùng nhớ đã giải phóng. UBSan: hành vi không xác định như tràn số nguyên có dấu, dịch bit sai, truy cập sai kiểu. LSan: rò rỉ bộ nhớ khi chương trình kết thúc.
32. -fsanitize=address,undefined (thêm -fno-sanitize-recover=undefined để dừng ở lỗi UB đầu tiên, -fno-omit-frame-pointer và -g để stack trace rõ). Compile để chèn mã kiểm tra; link để nối thư viện runtime libasan và libubsan. Thiếu ở bước link thì không chạy được hoặc không có runtime.
33. Vì file cũ chỉ lưu stdout. Khi sanitizer không phát hiện lỗi, nó không in gì thêm, nên stdout giống hệt bản build thường, và SHA-256 trùng (4dbd8f9d...).
34. Log tuần 4 có: lệnh build đầy đủ với -fsanitize ở 11/11 lệnh compile và ở các lệnh link; ldd cho thấy chương trình nạp libasan.so.8 và libubsan.so.1; ba chương trình canary cố ý có lỗi đều bị báo lỗi (heap-buffer-overflow, signed integer overflow, memory leak); stdout, stderr, exit code từng bước.
35. Dấu vân tay của file: đổi 1 byte thì SHA-256 đổi. Dùng để chứng minh minh chứng không bị sửa, dữ liệu tải về đúng phiên bản, log Windows gửi về còn nguyên.
36. git clone; python tools/get_real_dataset.py; cmake -S . -B build -DCMAKE_BUILD_TYPE=Release; cmake --build build; build/bloom_tests; build/bloom_week3 data/real/words_alpha.txt results/week3; python tools/week3_independent_check.py. Hoặc tools/run_week4_regression.sh.

## G. Tình huống và phản biện

37. Các phần tử đã chèn sẽ được băm ra vị trí khác, có thể gặp bit 0, nên trả lời "không có" sai: xuất hiện false negative. Phải xây lại filter khi đổi hàm băm.
38. Không. 0,790% vẫn có lý thuyết 0,819% nằm trong khoảng tin cậy [0,756%; 0,825%]. Số đo dao động ngẫu nhiên quanh lý thuyết; công thức là xấp xỉ.
39. Sai. E07 thấp nhất trong nhóm m = 500.000 (k = 1, 3, 5, 7, 10). Cả 8 cấu hình thì E04 (m = 1.000.000, k = 3) thấp nhất, 0,273%, vì dùng gấp đôi bộ nhớ.
40. Có: T18 ("Zero step is replaced by 1") và T57. Không có dòng đó, phần tử có h2 mod m = 0 sẽ đặt k lần cùng một bit, filter yếu đi, FPR của các phần tử đó tăng.

## H. Viết code và tính tay

41. Gợi ý:
    `std::size_t Index = Start;`
    `for (std::size_t i = 0; i < k; ++i) {`
    `    ++Checkedbits;`
    `    if (!Bits[Index]) {`
    `        return false;`
    `    }`
    `    Index = (Index + Step) % m;`
    `}`
    `return true;`
42. h1 = 99 + 97 + 116 = 312; h2 = 1 + (99 mod 7) = 1 + 1 = 2. Start = 312 mod 10 = 2, Step = 2. Vị trí: 2, 4, 6 (chương trình cho cùng kết quả).
43. 2, 6, (6 + 4) mod 8 = 2. Chỉ dùng ô chẵn, và còn lặp lại ô 2: k = 3 nhưng chỉ có 2 bit khác nhau. Đây là tác hại của m chẵn khi Start và Step cùng chẵn.

## I. Phát hiện lỗi

44. Ngược logic: gặp bit 1 thì không được kết luận gì; phải trả về false khi gặp bit 0. Ngoài ra i * Step có thể tràn với số lớn; nên cộng dồn.
45. Chia số nguyên: Fp / (Fp + Tn) cho 0 trước khi đổi sang double. Phải ép kiểu: static_cast<double>(Fp) / static_cast<double>(Fp + Tn), và xử lý mẫu số 0 là "undefined".
