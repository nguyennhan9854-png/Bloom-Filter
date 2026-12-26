# Bộ câu hỏi vấn đáp cuối kỳ – Nguyễn Trọng Nhân (25110047), Core Algorithm

Do Claude (AI) soạn ngày 26/12/2026. Đây là câu hỏi để tự luyện, KHÔNG kèm đáp án. Đáp án tham khảo nằm riêng ở docs/week4/Oral_Defense_Nhan_Final_Answers.md; chỉ mở sau khi đã tự trả lời thành tiếng.
Cách luyện: đọc câu hỏi, gấp tài liệu, nói câu trả lời trong khoảng 1 phút, rồi mới đối chiếu. Ghi lại buổi luyện trong docs/week4/Mock_Oral_Defense.md (phần nhật ký) và giờ làm trong docs/week4/Hours_Log.csv.
Trạng thái luyện tập tuần 4: ĐÃ LUYỆN theo xác nhận của nhóm (26/12 và 27/12/2026): Nhân và Luân luyện vấn đáp cùng nhau, hỏi đáp, phản biện và thống nhất cách giải thích. Nhóm không lưu ngày giờ, số vòng hay điểm, nên không ghi các thông tin đó. Trước buổi vấn đáp chính thức, Nhân có thể tự kiểm tra lại bằng cách trả lời không nhìn tài liệu rồi đối chiếu đáp án.

## A. Cơ bản

1. Bloom filter là gì? "Approximate membership" nghĩa là gì?
2. Vì sao Bloom filter tiết kiệm bộ nhớ hơn một bảng băm lưu chính các chuỗi?
3. Vì sao có false positive? Cho một ví dụ nhỏ.
4. Vì sao không có false negative khi cài đặt đúng? Điều kiện nào có thể làm mất tính chất này?
5. m, n, k là gì? Tăng m, tăng n, tăng k thì FPR thay đổi thế nào?
6. Bit array trong chương trình được lưu bằng kiểu gì? Tốn bao nhiêu byte cho m = 500.000?

## B. Mã nguồn lõi

7. Add làm gì từng bước? Vì sao Setbitcount chỉ tăng khi bit đổi từ 0 sang 1?
8. Mightcontain và Inspectquery khác nhau thế nào? Vì sao hai hàm đều là const?
9. Reset (Clear) xóa gì và giữ lại gì?
10. Constructor kiểm tra những gì và vì sao kiểm tra trước khi cấp phát?
11. Vì sao giới hạn m <= SIZE_MAX / 2?

## C. Hàm băm và double hashing

12. FNV-1a 64-bit hoạt động thế nào (hằng số, thứ tự XOR và nhân)?
13. DJB2 hoạt động thế nào?
14. Mixed là gì? fmix64 làm gì với các bit?
15. Toy hash dùng để làm gì và vì sao không dùng cho thực nghiệm?
16. Viết công thức Start, Step và vị trí thứ i. Vì sao cộng dồn (Index + Step) % m thay vì tính i * Step?
17. Step = 0 thì sao? Chương trình xử lý thế nào và vì sao?
18. Hash collision là gì? Nó ảnh hưởng đến FPR ra sao?
19. Parity effect là gì? Chứng minh ngắn vì sao bit thấp nhất của FNV-1a và DJB2 luôn bằng nhau.
20. Vì sao m chẵn làm Standard có FPR cao hơn lý thuyết? Vì sao m nguyên tố hoặc Mixed làm hết hiện tượng này?
21. Double hashing có tạo ra k hàm băm độc lập không?

## D. Early exit và độ phức tạp

22. Early exit là gì? Vì sao member luôn phải đọc đủ k bit?
23. Độ phức tạp của Add, truy vấn tốt nhất, truy vấn xấu nhất theo L và k. Vì sao không được bỏ L?
24. Bộ nhớ O(m) bit là của phần nào? Khác gì bộ nhớ của cả chương trình?

## E. Chiến lược mặc định và dữ liệu thật

25. Vì sao chọn Mixed làm mặc định? Nêu số liệu E07 tuần 3.
26. Mixed có luôn tốt hơn Standard không? Trả lời có điều kiện.
27. Normalizeword, Isvalidword, Loadwordlist, Splitwords làm gì?
28. Vì sao mở file ở chế độ nhị phân? Vì sao không lưu words_alpha.txt trong repository?
29. Kể luồng chạy của bloom_week3 từ lúc đọc file đến lúc ghi CSV. Exit code 0, 1, 2, 3 nghĩa là gì?
30. Console: menu 9 với dữ liệu thật hoạt động thế nào? Khi file quá ít từ thì sao?

## F. Sanitizer và minh chứng (yêu cầu W4-R01)

31. ASan, UBSan, LSan phát hiện loại lỗi gì?
32. Những cờ biên dịch nào bật sanitizer? Vì sao phải có ở cả bước compile và link?
33. Vì sao file week3_sanitizer_tests.txt cũ có cùng SHA với log test thường?
34. Làm sao chứng minh lần chạy tuần 4 thật sự bật sanitizer? (gợi ý: lệnh build, ldd, canary)
35. SHA-256 dùng để làm gì trong dự án?
36. Muốn người khác tái lập kết quả thì cần làm những lệnh nào?

## G. Câu hỏi tình huống và phản biện

37. Nếu ai đó đổi hàm băm của một filter đã có dữ liệu mà không xây lại filter thì chuyện gì xảy ra?
38. Thầy nói: "FPR đo được của Mixed E07 tuần 3 thấp hơn lý thuyết, vậy công thức sai?" Em trả lời thế nào?
39. Thầy nói: "E07 có FPR thấp nhất trong cả dự án." Câu đó đúng không?
40. Nếu bỏ dòng "if (Step == 0) Step = 1" thì có test nào phát hiện không? Lỗi sẽ thể hiện thế nào?

## H. Viết code và tính tay

41. Viết lại vòng lặp của Inspectquery có early exit (không nhìn code).
42. Với Toy hash, m = 10, k = 3, tính các vị trí của chuỗi "cat" (h1 = tổng mã ASCII, h2 = 1 + mã ký tự đầu mod 7).
43. Cho m = 8 (chẵn), Start = 2, Step = 4, k = 3. Liệt kê vị trí. Nhận xét gì về parity?

## I. Phát hiện lỗi

44. Đoạn code sau sai ở đâu?
    `for (i = 0; i < k; ++i) { if (Bits[(Start + i * Step) % m]) return false; } return true;`
45. Đoạn code sau sai ở đâu? `double Fpr = Fp / (Fp + Tn);` với Fp, Tn là std::size_t.
