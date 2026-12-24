# 24/12/2026: Cách K dựng bản đặc tả

Chủ dự án muốn học theo **cách làm** của K, không lấy nội dung đặc tả của K. Cách xây test của K và Mudop ở
[ghi chú về requirement và test](2026-12-24-cach-xay-requirement-va-test.md).

**Nguồn:** `K-Dac-ta-C1-C9.md`, `K-Dac-ta-Ra-soat-R1.md`, `K-Dac-ta-Ra-soat-R2.md`, `K-Dac-ta-Z3.md` trong repo `onto2`, nhánh `kf-nhanh`,
commit `153f98c`.

## Một đặc tả lõi, thêm dần các tài liệu bổ sung

K không viết một bản đặc tả lớn rồi thôi. Có một đặc tả lõi, rồi mỗi vòng làm việc thêm một tài liệu có phạm vi hẹp: C1–C9, R1, R2, Z3.

- Tài liệu mới nói khác thì nó thay chỗ cũ.
- Tài liệu mới không nói tới thì bản cũ giữ nguyên.

## Một vòng đi như thế nào

Các bước này do Claude ghép lại từ các tài liệu trên. K không có chỗ nào viết sẵn quy trình này.

1. **Gom nguồn.**
   - C1–C9 lấy từ một bản phân tích các hướng đi.
   - R1 lấy từ một đợt rà soát: chạy test nhiều kiểu, thử ngẫu nhiên, cố ý cài lỗi, đọc code độc lập.
   - R2 lấy từ ba chỗ hở của R1.
2. **Chốt phạm vi.** Mỗi việc có một mã, kèm câu nói rõ cái gì nằm ngoài.
3. **Phán quyết chỗ mơ hồ.** Ghi phương án được chọn và hệ quả. Ví dụ ở C3, họ giữ nguyên hành vi và công bố nó thành điều kiện, không sửa code.
4. **Viết từng mục theo khuôn** ở phần dưới.
5. **Chốt cách kiểm và cổng nghiệm thu** trước khi làm.
6. **Làm, rồi sửa lại đặc tả.** Chỗ nào làm khác thì sửa ngay tại mục đó, và ghi ở cuối tài liệu: bản chốt nói gì, lõi làm gì, vì sao.

## Khuôn của một mục

| Phần | Trả lời câu hỏi |
|---|---|
| Hiện trạng | Vì sao cần quy định này |
| Quy định | Điều gì phải đúng |
| Giới hạn được công bố, nếu có | Điều gì biết là chưa làm được, hoặc cố ý không làm |
| Ca kiểm thử | Làm sao biết quy định đúng |

Mục về tính năng mới, như ở C1–C9, thường không có phần hiện trạng.

**Ví dụ: mục Q6 trong R1** (tóm lại)

| Phần | Nội dung |
|---|---|
| Hiện trạng | Kịch bản có `g1`, `g2`, thêm `g3`. Bỏ `g2` rồi thêm một tiền đề nữa thì nó cũng nhận `g3`. Rút `g3` sẽ trúng nhầm tiền đề mới |
| Quy định | Số mới là số lớn nhất **từng dùng** cộng một, tính cả những tiền đề đã rút và trong lịch sử |
| Ca Q6-1 | Làm đúng chuỗi trên. Tiền đề mới phải là `g4`, và rút `g3` chỉ rút tiền đề cũ |
| Ca Q6-2 | Thêm `g3`, rút `g3`, thêm tiền đề khác. Tiền đề mới phải là `g4` |

## Bố cục của cả tài liệu

Theo R1, bản đầy đủ nhất:

1. Nguồn và phạm vi
2. Bất biến
3. Các mục, xếp theo từng phần của hệ thống
4. Những gì quyết định giữ nguyên
5. Cách kiểm thử và cổng nghiệm thu
6. Thay đổi mà bên gọi cần biết
7. Điều chỉnh sau khi chốt

## Chưa biết

Chưa thấy file đặc tả lõi v0.1 trong repo. Các tài liệu khác chỉ nhắc rằng nó đã qua ba vòng phản biện, tới bản rev 96. Vì vậy chưa biết bản gốc
được dựng thế nào.
