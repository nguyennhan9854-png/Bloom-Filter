# Đáp án tham khảo – vấn đáp cuối kỳ của Luân

Do Claude (AI) soạn ngày 26/12/2026, bám theo mã nguồn ở commit 8cde18d và các file kết quả đã lưu. Đây là đáp án tham khảo của AI, không phải câu trả lời của Luân.

## A. Thuật toán

1. Bloom filter dùng m bit và k vị trí cho mỗi phần tử. Chèn: bật k bit. Truy vấn: gặp một bit 0 thì chắc chắn không có; cả k bit là 1 thì "có thể có". False positive vì các bit có thể bị phần tử khác bật. Không có false negative vì bit đã bật không bao giờ bị tắt và cùng phần tử luôn cho cùng vị trí.
2. Truy vấn dừng ở bit 0 đầu tiên. Member có đủ k bit là 1 nên luôn đọc hết k bit; chỉ non-member mới dừng sớm được.
3. Standard: FNV-1a 64 và DJB2 64. Mixed: áp fmix64 (bước trộn cuối của MurmurHash3) lên cả hai, xóa liên kết bit thấp nhất giữa hai hash.

## B. Dữ liệu

4. DataGenerator sinh chuỗi chữ thường dài 5 đến 10 bằng std::mt19937_64(seed), loại trùng, rồi trộn Fisher-Yates và chia member/non-member. Cùng seed cho cùng dữ liệu; 5 seed (42, 1001, 2026, 31337, 777777) cho 5 bộ khác nhau.
5. Chạy lại cho đúng cùng dữ liệu và cùng kết quả xác định. Chứng minh: digest của từng cách chia giống giá trị Python tính độc lập (T75, T78, tools/week3_independent_check.py); log Windows được so digest và các cột TP/TN/FP/FN với Linux.
6. Uniqueness: Loadwordlist bỏ trùng bằng unordered_set; T72 kiểm tra; T78 cho std::set chứa member có đúng 50.000 phần tử. Disjointness: thêm non-member vào set thành đúng 100.000 (T78); DataGenerator::Isvaliddataset trong runner cũng kiểm tra.
7. Ground truth là đáp án đúng "đã chèn hay chưa", lấy từ danh sách member/non-member. Nếu lấy từ filter thì sẽ không bao giờ thấy được false positive.
8. words_alpha.txt của dwyl/english-words, commit 20f5cc9b3f0ccc8ce45d814c532b7c2031bba31c, 370.105 từ, 4.234.910 byte, SHA-256 3ed0c946...e572da48. Repo theo Unlicense nhưng README ghi danh sách gốc của Infochimps và quyền tác giả vẫn thuộc Infochimps, nên quyền phân phối lại chưa rõ; nhóm chỉ lưu script tải và SHA-256.
9. Bỏ CR, cắt khoảng trắng và tab, đổi A-Z thành a-z, bỏ dòng trống, chỉ nhận 1 đến 64 chữ a-z, bỏ trùng (giữ bản đầu). Trên words_alpha.txt: 0 dòng trống, 0 sai, 0 trùng, CR ở cả 370.105 dòng, giữ 370.105 từ.
10. Dấu vân tay 64-bit (FNV-1a) của toàn bộ danh sách từ theo thứ tự. Hai máy cho cùng digest nghĩa là cùng dữ liệu, cùng thứ tự.

## C. Chỉ số và công thức

11. TP: member trả lời "có thể có". TN: non-member trả lời "không có". FP: non-member trả lời "có thể có". FN: member trả lời "không có". FN phải bằng 0 (đúng trong cả 160 lần chạy).
12. FPR = FP / (FP + TN), FNR = FN / (FN + TP). Mẫu số bằng 0 là "undefined" (chương trình trả về std::nullopt), không ghi 0%, vì 0% sẽ hiểu sai là "không bao giờ sai" trong khi thực ra chưa hề đo.
13. FPR ≈ (1 - e^(-kn/m))^k; fill ≈ 1 - e^(-kn/m); k_opt ≈ (m/n) ln 2. Giả định: các vị trí băm phân bố đều và độc lập. Double hashing chỉ xấp xỉ giả định này.
14. Khoảng Wilson cho một tỉ lệ đo được, dùng z = 1.96. Gộp: cộng FP và số truy vấn non-member của 5 seed (250.000) rồi tính một khoảng. Giới hạn: 5 seed lấy từ cùng nguồn nên không hoàn toàn độc lập; khoảng gộp chỉ là ước lượng tham khảo theo mô hình.

