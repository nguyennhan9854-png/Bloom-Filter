# Câu hỏi vấn đáp dự kiến - Tuần 1

Tài liệu ôn tập cho cả hai thành viên. Câu trả lời dưới đây là gợi ý do AI soạn.
Hai bạn phải tự hiểu và tự nói lại bằng lời của mình, không học thuộc lòng.

## A. Khái niệm

1. Bloom filter khác hash table (Hash Table) ở điểm nào?
   Gợi ý: Hash table lưu chính phần tử nên trả lời chính xác, nhưng tốn bộ nhớ theo số lượng và độ dài phần tử. Bloom filter chỉ lưu m bit, không lưu phần tử. Nó tiết kiệm bộ nhớ hơn rất nhiều nhưng có thể trả lời sai kiểu false positive. Bloom filter cũng không liệt kê được phần tử và không xóa được.

2. False positive và false negative là gì? Bloom filter có loại nào?
   Gợi ý: False positive là phần tử không có nhưng filter nói "possibly present". False negative là phần tử có nhưng filter nói "not present". Bloom filter chỉ có false positive. Lý do: add() chỉ bật bit lên 1, không bao giờ tắt, nên phần tử đã thêm luôn còn đủ k bit bằng 1.

3. Vì sao demo không bao giờ in "DEFINITELY PRESENT"?
   Gợi ý: Khi k bit đều bằng 1, có thể các bit đó do phần tử khác bật. Ví dụ "sun" trong hand trace chưa từng được thêm vẫn trả về true.

## B. Cài đặt

4. Mảng bit (bit array) được lưu thế nào? Vì sao không dùng mảng int?
   Gợi ý: Dùng std::vector<bool>, thư viện tự nén 8 bit vào 1 byte. Mảng int tốn 4 byte cho mỗi bit, gấp 32 lần. Với m = 500.000 thì khoảng 62,5 KB so với 2 MB.

5. Hai hàm băm gốc (base hash) là gì? Vì sao chọn chúng?
   Gợi ý: FNV-1a 64-bit làm h1, DJB2 64-bit làm h2. Cả hai đơn giản, nhanh, tất định (deterministic), dễ giải thích. FNV-1a có test vector công bố để kiểm tra. Đây không phải hàm băm mật mã (cryptographic hash).

6. Double hashing là gì? Vì sao 2 hàm băm là đủ?
   Gợi ý: Vị trí thứ i là (h1 + i * h2) mod m. Kirsch và Mitzenmacher (2006) chứng minh cách này cho FPR gần như dùng k hàm độc lập, khi m lớn. Nhưng các vị trí không thực sự độc lập, vì cùng sinh ra từ h1 và h2. Lưu ý code tính start = h1 mod m, step = h2 mod m, nếu step = 0 thì đổi thành 1. Khi đã đổi step thì kết quả KHÔNG còn bằng (h1 + i * h2) mod m.

7. Vì sao phải mod m?
   Gợi ý: Giá trị băm là số 64-bit rất lớn. Mod m đưa nó về khoảng 0 đến m-1, tức là một chỉ số hợp lệ của mảng bit.

8. Tràn số (overflow) được xử lý thế nào?
   Gợi ý: Hàm băm dùng uint64_t. Với kiểu không dấu, tràn số được C++ định nghĩa rõ là quay vòng modulo 2^64, nên an toàn. Khi tính chỉ số, code không tính tích i * h2 (có thể tràn). Code lấy h1 mod m và h2 mod m trước, rồi cộng dồn từng bước, mỗi bước mod m. Vì các số đều nhỏ hơn m, phép cộng không tràn. Constructor giới hạn m không vượt quá một nửa giá trị size_t lớn nhất.

9. Chuyện gì xảy ra nếu step (h2 mod m) bằng 0?
   Gợi ý: Cả k vị trí trùng nhau, filter hoạt động như k = 1. Code đổi step thành 1. Test T18 kiểm tra trường hợp này.

