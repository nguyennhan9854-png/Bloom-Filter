# CHỈ THỊ HOÀN THIỆN TOÀN BỘ HỒ SƠ CUỐI KỲ – BLOOM FILTER WEEK 4

## 1. Thông tin dự án

- Đề tài: Bloom Filter for Approximate Membership.
- Môn học: Data Structures and Algorithms.
- Mã lớp: DASA240179E_01FIE.
- Giảng viên: Huỳnh Xuân Phụng.
- Nguyễn Trọng Nhân – MSSV 25110047.
- Phan Văn Hải Luân – MSSV 25110040.
- Repository: https://github.com/nguyennhan9854-png/Bloom-Filter
- Branch: week4.
- Ngôn ngữ: C++17.

Tiếp tục thực hiện từ checkpoint tuần 4 mới nhất. Đọc lại CLAUDE.md, toàn bộ tài liệu điều hành, lịch sử commit và các chỉ thị trước đó.

Không khởi tạo lại dự án. Không làm lại những công việc đã được xác minh hợp lệ.

## 2. Xác nhận mới nhất của chủ dự án

Nguyễn Trọng Nhân xác nhận bản thân và Phan Văn Hải Luân đã hoàn thành toàn bộ công việc cá nhân được phân công trong tuần 4.

Hai thành viên đã trực tiếp nghiên cứu, phân tích, kiểm tra kỹ lưỡng kết quả kỹ thuật, rà soát tài liệu và cùng nhau luyện tập vấn đáp.

Nguyễn Trọng Nhân cam kết chịu trách nhiệm về tính trung thực của thông tin mình cung cấp.

Một số minh chứng về quá trình làm việc cá nhân không được lưu lại do sơ suất trong quá trình thực hiện. Ghi nhận rõ giới hạn này, không suy diễn rằng công việc chưa diễn ra chỉ vì thiếu ảnh chụp, nhưng cũng không khai báo rằng minh chứng đã được kiểm chứng độc lập nếu thực tế không có.

## 3. Ghi nhận đóng góp của Nguyễn Trọng Nhân

Vai trò: Core Algorithm Developer.

Tổng giờ công tuần 4 do Nhân xác nhận: 15 giờ.

Ghi nhận các hoạt động do Nhân xác nhận đã thực hiện:

- Nghiên cứu thuật toán Bloom Filter.
- Rà soát mã nguồn và nguyên lý hoạt động.
- Nghiên cứu Bit Array, m, n, k, Double Hashing và Early Exit.
- Phân tích các chiến lược băm.
- Kiểm tra tính hợp lý của kết quả thực nghiệm.
- Trực tiếp chạy chương trình kiểm thử Windows.
- Kiểm tra kết quả 81 test.
- Kiểm tra kết quả thực nghiệm.
- Kiểm tra kết quả đối chiếu Windows và Linux.
- Kiểm tra log Windows và SHA-256.
- Rà soát các minh chứng kỹ thuật.
- Phối hợp cùng Luân nghiên cứu chuyên sâu về dự án.
- Luyện tập giải thích thuật toán và mã nguồn.
- Luyện tập vấn đáp chung với Luân.
- Rà soát báo cáo tuần 4 và báo cáo tổng kết.
- Kiểm tra tính nhất quán của sản phẩm cuối cùng.

Đối chiếu danh sách trên với hồ sơ hiện có. Phân biệt hoạt động do Nhân xác nhận và hoạt động có minh chứng kỹ thuật trực tiếp.

Không tự gán quyền tác giả mã nguồn do AI tạo cho Nhân.

## 4. Ghi nhận đóng góp của Phan Văn Hải Luân

Vai trò: Testing & Analysis Developer.

Tổng giờ công tuần 4 theo xác nhận của nhóm: 15 giờ.

Ghi nhận các hoạt động do nhóm xác nhận:

