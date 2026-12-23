# 09. Những điều còn mở

## Entity và không gian

1. Có kiểu Value không, gồm những loại nào, là một kiểu có thẻ đánh dấu loại hay nhiều kiểu. Kèm theo là có cần kiểu Reference, trỏ tới thứ
   nằm ngoài hệ thống như một đoạn văn bản hay một URL, không (gợi ý của Claude ngày 03/12).
2. Mệnh đề được ghi xuống thành Tuple theo cách nào.
3. Tri thức nền như `And`, `SET` có phải là file mà mỗi không gian tự import không.
4. Entity lỡ tạo trong một lần compile bị từ chối thì xử lý thế nào.

## File và import

5. Cú pháp, và đuôi file là `.mfx` hay `.mfs`.
6. Hai không gian cùng import một file thì "compile đúng một lần" nghĩa là gì.
7. Ai giữ bảng từ handle tới entity: kho, hay Compiler.
8. Khi `f` bỏ một handle mà `g` đang dùng: từ chối lần sửa, hay nhận và đánh dấu `g` là lỗi.
9. Handle của entity đã bị bỏ có được dùng lại không.

## Suy luận và version

10. Cách viết một bước suy luận và lý do của nó.
11. `Applicable` là một tập chung cho cả Ontology, hay chia theo từng file.
12. Các thay đổi nằm ở `Log`, hay là fact trong ontology. `Log` ghi những gì.
13. Bước không hợp lệ trong chính `f` làm cả lần sửa bị từ chối, còn trong file import `f` thì không. Có giữ cách chia này không.
14. Tri thức thêm qua API nằm ở đâu trong tập nhìn thấy của các file, và được version thế nào.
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

24. Dùng database nào, và ghi thành những bảng nào.
25. Các thao tác cụ thể của API.
26. Ai cấp mã không gian. Claude đề xuất Runtime.
