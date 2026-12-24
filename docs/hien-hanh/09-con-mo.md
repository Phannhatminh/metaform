# 09. Những điều còn mở

## Entity và không gian

1. Có kiểu Value không, gồm những loại nào, là một kiểu có thẻ đánh dấu loại hay nhiều kiểu. Kèm theo là có cần kiểu Reference, trỏ tới thứ
   nằm ngoài hệ thống như một đoạn văn bản hay một URL, không (gợi ý của Claude ngày 03/12).
2. Statement dạng AST gồm những loại nút nào, và khi nào hai statement là một. Tính lúc build.
3. Tri thức nền như `And` và các luật logic có phải là file mà mỗi không gian tự import không. *Đã chốt
   24/12:* phải có `S ∈ SET` trước khi ghi `x ∈ S`. Còn mở là kiểm điều đó ở đâu, xem [tài liệu 03](03-khong-gian-va-entity.md#entity-dựng-sẵn).
4. Entity lỡ tạo trong một lần compile bị từ chối thì xử lý thế nào.

## File và import

5. Cú pháp của file `.mtx`.
6. Hai không gian cùng import một file thì "compile đúng một lần" nghĩa là gì.
7. Ai giữ bảng từ handle tới entity: kho, hay Compiler.
8. Khi `f` bỏ một handle mà `g` đang dùng: từ chối lần sửa, hay nhận và đánh dấu `g` là lỗi.
9. Handle của entity đã bị bỏ có được dùng lại không.

## Suy luận và version

10. Cú pháp của một bước suy luận và lý do của nó.
11. Áp luật bằng thuật toán bên ngoài, hay bằng một hệ tiên đề trên AST trong ontology. Tính lúc build.
12. *Đã chốt 24/12:* `F` đã được ghi vì cả `R1` lẫn `R2` thì xoá `R1` chưa làm mất `F`. Còn mở là thiết kế và cách làm.
13. Các bước chi tiết khi một file được sửa, gồm cả việc bước không hợp lệ trong chính `f` có làm cả lần sửa bị từ chối không.
14. Version được ghi lại thế nào: ở `Log`, hay là fact trong ontology. Tri thức thêm qua API được version thế nào.
15. Suy luận trên một version cũ chỉ được đọc, hay được ghi.
16. Thế giới thay đổi thì sửa thẳng fact cũ, hay thêm tri thức dạng "ở thời điểm (...) thì (...)".

## Góc nhìn

17. Projection là quan hệ mới chỉ là tạm.
18. Ai tạo ra một projection mới: LLM, người dùng, hay compiler.
19. Ai quyết định `equals` giữa hai entity gốc, và rút nó ra thế nào khi nhầm.
20. LLM dựa vào đâu để nhận ra φ_D là projection của φ.
21. Suy luận thay người khác thì tự chiếu mọi luật, hay chỉ luật có căn cứ là người đó biết.
22. `equals` giữa một thứ trong view và một thứ ngoài view có được phép không. Ví dụ TNHH cần nó, còn một đề xuất khác muốn báo lỗi.

## Mô hình hoá

23. Cách viết ví dụ "ông A được thăng chức do ông B duyệt". Chủ dự án chưa duyệt cách Claude viết, nên ví dụ này đang gác lại.

## Hệ thống

24. *Đã chốt 24/12:* dùng graph database LadybugDB, qua `DatabaseAdapter`. Còn mở là lưu thành những loại đỉnh, loại cạnh nào.
25. Các thao tác cụ thể của API.
26. Ai cấp mã không gian. Claude đề xuất Runtime.
27. Nhiều agent cùng làm việc mà không dẫm chân nhau thì nháp hoạt động thế nào. *Đã chốt 24/12:* entity tạo trong nháp khác mọi entity tạo ở
    ngoài nháp đó, xem [tài liệu 03](03-khong-gian-va-entity.md#entityid). Phần còn lại chưa làm.
    Bước đầu tiên là xác định yêu cầu, theo [ghi chú 24/12](../notes/2026-12-24-nhieu-agent-yeu-cau.md) (chủ dự án chốt 24/12).