10. Vì sao "fox" trong hand trace có chỉ số 3, 8, 3?
    Gợi ý: step = 5, m = 10, ước chung lớn nhất gcd(5, 10) = 5. Dãy lặp lại sau chu kỳ (period) m / gcd = 2 giá trị. Phần tử chỉ dùng 2 bit khác nhau thay vì 3. Nếu m là số nguyên tố và 1 <= step <= m-1 thì gcd = 1, chu kỳ bằng m, nên k chỉ số khác nhau KHI k <= m. Số nguyên tố không làm các chỉ số trở nên độc lập.

11. Đụng độ băm (hash collision) ảnh hưởng thế nào?
    Gợi ý: Hai từ trùng một vài chỉ số là bình thường, đó chính là nguồn gốc của false positive. Nếu hai từ trùng toàn bộ chỉ số (như "abc" và "acb" với toy hash, test T21) thì thêm từ này sẽ làm từ kia luôn trả về true.

12. Thêm cùng một từ nhiều lần có sao không?
    Gợi ý: Không sao. Các bit đã là 1 thì vẫn là 1. Mảng bit không đổi (test T08). Chỉ có bộ đếm insert tăng. Lưu ý: nếu đếm n theo số lần add có trùng thì n sẽ lớn hơn số phần tử thật, khi đó công thức FPR sẽ dự đoán sai.

13. Vì sao Bloom filter chuẩn không xóa được?
    Gợi ý: Một bit có thể được nhiều từ dùng chung. Tắt bit đó để xóa một từ có thể làm từ khác bị false negative. Muốn xóa thì dùng Counting Bloom filter: mỗi ô là một bộ đếm nhỏ thay vì một bit.

## C. Lý thuyết và độ phức tạp

14. Hãy chứng minh công thức FPR.
    Gợi ý: Một lần băm không trúng một bit cho trước với xác suất 1 - 1/m. Sau k*n lần băm, bit vẫn bằng 0 với xác suất (1 - 1/m)^(kn), xấp xỉ e^(-kn/m). Một non-member bị báo nhầm khi cả k bit của nó đều bằng 1, nên FPR xấp xỉ (1 - e^(-kn/m))^k. Cần nói rõ giả thiết: băm đều (uniform) và độc lập.

15. Vì sao công thức chỉ là xấp xỉ?
    Gợi ý: Các bit không thực sự độc lập. Double hashing làm các vị trí phụ thuộc nhau. Bước đổi sang e^(-x) chỉ đúng khi m lớn. Ví dụ m = 10, k = 3, n = 2: dạng chính xác hơn cho khoảng 10,3%, dạng e^(-x) cho khoảng 9,2%. Thêm nữa, công thức dùng tỉ lệ bit 1 kỳ vọng (expected) rồi mũ k. FPR thật là trung bình của (X/m)^k, mà t^k là hàm lồi nên theo bất đẳng thức Jensen, FPR thật lớn hơn hoặc bằng công thức một chút.

16. Tăng m hoặc thay đổi k thì FPR thay đổi thế nào?
    Gợi ý: Tăng m thì ít bit bị bật, FPR giảm, nhưng tốn bộ nhớ hơn. k quá nhỏ thì kiểm tra ít bit, dễ trùng. k quá lớn thì bật quá nhiều bit, mảng nhanh đầy. k tối ưu khoảng (m/n) * ln 2.

17. Độ phức tạp của add() và might_contain()?
    Gợi ý: O(L + k), với L là độ dài chuỗi: O(L) để băm, O(k) để tính và kiểm tra k bit. Không phụ thuộc n. Bộ nhớ O(m) bit. Constructor và clear() là O(m).

## D. Kiểm thử và hạn chế

18. Các bạn kiểm tra tính đúng đắn thế nào?
    Gợi ý: 30 test tự động in ID, mô tả, kết quả mong đợi, kết quả thật, PASS/FAIL. Giá trị băm mong đợi được tính bằng một script Python độc lập và so với test vector công bố của FNV-1a, không chép lại từ output C++. Có ví dụ tính tay m = 10, k = 3. Có chạy với AddressSanitizer. Tuần 1.1 có 41 test, thêm test hồi quy (regression) cho các lỗi đã sửa.

19. Test có đòi mọi non-member phải trả về false không?
    Gợi ý: Không. Như vậy là hiểu sai Bloom filter. Test T30 chỉ bắt buộc không có false negative, còn số false positive được đếm và in ra (109 trên 200 với m = 64, filter rất nhỏ).

