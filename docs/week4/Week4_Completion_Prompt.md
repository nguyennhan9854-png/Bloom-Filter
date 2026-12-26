# HOÀN THIỆN VÀ KIỂM ĐỊNH CUỐI CÙNG DỰ ÁN BLOOM FILTER – TUẦN 4

## I. Thông tin dự án

- Đề tài: Bloom Filter for Approximate Membership.
- Giảng viên hướng dẫn: Huỳnh Xuân Phụng.
- Nguyễn Trọng Nhân – MSSV 25110047.
- Phan Văn Hải Luân – MSSV 25110040.
- Repository: https://github.com/nguyennhan9854-png/Bloom-Filter
- Nhánh thực hiện: week4.

Tiếp tục từ checkpoint tuần 4 hiện tại. Không làm lại những công việc đã hoàn thành và kiểm chứng hợp lệ.

## II. Xác nhận chính thức từ hai thành viên

### 1. Nguyễn Trọng Nhân

Nhân xác nhận:

- Đã trực tiếp thực hiện các công việc được phân công trong tuần 4.
- Đã trực tiếp chạy script thu thập minh chứng Windows trên máy tính cá nhân.
- Đã kiểm tra toàn bộ kết quả kiểm thử, thực nghiệm và đối chiếu với Linux.
- Đã tự kiểm tra log Windows và SHA-256, xác nhận kết quả hợp lệ.
- Đã nghiên cứu, rà soát mã nguồn, thuật toán, chiến lược băm và kết quả thực nghiệm cùng Luân.
- Đã luyện tập giải thích thuật toán, mã nguồn và kết quả để chuẩn bị vấn đáp cùng Luân.
- Tổng thời gian làm việc thực tế trong tuần 4: 15 giờ.
- Trong quá trình làm việc, Nhân quên chụp lại một số minh chứng về thời gian làm việc.
- Nhân xác nhận tính trung thực và chịu trách nhiệm cá nhân về những thông tin đã cung cấp.

### 2. Phan Văn Hải Luân

Theo xác nhận của nhóm, Luân đã:

- Trực tiếp nghiên cứu và thực hiện các công việc tuần 4 cùng Nhân.
- Rà soát thuật toán, mã nguồn, dữ liệu, phương pháp thực nghiệm và kết quả.
- Cùng Nhân phân tích chuyên sâu các minh chứng kỹ thuật và đối chiếu tính hợp lý của kết quả.
- Cùng Nhân kiểm tra các nội dung cần hoàn thiện trước khi nộp.
- Tham gia luyện tập vấn đáp, trao đổi câu hỏi, phản biện và thống nhất cách giải thích kết quả.
- Xác nhận tổng thời gian làm việc thực tế trong tuần 4 là 15 giờ.

Không tự suy diễn rằng Luân đã chạy Windows trên máy riêng nếu chưa có log chứng minh.

### 3. Xác nhận chung của nhóm

- Nhân: 15 giờ.
- Luân: 15 giờ.
- Tổng cộng: 30 giờ công.
- Hai thành viên đã phối hợp nghiên cứu, kiểm tra và luyện tập vấn đáp cùng nhau.
- Hai thành viên xác nhận đã rà soát kỹ lưỡng và nhận thấy kết quả cuối cùng hợp lý.
- Không đồng nhất xác nhận của sinh viên với kết quả kiểm định độc lập của AI hoặc kết quả đánh giá chính thức của giảng viên.

## III. Tích hợp minh chứng Windows thực tế của Nhân

Kiểm tra thư mục dự án trên máy Windows:

`C:\Users\NHAN\Downloads\Bloom-Filter-GitHub-Week3`

Thư mục minh chứng:

`results\week4\windows\nhan\run_20261226_221753`

Nếu không truy cập được, tìm file `Nhan_Week4_Windows_Evidence.zip` trong Downloads hoặc yêu cầu Nhân cung cấp thư mục minh chứng gốc.

Kết quả hiển thị trên Terminal của Nhân:

