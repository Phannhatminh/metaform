# Kế hoạch build tiếp theo (2026-12-19)

**Ghi lúc:** 2026-12-19 14:10 CST. Claude đề xuất, chủ dự án duyệt trong phiên chat ngày 19/12.

Ghi chú trước là [2026-12-19-de-xuat-versioning.md](2026-12-19-de-xuat-versioning.md).

Kế hoạch chỉ gồm những phần không bị chặn bởi các quyết định còn mở. Thứ tự các tầng theo mục 4 của
[2026-12-17-kien-truc-he-thong.md](2026-12-17-kien-truc-he-thong.md).

## Giai đoạn 1. `TBLS.MetaModel`

Trước khi code, chủ dự án cần quyết bốn điểm:

1. Mã định danh entity có còn phần không gian không. Mục 6 của ghi chú 17/12 nói mã định danh gồm không gian và
   số thứ tự trong không gian. Ghi chú [2026-12-18-khong-gian-tam-thoi.md](2026-12-18-khong-gian-tam-thoi.md)
   nói không gian tạm thời là nhiều ontology tách biệt, và chưa chốt.
2. Value gồm những loại nào.
3. Value là một kiểu có thẻ đánh dấu loại, hay mỗi loại là một kiểu riêng.
4. Dùng design pattern nào để đi qua các kiểu entity.

Sau khi bốn điểm được quyết, phần code gồm:

- `EntityId`, theo điểm 1.
- Ba kiểu entity Declared, Value và Tuple. Tầng này định nghĩa kiểu và cách so hai entity với nhau: hai Value
  bằng nhau là một, hai Tuple cùng thành phần và cùng thứ tự là một. Việc dùng phép so đó để không tạo trùng
  entity thuộc về `TBLS.Entities`.
- Test cho các phép so ở trên, và cho lỗi `TupleTooShort` khi một Tuple có ít hơn 2 thành phần.

Giai đoạn này không đụng tới versioning.

## Giai đoạn 2. `TBLS.Entities`

Giai đoạn này chỉ bắt đầu sau khi chủ dự án quyết kho entity có xoá entity hay không. Câu hỏi đó gắn với
versioning. Những phần làm được dù quyết theo hướng nào:

- Tạo entity Declared ứng với một handle.
- Tạo Value và Tuple sao cho cùng cấu trúc thì trả về đúng entity đã có.
- Tra entity theo mã định danh.

## Từ giai đoạn 3 trở đi

Runtime, Inference, Compiler, Persistence và API chưa lên kế hoạch được. Các tầng này bị chặn bởi hai việc:
quyết định về versioning, và cú pháp của một bước suy luận.
