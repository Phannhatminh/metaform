# 05. Suy luận và version

`Log`, Inference và versioning chưa được thiết kế lại theo `FactStore`. Danh sách ở [tài liệu 08](08-ke-hoach-build.md#những-phần-bị-factstore-ảnh-hưởng).

## Mỗi fact được ghi vì một lý do

Fact chỉ được ghi khi có luồng lập luận dẫn tới việc ghi nó. Mỗi thao tác ghi được track theo lý do:

```
s ∈ Applicable                  -- s: nếu x ∈ GiámĐốc thì x ∈ ĐượcKý
A ∈ GiámĐốc
A ∈ ĐượcKý                      -- ghi vì s và A ∈ GiámĐốc
```

Lý do của `s ∈ Applicable` cũng được xử lý như của mọi fact khác.

**Thêm fact hay luật mới** thì chưa tính ra gì thêm.

**Xoá một lý do** thì fact được ghi bởi lý do đó bị xoá theo, vì luồng lập luận ra nó không còn hợp lệ. Giả sử `F` được ghi vì `R1`, và nó
cũng đúng vì `R2`. Xoá `R1` thì `F` vẫn bị xoá. Muốn có lại `F` thì phải có luồng lập luận đi từ `R2` đến `F`.

Còn khi `F` đã được ghi vì cả `R1` lẫn `R2`, thì xoá `R1` chưa làm mất `F` (chủ dự án chốt 24/12). Thiết kế và cách làm thì chưa bàn.

**Đặt giả định** là ghi fact đó ra rồi suy luận từ nó. Rút giả định thì những fact ghi vì nó mất theo.

## Lý do nằm ở `Log`

Tri thức vào qua file `.mtx` hay qua API thì lý do cũng được lưu ở `Log`, theo từng thao tác ghi. Agent đọc `Log` là đủ hình dung về lý
do, không cần đưa lý do vào ontology.

Khi cần suy luận về chính lý do thì agent tự dựng nó thành entity. Muốn chạy nó thì vẫn phải nằm trong khuôn khổ của một cái lý khác.
Đằng nào cũng không mô hình hoá hết được. Chủ dự án gọi đây là tiên đề **"stop the bullshitting and just do the fucking thing"**.

## Một bước suy luận

LLM viết bước ra, Inference kiểm. Ba điều cần kiểm, viết theo `FactStore`, là **(đề xuất)**:

1. Luật được dùng có đang thuộc `Applicable` không.
2. Từng tiền đề có trong `FactStore` không.
3. Kết luận có đúng là thứ luật cho ra không.

Đúng hết thì kết luận được ghi. Sai một chỗ thì báo lỗi.

**Áp luật bằng cách nào (mở)**, tính lúc build. Hai hướng chủ dự án nêu:

- thuật toán xử lý ở bên ngoài;
- một hệ tiên đề để suy luận thẳng trên cấu trúc AST được dựng trong ontology.

## Khi một file được sửa

Những file import nó được compile lại, và chỉ những kết luận dựa vào phần bị sửa mới mất hiệu lực.

Lần sửa file đi theo đường ghi chung ở [tài liệu 02](02-kien-truc.md): giữ khoá, kiểm, ghi database, Ontology nhận.

Các bước chi tiết thì **(mở)**. Đề xuất [19/12](../notes/2026-12-19-de-xuat-versioning.md) được viết khi chưa có `FactStore`, với lý do
nằm trong Tuple và file nằm trong database, nên không dùng nguyên được nữa.

## Version

**Khi `Applicable` đổi thì `FactStore` tính lại được** (chủ dự án nói 23/12), vì mỗi thao tác ghi fact đều được track theo lý do. Chuyện
này xảy ra lúc hệ đang chạy và tri thức bị sửa, không liên quan tới việc nạp từ database.

Mọi ý tưởng còn lại về versioning tạm thời đều là **(đề xuất)**, theo lời chủ dự án ngày 22/12, kể cả những điểm ghi chú 19/12 xếp vào
mục "đã chốt":

- Lý do được version cùng với fact, để hỏi được "ở version vₖ, hệ tin q vì sao".
- Theo ý tưởng của Tables cũ, version và thay đổi là fact nằm trong ontology.
- Lịch sử của file giữ bằng diff so với bản trước, hoặc giao cho git.

**Nguồn:** [23/12, FactStore](../notes/2026-12-23-factstore.md), [19/12, versioning](../notes/2026-12-19-de-xuat-versioning.md),
[17/12, mục 8](../notes/2026-12-17-kien-truc-he-thong.md), [18/12, import](../notes/2026-12-18-compile-va-import.md),
[18/12, lazy](../notes/2026-12-18-metaform-lazy.md), [22/12, kiến trúc tổng thể](../notes/2026-12-22-kien-truc-tong-the.md).