- Ngày thực hiện: 26/12/2026.
- Thời điểm ghi nhận trước khi chạy: 22:17:34.
- Mã thư mục lần chạy: run_20261226_221753.
- Compiler: GCC 16.2.0, MSYS2.
- Warnings: 0.
- Tests: 81/81 PASS.
- Thực nghiệm tuần 3: 80 lượt.
- Kết quả thực nghiệm: 80/80 dòng khớp Linux ở khóa và các cột xác định.
- Hash comparison: 20/20 dòng khớp.
- Benchmark: 16/16 dòng khớp ở các cột được đối chiếu.
- Dataset digests: 6/6 khớp.
- Số dòng có FN lớn hơn 0: 0.
- Thời gian chạy bloom_week3: 5,7 giây.
- Files hashed: 14.
- RESULT: ALL CHECKS PASSED.
- Exit code: 0.

Thực hiện:

- Đọc toàn bộ file minh chứng gốc.
- Tính lại SHA-256 của từng file và đối chiếu với SHA256SUMS.txt.
- Kiểm tra đủ 14 file được khai báo.
- Kiểm tra nội dung log, thông tin compiler, mã commit, exit code và các file CSV.
- Kiểm tra kết quả đối chiếu Windows với Linux.
- Phân biệt các cột xác định với các thông số phụ thuộc máy tính.
- Giữ nguyên nội dung minh chứng gốc.
- Cập nhật Evidence Index và báo cáo tuần 4 sau khi xác minh thành công.

Không chạy lại Windows nếu minh chứng hiện có đầy đủ và hợp lệ.

## IV. Hoàn thiện giờ công tuần 4

Cập nhật tổng giờ công:

| Thành viên | Tổng giờ công |
|---|---:|
| Nguyễn Trọng Nhân | 15 giờ |
| Phan Văn Hải Luân | 15 giờ |
| Tổng cộng | 30 giờ |

Rà soát các nguồn minh chứng thực tế hiện có:

- Log Windows.
- Thời gian bắt đầu và kết thúc được ghi trong log.
- Lịch sử Git.
- Lịch sử chỉnh sửa tài liệu.
- Lịch sử thực hiện công việc và trao đổi của nhóm nếu có thể truy cập.
- Các file kết quả và minh chứng kỹ thuật.

Tận dụng những dữ liệu này để bổ sung nhật ký giờ công.

Phân biệt rõ:

- Thời gian có minh chứng cụ thể.
- Thời gian do thành viên trực tiếp xác nhận nhưng chưa có minh chứng đầy đủ.

Không tự tạo ngày giờ bắt đầu, kết thúc, ảnh chụp hoặc phân bổ thời gian chi tiết khi chưa có căn cứ.

Nếu Hours_Log.csv không hỗ trợ ghi giờ tự khai, bổ sung bảng xác nhận riêng và giải thích rõ giới hạn.

Không đánh dấu yêu cầu giờ công của giảng viên là hoàn thành đầy đủ nếu chưa có đủ mốc thời gian hoặc bằng chứng cụ thể.

## V. Cập nhật phần luyện tập vấn đáp

Ghi nhận hai thành viên đã xác nhận:

- Đã luyện tập vấn đáp cùng nhau.
- Đã trao đổi và phản biện về thuật toán.
- Đã nghiên cứu cách giải thích mã nguồn.
- Đã phân tích và thống nhất cách giải thích kết quả thực nghiệm.
- Đã chuẩn bị cho buổi vấn đáp chính thức.

Cập nhật Mock_Oral_Defense.md và các checklist cá nhân theo xác nhận trên.

Không tự tạo điểm vấn đáp, thời gian luyện tập, số vòng luyện hoặc kết quả đánh giá chưa được cung cấp.

## VI. Kiểm tra lại ba yêu cầu chính thức của giảng viên

### Yêu cầu 1: Minh chứng Sanitizer

- Kiểm tra lại log ASan và UBSan đã sửa.
- Xác minh cờ biên dịch, bước link, thư viện sanitizer, stdout, stderr và exit code.
- Kiểm tra SHA-256 và Evidence Index.
- Bảo đảm không lặp lại vấn đề log sanitizer trùng nội dung log thông thường mà thiếu bằng chứng bật sanitizer.

### Yêu cầu 2: Minh chứng Windows

- Tích hợp lần chạy thực tế của Nhân ngày 26/12/2026.
- Xác minh đầy đủ log và SHA-256.
- Chỉ đánh dấu hoàn thành sau khi kiểm tra file gốc.

### Yêu cầu 3: Giờ công