- Nghiên cứu phương pháp kiểm thử Bloom Filter.
- Rà soát kết quả kiểm thử.
- Nghiên cứu và phân tích dataset.
- Kiểm tra tính hợp lý của phương pháp thực nghiệm.
- Phân tích TP, TN, FP, FN.
- Phân tích FPR, FNR và FPR lý thuyết.
- Nghiên cứu sự khác biệt giữa Standard và Mixed.
- Phối hợp với Nhân rà soát kết quả Windows và Linux.
- Kiểm tra tính hợp lý của số liệu, bảng biểu và kết luận.
- Phối hợp nghiên cứu chuyên sâu về thuật toán.
- Thảo luận và phản biện các vấn đề kỹ thuật.
- Luyện tập vấn đáp cùng Nhân.
- Thống nhất cách giải thích kết quả thực nghiệm.
- Rà soát nội dung báo cáo và sản phẩm cuối cùng.

Không tự khai báo Luân đã chạy chương trình trên máy Windows riêng nếu chưa có minh chứng tương ứng.

Không hoán đổi vai trò của hai thành viên.

## 5. Hoàn thiện hồ sơ giờ công

Ghi nhận:

| Thành viên | Vai trò | Giờ công tự xác nhận |
|---|---|---:|
| Nguyễn Trọng Nhân | Core Algorithm Developer | 15 giờ |
| Phan Văn Hải Luân | Testing & Analysis Developer | 15 giờ |
| Tổng cộng | | 30 giờ |

Cập nhật Hours_Log.csv, Hours_Summary.md và các tài liệu liên quan.

Tìm kiếm những minh chứng thực tế còn tồn tại:

- Log Windows.
- Mốc thời gian trong log.
- Git commit.
- Lịch sử kiểm thử.
- Lịch sử chỉnh sửa tài liệu.
- File kết quả thực nghiệm.
- Lịch sử trao đổi và phối hợp của nhóm nếu được phép truy cập.

Sử dụng các nguồn này để bổ sung những mốc thời gian có căn cứ.

Nếu không thể khôi phục đầy đủ thời gian từng phiên, ghi nhận tổng thời lượng do hai thành viên xác nhận trong một bảng riêng.

Tạo tài liệu:

- docs/week4/Individual_Contribution_Nhan.md
- docs/week4/Individual_Contribution_Luan.md
- docs/week4/Team_Contribution_Summary.md
- docs/week4/Student_Work_Confirmation.md
- docs/week4/Hours_Summary.md

Không tự đặt ngày giờ bắt đầu, kết thúc hoặc phân bổ 15 giờ thành các phiên làm việc giả định.

Không tạo ảnh minh chứng giả.

Ghi rõ nguyên nhân thiếu minh chứng là nhóm chưa lưu đầy đủ trong quá trình thực hiện.

## 6. Hoàn thiện hồ sơ luyện vấn đáp

Hai thành viên xác nhận đã cùng nhau luyện tập vấn đáp, nghiên cứu chuyên sâu, trao đổi câu hỏi, phản biện và thống nhất cách giải thích các kết quả kỹ thuật.

Cập nhật:

- Mock_Oral_Defense.md
- Oral_Defense_Nhan_Final.md
- Oral_Defense_Luan_Final.md
- CHECKLIST_NHAN_WEEK4.md
- CHECKLIST_LUAN_WEEK4.md

Ghi nhận trạng thái luyện tập đã được thành viên xác nhận.

Không tự tạo điểm số, số vòng luyện, thời gian hoặc biên bản vấn đáp chưa có căn cứ.

Không yêu cầu hai thành viên luyện lại chỉ để tạo hồ sơ nếu họ đã thực hiện. Tuy nhiên, có thể đề xuất tự kiểm tra kiến thức trước buổi vấn đáp chính thức.

## 7. Xác minh lại yêu cầu của giảng viên

### Yêu cầu 1 – Sanitizer

- Kiểm tra minh chứng ASan, UBSan và LSan.
- Kiểm tra cờ biên dịch và liên kết.
- Kiểm tra executable và thư viện sanitizer.
- Kiểm tra stdout, stderr và exit code.
- Kiểm tra kết quả 81 test.
- Kiểm tra kết quả chạy thực nghiệm.
- Kiểm tra SHA-256.
- Kiểm tra mục W3-03 trong Evidence_Index.
- Bảo đảm sai sót về minh chứng tuần 3 đã được xử lý.

### Yêu cầu 2 – Windows

Sử dụng minh chứng Windows thực tế do Nhân tạo trong lần chạy ngày 26/12/2026.