20. Bản cài đặt tuần 1 còn hạn chế gì?
    Gợi ý: Không xóa được. Chỉ số có thể lặp khi step và m có ước chung. Double hashing không độc lập hoàn toàn. m cố định sau khi tạo. Mỗi lần gọi Gethashindices tạo một vector nhỏ. Chưa chạy thử trên Windows. Chưa đo FPR với dữ liệu lớn (để dành cho tuần 2). Hàm băm baseline có liên kết parity (xem câu 21).

## E. Bổ sung tuần 1.1

21. Hai hàm băm FNV-1a và DJB2 có vấn đề gì?
    Gợi ý: Bit thấp nhất (parity) của chúng luôn bằng nhau. Lý do: cả hai bắt đầu từ số lẻ, nhân với số lẻ (FNV prime và 33), nên bit thấp nhất chỉ thay đổi theo bit thấp nhất của từng byte, giống hệt nhau. Khi m chẵn, x mod m cùng tính chẵn lẻ với x, nên start và step luôn cùng chẵn hoặc cùng lẻ. Khoảng một nửa số phần tử chỉ dùng bit ở vị trí chẵn. Bit chẵn bị dùng nhiều, bit lẻ bị dùng ít, nên FPR cao hơn lý thuyết. Ví dụ m = 500.000, k = 7: lý thuyết 0,819%, đo được 2,150% (đo chẩn đoán, một seed).

22. Làm sao khắc phục? Có đổi hàm băm mặc định không?
    Gợi ý: Không đổi âm thầm, baseline được giữ để kết quả tuần 1 tái lập được. Cách 1: chọn m là số nguyên tố, đo được gần lý thuyết (0,876% với m = 500.009). Cách 2: hàm băm trộn (Mixedbasehashes) dùng bộ trộn fmix64 của MurmurHash3, cũng gần lý thuyết. Nhóm sẽ quyết định dùng cách nào ở tuần 2 và ghi rõ trong báo cáo.

23. Tuần 1.1 tối ưu add() và might_contain() thế nào?
    Gợi ý: Trước đây hai hàm gọi Gethashindices(), tạo vector k phần tử (bộ nhớ phụ O(k), cấp phát heap mỗi lần). Giờ chỉ băm một lần, tính start và step, rồi sinh từng chỉ số ngay trong vòng lặp. Bộ nhớ phụ (auxiliary) còn O(1). might_contain() dừng ngay khi gặp bit 0: tốt nhất O(L + 1), xấu nhất O(L + k). Đã kiểm tra kết quả giống hệt bản cũ (test T38 và so sánh 100.000 truy vấn).

24. DataGenerator có lỗi gì và đã sửa thế nào?
    Gợi ý: Bản cũ từ chối yêu cầu vượt quá một nửa số từ có thể có, nên 14 trên 26 từ một chữ cái bị báo lỗi dù khả thi. Bản mới chỉ từ chối yêu cầu thật sự bất khả thi, kiểm tra tràn số, giới hạn độ dài từ 64, và dùng liệt kê toàn bộ rồi xáo trộn (shuffle) với seed cố định khi yêu cầu dày đặc. Vòng lặp ngẫu nhiên có giới hạn số lần thử.

25. k tối ưu được chứng minh thế nào?
    Gợi ý: Đặt p = e^(-kn/m), khi đó ln FPR = -(m/n) ln(p) ln(1-p). Biểu thức ln(p) ln(1-p) đối xứng quanh p = 1/2 và lớn nhất tại đó, nên FPR nhỏ nhất khi p = 1/2, tức k = (m/n) ln 2. Lúc đó khoảng một nửa số bit bằng 1.

## F. Bổ sung Week 1 Final

26. QueryResult là gì, tại sao cần struct?
    Gợi ý: Một truy vấn giờ trả về hai thông tin: kết quả (Possiblypresent) và số lượt kiểm tra bit (Checkedbits). Struct gom hai giá trị lại mà không cần cấp phát bộ nhớ, hàm truy vấn vẫn là const (không đổi bit array).