## D. Tính tay

15. kn/m = 7 × 50.000 / 500.000 = 0,7. Fill = 1 - e^(-0,7) ≈ 1 - 0,4966 = 0,5034. FPR ≈ 0,5034^7 ≈ 0,00819 = 0,819%. k_opt ≈ 10 × 0,6931 ≈ 6,93.
16. FPR = 360 / (360 + 49.640) = 360 / 50.000 = 0,72%. FNR = 0 / 50.000 = 0. Accuracy = (50.000 + 49.640) / 100.000 = 99,64%.
17. Standard 5.409 / 250.000 = 2,1636%; Mixed 1.975 / 250.000 = 0,7900%; mức giảm = (2,1636 - 0,7900) / 2,1636 ≈ 63,49%.
18. Non-member: 1 - 1,992 / 7 ≈ 71,54%. Toàn bộ: probe thực tế = 50.000 × 7 + 50.000 × 1,992 = 449.600; tối đa 100.000 × 7 = 700.000; tiết kiệm = 250.400 / 700.000 ≈ 35,77%.

## E. Đọc CSV và biểu đồ

19. tp, tn, fp, fn: bốn ô của bảng nhầm lẫn; fpr: tỉ lệ đo; theory_fpr: công thức lý thuyết; set_bits: số bit bằng 1 sau khi chèn; saved_ratio: tỉ lệ probe tiết kiệm trên toàn bộ truy vấn (cả member).
20. Cột Standard cao hơn vạch ở mọi cấu hình k > 1 (do parity); Mixed sát vạch. E05 (k = 1) cả hai sát vạch vì không có Step.
21. Mixed quanh 1,0 ở cả hai tuần; Standard tăng theo k, lên tới khoảng 4 ở k = 10. Hai loại dữ liệu cho cùng hình dạng, nên nguyên nhân là hàm băm, không phải dữ liệu.
22. Chỉ Standard với m chẵn cao bất thường (2,164%) và có 71,4% vị trí ở ô chẵn; Standard với m nguyên tố và Mixed đều gần 50% và gần lý thuyết.
23. Không. Chênh lệch nhỏ và đổi chiều (chèn Mixed nhanh hơn, truy vấn chậm hơn chút), đo một lần trên máy dùng chung; chỉ kết luận được là không thấy chi phí rõ rệt.

## F. So sánh và phân tích

24. Lý thuyết nằm trong khoảng 95% ở 8/8 cấu hình với Mixed, 1/8 với Standard, ở cả hai tuần; E07 giảm 63,49%. Không kết luận được Mixed luôn tốt hơn: chỉ đúng với 8 cấu hình, 2 bộ dữ liệu đã thử; với m nguyên tố Standard cũng tốt.
25. Bit thấp nhất của FNV-1a và DJB2 luôn bằng nhau; với m chẵn Start và Step cùng chẵn lẻ nên vị trí dồn vào ô chẵn. Đây là tính chất của hàm băm với mọi chuỗi, nên dữ liệu thật cũng bị.
26. Kết quả gần như giống nhau (Mixed 8/8, Standard 1/8, E07 Standard 2,132% và 2,164%). Từ thật dài hơn (trung bình 9,44 so với khoảng 7,5 ký tự) nên thời gian mỗi phần tử cao hơn một chút, nhưng nguyên nhân thời gian chưa được thiết kế để kết luận.
27. Lý thuyết m/8 = 62.500 byte (E02). std::vector<bool> cấp phát theo khối nên trên Linux là 62.504 byte (tuần 2 trên Windows là 62.500). Bộ nhớ của dữ liệu và chương trình là phần riêng.

## G. Kiểm thử