- Ghi nhận Nhân 15 giờ, Luân 15 giờ.
- Bổ sung minh chứng thực tế có thể truy xuất.
- Công khai giới hạn đối với phần thời gian chưa có bằng chứng.
- Không biến xác nhận cá nhân thành minh chứng kỹ thuật đã được kiểm chứng.

## VII. Kiểm định toàn diện trước khi đóng gói

Kiểm tra:

- Mã nguồn và cấu hình build.
- Toàn bộ 81 test.
- Các kết quả thực nghiệm tuần 2 và tuần 3.
- Công thức FPR, FNR, k tối ưu và Early Exit.
- Sự nhất quán giữa CSV, biểu đồ, báo cáo và log.
- Tính toàn vẹn của minh chứng.
- Đường dẫn và liên kết trong tài liệu.
- Tính chính xác của phân công Nhân và Luân.
- Nguồn và quyền phân phối dữ liệu.
- Các giới hạn của thực nghiệm.
- Tính trung thực của khai báo AI.
- Chính tả, dàn trang, bảng biểu và chú thích hình.
- Không làm thay đổi các bản tuần trước đã được duyệt.

Không khẳng định kết quả hoàn hảo hoặc chính xác tuyệt đối nếu chưa có căn cứ kiểm chứng.

## VIII. Hoàn thiện tài liệu

Cập nhật các tài liệu liên quan, bao gồm:

- Week4_Report.md, DOCX và PDF.
- Final_Report.md, DOCX và PDF.
- Hours_Log.csv và bảng xác nhận giờ công.
- Evidence Index.
- Teacher Feedback Response.
- Requirement Traceability Matrix.
- PROJECT_PROGRESS.md.
- Mock_Oral_Defense.md.
- CHECKLIST_NHAN_WEEK4.md.
- CHECKLIST_LUAN_WEEK4.md.
- AI_Usage_Log.md.
- AI_DECLARATION_WEEK4.md.
- WEEK4_SUBMISSION_CONTENT.md.
- README.md.

Khai báo rõ vai trò hỗ trợ của Claude và ChatGPT GPT-6.2.

Ghi nhận các công việc thực tế do Nhân và Luân xác nhận, không nhận thay công lao của sinh viên và không quy công việc do AI tạo ra thành công việc độc lập của sinh viên.

## IX. Đóng gói và chuẩn bị nộp

- Chỉ sử dụng tên Bloom-Filter-Week4-Final-Submission.zip nếu các yêu cầu bắt buộc đã thực sự được đáp ứng.
- Nếu còn thiếu minh chứng bắt buộc, giữ trạng thái Review hoặc Pending Evidence và giải thích cụ thể.
- Tạo SHA-256 cho gói ZIP.
- Giải nén thử và kiểm tra khả năng build, chạy test từ gói.
- Không đóng gói file build, cache hoặc dữ liệu chưa rõ quyền phân phối.
- Tối ưu dung lượng, chỉ lưu những file cần thiết.
- Chuẩn bị commit và hướng dẫn Nhân tự push nhánh week4.
- Không tự push, merge, force-push hoặc nộp bài khi chưa được Nhân đồng ý.

## X. Báo cáo kết quả cuối cùng

Sau khi thực hiện, trả lời bằng tiếng Việt và trình bày:

1. Ba yêu cầu của thầy đã đáp ứng đến đâu.
2. Những công việc của Nhân đã được ghi nhận.
3. Những công việc của Luân đã được ghi nhận.
4. Kết quả kiểm tra Windows và SHA-256.
5. Tổng giờ công 30 giờ và mức độ có minh chứng.
6. Các lỗi phát hiện và đã sửa.
7. Danh sách tài liệu cập nhật.
8. Kết quả kiểm định và đóng gói.
9. Những giới hạn hoặc nội dung chưa xác minh.
10. Những việc thực sự còn cần Nhân và Luân trực tiếp thực hiện.

Ưu tiên hoàn thành tối đa công việc có thể thực hiện bằng AI. Không yêu cầu hai thành viên làm lại những công việc đã có minh chứng hợp lệ. Chỉ yêu cầu bổ sung khi thật sự cần thiết để đáp ứng yêu cầu của giảng viên.

Tuyệt đối không bịa đặt dữ liệu, kết quả kiểm thử, minh chứng, giờ công hoặc trạng thái hoàn thành.