27. Tại sao Checkedbits tăng trước khi đọc bit?
    Gợi ý: Để lượt kiểm tra gặp bit 0 cũng được đếm. Ví dụ "aab" (toy, m = 11) dừng ở lượt đầu, Checkedbits = 1. Nếu tăng sau thì sẽ báo 0, sai với thực tế.

28. Checkedbits có phải số bit khác nhau không?
    Gợi ý: Không. Là số lượt kiểm tra (probe). Chỉ số băm có thể trùng: "fox" với toy m = 10 có [3, 8, 3], 3 lượt nhưng chỉ 2 bit khác nhau (test T51).

29. Early exit hoạt động thế nào, tốt nhất và xấu nhất bao nhiêu?
    Gợi ý: Gặp bit 0 là dừng ngay. Tốt nhất O(L + 1) (bit đầu bằng 0), xấu nhất O(L + k) (tất cả bằng 1, hoặc bit 0 nằm ở lượt cuối). Phần băm chuỗi O(L) luôn phải trả. Ví dụ "aac" bị loại ở lượt cuối: kết quả âm nhưng tiết kiệm 0 lượt, nên không gọi là early exit.

30. Vì sao đổi hash strategy phải tạo lại bộ lọc?
    Gợi ý: Các bit cũ được đặt theo hàm băm cũ. Nếu đổi hàm băm trên cùng bit array, phần tử đã thêm sẽ được tìm ở vị trí khác, có thể gặp bit 0, sinh ra false negative. Vì vậy chương trình cảnh báo rồi tạo bộ lọc mới rỗng. Reset thì giữ nguyên m, k và strategy.

31. Query Trace khác truy vấn thường thế nào?
    Gợi ý: Query Trace gọi thêm Gethashindices() để hiện toàn bộ k chỉ số, tốn O(k) bộ nhớ, chỉ phục vụ hiển thị. Truy vấn thật là Inspectquery(), dừng sớm và bộ nhớ phụ O(1). Mightcontain() gọi Inspectquery() nên chỉ có một thuật toán truy vấn.

32. Phân loại TP, TN, FP, FN như thế nào?
    Gợi ý: Thật có và lọc nói có: TP. Thật không và lọc nói không: TN. Thật không mà lọc nói có: FP. Thật có mà lọc nói không: FN (Bloom Filter chuẩn luôn bằng 0). Ví dụ Part C: ant, bee là TP; atn là FP; fox là TN.

33. Tại sao mẫu số của FPR là FP + TN?
    Gợi ý: FPR là xác suất một phần tử KHÔNG có trong tập bị báo nhầm. Chỉ non-member mới có thể là false positive, nên mẫu số chỉ gồm non-member (FP + TN). Chia cho tổng số truy vấn là một con số khác, phụ thuộc số member được hỏi. Part C: FPR = 1 / 2 = 50%, còn FP / tổng = 1 / 4 = 25%.

34. Tại sao ground truth phải độc lập với bộ lọc?
    Gợi ý: Nếu lấy kết quả của bộ lọc làm "đáp án" thì mọi câu trả lời đều đúng, không bao giờ đo được false positive. Ground truth lấy từ tập dữ liệu đã biết trước (DataGenerator đảm bảo hai tập không trùng nhau).

35. Khi không có non-member thì FPR bằng bao nhiêu?
    Gợi ý: Không xác định. Chương trình trả về std::optional rỗng và in N/A. Không được in 0%, vì 0% nghĩa là đã kiểm tra và không thấy lỗi, trong khi thực tế chưa kiểm tra gì (test T46, T52).

36. Kết quả Membership Evaluation có chứng minh FPR thực tế không?
    Gợi ý: Không. Đó là một lần chạy nhỏ, một seed. Ví dụ Mixed m = 1000, k = 5, 100 non-member cho 0 FP, trong khi lý thuyết khoảng 0,943%. Với 100 mẫu, 0 FP là chuyện bình thường. Thí nghiệm chính thức nhiều seed là việc của tuần 2 và 3.

37. Bộ lọc Toy m = 11 với 100 member cho FPR 100%, vì sao?
    Gợi ý: Cả 11 bit đều bằng 1 (fill ratio 100%), bộ lọc bão hòa, nên mọi truy vấn đều trả về possibly present. Đây là ví dụ m quá nhỏ so với n.
