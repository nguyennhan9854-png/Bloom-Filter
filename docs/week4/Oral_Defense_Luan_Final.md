# Bộ câu hỏi vấn đáp cuối kỳ – Phan Văn Hải Luân (25110040), Testing & Analysis

Do Claude (AI) soạn ngày 26/12/2026. Câu hỏi để tự luyện, KHÔNG kèm đáp án. Đáp án tham khảo ở docs/week4/Oral_Defense_Luan_Final_Answers.md; chỉ mở sau khi đã tự trả lời thành tiếng.
Luân cũng cần hiểu phần thuật toán (mục A), không chỉ phần thống kê.
Trạng thái luyện tập tuần 4: ĐÃ LUYỆN theo xác nhận của nhóm (26/12 và 27/12/2026): Nhân và Luân luyện vấn đáp cùng nhau, hỏi đáp, phản biện và thống nhất cách giải thích. Nhóm không lưu ngày giờ, số vòng hay điểm, nên không ghi các thông tin đó. Trước buổi vấn đáp chính thức, Luân có thể tự kiểm tra lại bằng cách trả lời không nhìn tài liệu rồi đối chiếu đáp án.

## A. Thuật toán (phần chung)

1. Giải thích Bloom filter, false positive, vì sao không có false negative.
2. Early exit là gì? Vì sao member luôn dò đủ k bit?
3. Hai hàm băm Standard là gì? Mixed khác gì?

## B. Dữ liệu

4. DataGenerator tạo dữ liệu thế nào? Seed dùng để làm gì?
5. Reproducibility nghĩa là gì trong dự án? Làm sao chứng minh hai máy chia dữ liệu giống nhau?
6. Uniqueness và disjointness: kiểm tra bằng cách nào (test nào)?
7. Ground truth là gì? Vì sao không được lấy từ filter?
8. Bộ dữ liệu thật: tên, nguồn, phiên bản, số từ, SHA-256, giấy phép. Vì sao không lưu file trong repository?
9. Tiền xử lý gồm những bước nào? Kết quả trên words_alpha.txt?
10. Dataset digest là gì?

## C. Chỉ số và công thức

11. Định nghĩa TP, TN, FP, FN. Trong dự án, FN phải bằng bao nhiêu?
12. Công thức FPR và FNR. Mẫu số bằng 0 thì ghi thế nào và vì sao?
13. Công thức FPR lý thuyết, fill ratio kỳ vọng và k tối ưu. Các công thức này dựa trên giả định gì?
14. Khoảng tin cậy Wilson 95% là gì? Gộp 5 seed thế nào? Giới hạn của cách gộp?

## D. Tính tay

15. m = 500.000, n = 50.000, k = 7. Tính kn/m, fill kỳ vọng, FPR lý thuyết, k_opt.
16. Một lần chạy có tp = 50.000, fn = 0, fp = 360, tn = 49.640. Tính FPR, FNR, accuracy.
17. E07 tuần 3 gộp: Standard 5.409 FP, Mixed 1.975 FP, mỗi bên 250.000 truy vấn non-member. Tính hai FPR và mức giảm tương đối.
18. E07 Mixed: non-member dò trung bình 1,992 bit, k = 7. Tính tỉ lệ tiết kiệm trên non-member và trên toàn bộ truy vấn (50.000 member, 50.000 non-member).

## E. Đọc CSV và biểu đồ

19. Trong week3_experiment_results.csv, các cột tp, tn, fp, fn, fpr, theory_fpr, set_bits, saved_ratio nghĩa là gì?
20. Nhìn biểu đồ 01_week3_fpr_vs_theory.png: cột nào cao hơn vạch lý thuyết và vì sao?
21. Biểu đồ 02 (tỉ số đo/lý thuyết) tuần 2 và tuần 3 cho thấy điều gì?
22. Biểu đồ 03 (k = 7, m chẵn và m nguyên tố) cho thấy điều gì về parity?
23. Biểu đồ 04 (thời gian) có kết luận được Mixed nhanh hơn không?

## F. So sánh và phân tích

24. Standard vs Mixed: số liệu nào chứng minh Mixed phù hợp hơn? Có kết luận được Mixed luôn tốt hơn không?
25. Parity effect là gì và vì sao dữ liệu thật vẫn bị?
26. So sánh dữ liệu ngẫu nhiên (tuần 2) và dữ liệu thật (tuần 3).
27. Bộ nhớ: lý thuyết m/8 byte và số byte cấp phát thực tế khác nhau thế nào?

## G. Kiểm thử

28. Regression testing là gì? Tuần 4 đã kiểm tra những gì?
29. T70 đến T79 kiểm tra gì? Chọn 2 test và giải thích kết quả mong đợi lấy từ đâu.
30. T-LUAN-01 kiểm tra gì?
31. Vì sao kết quả mong đợi phải lấy từ tính tay hoặc chương trình Python độc lập?
32. Mutation testing là gì? Nhóm đã làm thế nào?

## H. Minh chứng

33. SHA-256 và Evidence_Index dùng để làm gì?
34. Vì sao log sanitizer tuần 3 bị thầy nhận xét? Tuần 4 sửa thế nào?
35. Kiểm tra log Windows gửi về thế nào? Những cột nào được phép khác Linux?

## I. Phát hiện kết luận sai

36. "FPR đo được của Mixed E07 tuần 3 thấp hơn lý thuyết, vậy chương trình sai." Đúng hay sai?
37. "E07 có FPR thấp nhất trong cả 8 cấu hình." Đúng hay sai?
38. "Early exit tiết kiệm 35,77% số lần dò của non-member ở E07." Đúng hay sai?
39. "Lý thuyết nằm trong khoảng tin cậy ở 8/8 cấu hình, vậy Mixed đúng với mọi dữ liệu." Đúng hay sai?

## J. Thiết kế test

40. Thiết kế một test kiểm tra Reset giữ nguyên chiến lược băm (input, expected, vì sao expected độc lập).
41. Thiết kế một test bắt lỗi nếu ai đó bỏ bước loại từ trùng trong Loadwordlist.

## K. Phản biện

42. Thầy hỏi: "5 seed lấy từ cùng một danh sách từ, vậy khoảng tin cậy gộp có tin được không?"
43. Thầy hỏi: "Vì sao non-member lại lấy từ cùng danh sách từ với member?"