Đường dẫn dự án đã biết:

`C:\Users\NHAN\Downloads\Bloom-Filter-GitHub-Week3`

Thư mục minh chứng:

`results/week4/windows/nhan/run_20261226_221753`

Các kết quả đã được ghi nhận từ lần chạy:

- GCC 16.2.0.
- 0 cảnh báo biên dịch.
- 81/81 test PASS.
- 80 lượt thực nghiệm.
- 80/80 dòng khớp Linux ở các trường được đối chiếu.
- 20/20 dòng Hash Comparison khớp.
- 16/16 dòng Benchmark khớp ở các trường được đối chiếu.
- 6/6 dataset digest khớp.
- False Negative bằng 0.
- 14 file được tính SHA-256.
- ALL CHECKS PASSED.
- Exit code: 0.

Đối chiếu lại các thông tin này với file thực tế trước khi đưa vào báo cáo.

Ưu tiên sử dụng minh chứng đã tích hợp từ phiên làm việc trước. Không yêu cầu Nhân gửi lại nếu Claude đã có đầy đủ file gốc.

### Yêu cầu 3 – Giờ công

- Ghi nhận Nhân 15 giờ.
- Ghi nhận Luân 15 giờ.
- Tổng cộng 30 giờ công.
- Ghi nhận xác nhận cá nhân và xác nhận của nhóm.
- Tận dụng minh chứng thực tế còn tồn tại.

Phân biệt rõ trạng thái công việc đã được sinh viên xác nhận với trạng thái minh chứng đã đáp ứng đầy đủ yêu cầu giảng viên.

Nếu minh chứng về thời lượng vẫn chưa đầy đủ, công khai giới hạn này trong báo cáo thay vì tuyên bố yêu cầu đã được xác minh hoàn toàn.

## 8. Kiểm định độc lập toàn bộ dự án

Thực hiện kiểm tra cuối cùng:

- Tính đúng đắn của mã nguồn.
- Kết quả toàn bộ test.
- Tính toàn vẹn của log.
- Kết quả Windows.
- Kết quả Linux.
- Kết quả Sanitizer.
- Kết quả thực nghiệm tuần 2 và tuần 3.
- Tính nhất quán của CSV và biểu đồ.
- Công thức toán học.
- Độ phức tạp thuật toán.
- Phân tích bộ nhớ.
- Kết luận về Standard và Mixed.
- Parity Effect.
- Early Exit.
- FPR lý thuyết và thực nghiệm.
- Optimal k.
- Nguồn dataset.
- Tính tái lập.
- Minh chứng đóng góp cá nhân.
- Khai báo sử dụng AI.

Không chạy lại toàn bộ thực nghiệm nếu kết quả hiện có đã được xác minh và mã nguồn không thay đổi.

Không tăng số lượng tài liệu, test hoặc báo cáo một cách hình thức.

## 9. Hoàn thiện tất cả tài liệu

Cập nhật và đồng bộ:

- Week4_Report.md
- Week4_Report.docx
- Week4_Report.pdf
- Final_Report.md
- Final_Report.docx
- Final_Report.pdf
- Requirement_Traceability_Matrix.md
- Lecturer_Feedback_Response.md
- Evidence_Index.md
- Hours_Log.csv
- Hours_Summary.md
- PROJECT_PROGRESS.md
- Final_Quality_Gate.md
- AI_Usage_Log.md
- AI_DECLARATION_WEEK4.md
- WEEK4_SUBMISSION_CONTENT.md
- CHECKLIST_NHAN_WEEK4.md
- CHECKLIST_LUAN_WEEK4.md
- CHECKPOINT_WEEK4.json
- README.md

Giữ nhất quán các thông tin về:

- Họ tên.
- MSSV.
- Vai trò.
- Đóng góp cá nhân.
- Tổng giờ công.
- Kết quả kiểm thử.
- Minh chứng.
- Git commit.
- SHA-256.
- Các giới hạn chưa xác minh.

Loại bỏ các placeholder không còn cần thiết.

Kiểm tra chính tả và cách trình bày báo cáo.

Render và mở lại file PDF để kiểm tra từng trang, bảng biểu, công thức, hình ảnh và mục lục.