28. Chạy lại toàn bộ test cũ sau thay đổi để chắc không làm hỏng chức năng cũ. Tuần 4: build Release và Debug không cảnh báo, 81/81 PASS, CTest, 71 test tuần 2 còn đủ với Expected không đổi, chạy lại thực nghiệm tuần 2 và 3 khớp từng ô xác định, kiểm tra Python độc lập, console và hand trace.
29. T70 làm sạch dòng, T71 quy tắc từ hợp lệ, T72 đọc nhiều dòng (đếm tay 8 dòng), T73 lỗi file, T74 file CRLF, T75 chia 20 từ (thứ tự lấy từ mt19937_64 viết lại bằng Python), T76 mặc định Mixed, T77 file thật (digest từ Python), T78 chia 50.000 + 50.000, T79 so sánh Standard/Mixed E07 (FP 1.117 và 360 từ Python).
30. T-LUAN-01: ghi 3 FP và 1 TN thì FPR = 0,75; thêm 8 TN thì FPR = 3/12 = 0,25, FP = 3, TN = 9, tổng 12 truy vấn. Kiểm tra FPR giảm khi thêm true negative. Test do Luân viết với hỗ trợ của ChatGPT GPT-6.2 (đã khai báo).
31. Nếu lấy từ chính chương trình thì lỗi của chương trình cũng nằm trong giá trị mong đợi, test luôn PASS và vô nghĩa.
32. Cố ý cài lỗi vào code rồi xem test có FAIL không. Tuần 3: bỏ đổi chữ thường, bỏ loại trùng, trộn sai, đổi mặc định về Standard đều bị test bắt. Tuần 4: bản sao có lỗi chữ hoa làm T70, T72, T74 FAIL và script sanitizer báo FAILED.

## H. Minh chứng

33. SHA-256 chứng minh file không bị sửa; Evidence_Index liệt kê từng minh chứng, đường dẫn, nội dung và SHA để người chấm tra cứu.
34. File cũ chỉ là stdout, trùng hệt log thường (SHA 4dbd8f9d...), nên không chứng minh được có bật sanitizer. Tuần 4 chạy lại bằng script ghi lệnh build, cờ, ldd, canary, stdout, stderr, exit code; 81/81, 0 lỗi; sửa W3-03.
35. Chạy python tools/verify_week4_windows_evidence.py <thư mục>: kiểm tra SHA-256 từng file, exit code, 81 test, số dòng CSV, FN = 0, 4.000.000 truy vấn mỗi loại, digest và các cột xác định giống Linux. Được phép khác: thời gian (insert_ms, query_ms, total_ms, ns_per_insert, ns_per_query) và số byte cấp phát (storage_bytes, filter_object_bytes).

## I. Phát hiện kết luận sai

36. Sai. Lý thuyết 0,819% vẫn nằm trong khoảng [0,756%; 0,825%]; dao động ngẫu nhiên là bình thường.
37. Sai. E07 thấp nhất trong nhóm m = 500.000; E04 (m = 1.000.000, k = 3) thấp nhất toàn bộ, 0,273%.
38. Sai. 35,77% là trên toàn bộ truy vấn; riêng non-member là 71,54%.
39. Sai. Chỉ là bằng chứng cho các cấu hình và dữ liệu đã thử; khoảng tin cậy không chứng minh mô hình đúng tuyệt đối.

## J. Thiết kế test

40. Tạo BloomFilter(64, 3, HashStrategy::STANDARD), chèn "a", gọi Clear(); mong đợi: Gethashstrategy() vẫn STANDARD, m = 64, k = 3, set bits = 0, Mightcontain("a") = false. Mong đợi độc lập vì suy ra từ đặc tả Clear (không cần chạy chương trình). (T55 hiện đã kiểm tra ý này.)
41. Đầu vào "cat\ncat\nCAT\n": nếu loại trùng đúng thì giữ 1 từ "cat" và Duplicatelines = 2; nếu bỏ loại trùng thì giữ 3 từ. Đếm tay được (T72 và T74 đã bắt lỗi này trong mutation check).

## K. Phản biện

42. Tin được ở mức tham khảo. Mỗi seed là một cách chia khác của cùng danh sách, nên các lần chạy có tương quan; khoảng gộp có thể hơi hẹp hơn thực tế. Nhóm không dùng nó như bằng chứng tuyệt đối; kết luận chính dựa trên việc cả hai tuần, hai loại dữ liệu và m nguyên tố đều cho cùng xu hướng.
43. Để member và non-member có cùng "kiểu" chuỗi (cùng phân bố độ dài, chữ cái), phép so sánh công bằng; ground truth vẫn rõ vì non-member là từ chưa chèn. Hạn chế: chưa thử non-member từ nguồn khác.
