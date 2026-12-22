# Tuần 3: Bảng số giờ làm việc theo thành viên

Thầy yêu cầu từ tuần 3 ghi giờ chi tiết cho cả Nhân và Luân.

Trạng thái: **ĐÃ XÁC NHẬN (giờ ước tính thực tế)**. Ngày 22/12/2026 nhóm xác nhận:

- Tổng thời gian nghiên cứu và làm việc thực tế ước tính: Nhân khoảng 15 giờ, Luân khoảng 16 giờ, nhóm khoảng 31 giờ công.
- Cách chia giờ theo từng việc dưới đây gần đúng với thực tế (nhóm xác nhận).
- Nhóm không ghi ngày, giờ bắt đầu và giờ kết thúc của từng việc, nên bảng không có các cột đó. Đây là số giờ ước tính, không phải nhật ký chấm công.
- Luân xác nhận thông qua Nhân.

Phân biệt công việc:

- Claude (AI) viết mã nguồn, test, script, biểu đồ và tài liệu tuần 3, và chạy các lần kiểm tra trên Linux. Thời gian của AI không tính vào bảng giờ.
- Giờ của Nhân và Luân là thời gian nghiên cứu thuật toán, đọc và rà soát mã nguồn, chạy kiểm thử, đối chiếu kết quả, trao đổi với nhau và luyện giải thích.

## Nguyễn Trọng Nhân – Core Algorithm (khoảng 15 giờ)

| Mã | Nội dung công việc của sinh viên | Giờ (ước tính) | Kết quả theo xác nhận của nhóm | Phần AI đã làm |
|---|---|---|---|---|
| N1 | Xem lại mã nguồn và kết quả tuần 2 | 2 | Đã đọc lại module Experiment và kết quả tuần 2 | Chạy baseline 71/71 |
| N2 | Phân tích và cùng Luân trao đổi về chiến lược băm mặc định | 2 | Đã nghiên cứu căn cứ chọn Mixed | Hash_Strategy_Decision.md, biểu đồ 02 và 03 |
| N3 | Nghiên cứu cơ chế đọc và tích hợp dữ liệu thực tế | 4 | Đã đọc và kiểm tra Loadwordlist, Splitwords, menu 9 | RealDataset.h/.cpp, lựa chọn dữ liệu thật trong console |
| N4 | Nghiên cứu luồng chạy chương trình bloom_week3 | 3 | Đã đối chiếu kết quả chương trình với số liệu thực nghiệm tuần 3 | tools/week3_experiments.cpp |
| N5 | Kiểm tra các chức năng và chạy bộ kiểm thử | 2 | Đã kiểm tra các chức năng và chạy test; kết quả phù hợp | Bộ test 81, script Windows |
| N6 | Luyện giải thích thuật toán, mã nguồn, kết quả cùng Luân | 2 | Đã luyện, không nhìn tài liệu | Oral_Defense_Nhan_Week3.md |
| | **Tổng** | **15** | | |

## Phan Văn Hải Luân – Testing and Analysis (khoảng 16 giờ)

| Mã | Nội dung công việc của sinh viên | Giờ (ước tính) | Kết quả theo xác nhận của nhóm | Phần AI đã làm |
|---|---|---|---|---|
| L1 | Nghiên cứu nguồn gốc bộ dữ liệu thực tế | 3 | Đã nghiên cứu nguồn, phiên bản, giấy phép, SHA-256 | data/README.md, Real_Dataset.md, get_real_dataset.py |
| L2 | Nghiên cứu tiền xử lý và cách chia Members/Non-members | 3 | Đã nghiên cứu quy tắc làm sạch, tính duy nhất, không giao nhau | Loadwordlist, Splitwords, file kiểm tra dữ liệu |
| L3 | Rà soát test case | 2 | Đã đọc và kiểm tra T70-T79 | Test T70-T79, Week3_Tests_Guide.md |
| L4 | Cùng Nhân chạy test và kiểm chứng kết quả | 3 | Đã đối chiếu kết quả thuật toán với thực nghiệm; kết quả phù hợp | Kết quả Linux trong results/week3 |
| L5 | Phân tích FPR, FNR, TP, TN, FP, FN, biểu đồ, so sánh tuần 2 và tuần 3 | 3 | Đã nghiên cứu kết quả phân tích và biểu đồ | make_week3_charts.py, 4 biểu đồ |
| L6 | Luyện giải thích thuật toán, mã nguồn, kết quả cùng Nhân | 2 | Đã luyện, không nhìn tài liệu | Oral_Defense_Luan_Week3.md |
| | **Tổng** | **16** | | |

## Tổng nhóm

- Nhân khoảng 15 giờ + Luân khoảng 16 giờ = khoảng 31 giờ công (ước tính thực tế, đã xác nhận).
- Chưa có kết quả vấn đáp chính thức do thầy đánh giá.