## 10. Hoàn thiện gói nộp

Chuẩn bị một bộ hồ sơ nộp bài thống nhất, gồm:

- Báo cáo tuần 4.
- Báo cáo tổng kết toàn dự án.
- Mã nguồn C++17.
- Test suite.
- Script build và kiểm thử.
- Kết quả thực nghiệm.
- Minh chứng Sanitizer.
- Minh chứng Windows.
- SHA256SUMS.
- Evidence Index.
- Hồ sơ đóng góp của Nhân.
- Hồ sơ đóng góp của Luân.
- Hồ sơ giờ công.
- Khai báo sử dụng AI.
- Nội dung điền vào hệ thống nộp bài.
- Hướng dẫn tái lập kết quả.

Chỉ đặt tên Bloom-Filter-Week4-Final-Package.zip nếu các điều kiện bắt buộc để hoàn tất đã được đáp ứng.

Nếu chỉ còn giới hạn về minh chứng giờ công, chuẩn bị gói đầy đủ để Nhân và Luân kiểm tra và quyết định cách trình bày trung thực với giảng viên; không gắn nhãn đã đáp ứng đầy đủ yêu cầu nếu chưa có căn cứ.

Tính SHA-256 của ZIP và giải nén thử để kiểm tra.

Không đóng gói các file cache, build directory, dữ liệu dư thừa hoặc bản sao không cần thiết.

## 11. Git và GitHub

Kiểm tra trạng thái branch week4 mới nhất.

Bảo toàn các commit và tag tuần 1, tuần 2, tuần 3.

Nếu Claude đã tạo bundle mới, cung cấp:

- Tên file bundle chính xác.
- Đường dẫn lưu trữ.
- Commit HEAD đầy đủ.
- SHA-256 của bundle.
- Hướng dẫn sao lưu minh chứng Windows.
- Lệnh git fetch.
- Lệnh git merge --ff-only.
- Lệnh git push origin week4.
- Lệnh xác minh commit trên GitHub.

Không force-push.

Không yêu cầu Nhân nạp lại bundle cũ nếu phiên bản mới hơn đã được tích hợp.

Nếu GitHub đã có commit mới nhất, không yêu cầu push lại.

## 12. Yêu cầu chất lượng và tính trung thực

- Không bịa đặt minh chứng.
- Không tự tạo giờ công chi tiết.
- Không thay đổi kết quả thực nghiệm để làm đẹp báo cáo.
- Không tạo xác nhận giả của sinh viên.
- Không nhận công việc của AI thành công việc của sinh viên.
- Không tự đánh dấu giảng viên đã duyệt.
- Không xóa dữ liệu gốc.
- Không sửa lịch sử Git đã công bố.
- Không sử dụng dịch vụ trả phí.
- Không lưu dữ liệu trùng lặp gây đầy bộ nhớ.

Ghi nhận đầy đủ công sức thực tế theo xác nhận của hai thành viên, đồng thời phân biệt những nội dung AI có thể kiểm chứng độc lập.

## 13. Báo cáo bàn giao cuối cùng

Sau khi hoàn thiện, cung cấp một bản bàn giao bằng tiếng Việt gồm:

1. Các yêu cầu của giảng viên và trạng thái.
2. Công việc của Nguyễn Trọng Nhân.
3. Công việc của Phan Văn Hải Luân.
4. Tổng giờ công: 30 giờ.
5. Kết quả kiểm thử.
6. Kết quả Sanitizer.
7. Kết quả Windows.
8. Kết quả thực nghiệm.
9. Danh sách file hoàn chỉnh.
10. Vị trí gói nộp.
11. SHA-256.
12. Commit cuối cùng.
13. Trạng thái GitHub.
14. Những giới hạn về minh chứng còn tồn tại.
15. Chính xác những thao tác mà Nhân và Luân còn phải thực hiện trước khi nộp.

Ưu tiên hoàn thành tất cả công việc kỹ thuật và tài liệu ngay trong phiên hiện tại.

Không chỉ đưa ra kế hoạch. Hãy trực tiếp thực hiện, kiểm tra, cập nhật file và đóng gói.

BẮT ĐẦU HOÀN THIỆN TOÀN BỘ DỰ ÁN.