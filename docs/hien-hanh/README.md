# Bộ tài liệu hiện hành của Metaform

**Cập nhật lúc:** 2026-12-24 CST. Claude gom từ toàn bộ ghi chú trong [docs/notes](../notes/) theo yêu cầu của chủ dự án.

Các ghi chú được viết qua nhiều phiên bản của dự án, nên có nhiều chỗ đã bị thay. Bộ này chỉ ghi những gì **đang đúng**.
Ghi chú cũ được giữ nguyên để tra lịch sử, kể cả [bản tổng hợp 22/12](../notes/2026-12-22-tong-hop.md). Khi ghi chú và bộ này nói khác nhau thì theo bộ này.

## Các tài liệu

| Tài liệu | Nội dung |
|---|---|
| [01. Mục đích](01-muc-dich.md) | Metaform để làm gì, khác Mudop và BMMDL ở đâu |
| [02. Kiến trúc](02-kien-truc.md) | Sơ đồ, việc của từng phần, graph trong bộ nhớ, đường đọc, đường ghi, database |
| [03. Không gian và entity](03-khong-gian-va-entity.md) | Không gian, fact, `thuộc_về`, entity dựng sẵn, statement, các kiểu entity, `EntityId` |
| [04. File, import và lý thuyết](04-file-import-ly-thuyet.md) | Đơn vị compile, handle, import, dùng lại lý thuyết |
| [05. Suy luận và version](05-suy-luan-va-version.md) | Fact và lý do, một bước suy luận, khi sửa file, version |
| [06. Góc nhìn](06-goc-nhin.md) | Projection, `equals`, tài liệu như một view |
| [07. Ví dụ mô hình hoá](07-vi-du-mo-hinh-hoa.md) | Năm tình huống, mỗi cái có bản mô hình hoàn chỉnh |
| [08. Hiện trạng và kế hoạch build](08-ke-hoach-build.md) | Đã code gì, tiếp theo là gì |
| [09. Những điều còn mở](09-con-mo.md) | Mọi câu hỏi chưa có câu trả lời |

## Cách đọc

- Câu không ghi gì thêm: chủ dự án đưa ra, hoặc đã chốt.
- **(đề xuất)**: Claude đề xuất, chủ dự án chưa duyệt.
- **(đang nghĩ)**: hướng chủ dự án nghiêng về, chưa phải quyết định.
- **(mở)**: chưa có câu trả lời. Danh sách đầy đủ ở tài liệu 09.

Cú pháp trong mọi đoạn mã chỉ để minh hoạ. Cú pháp thật chưa được quyết.

## Những gì trong ghi chú cũ đã bị thay

| Ghi chú cũ nói | Giờ là | Xem |
|---|---|---|
| Thư mục và dự án tên `self_rebuild` | `metaform` | |
| `TBLS.Entities` là một tầng riêng (03/12, 17/12, 19/12) | Là `EntityStore`, một phần trong `TBLS.Ontology` | 02 |
| `TBLS.Runtime` giữ tập được phép áp dụng và log (03/12, 17/12) | `TBLS.Ontology` giữ. Runtime chỉ điều phối | 02 |
| `Applicable` là một phần của Ontology, đứng ngang `Log` (22/12) | Là một tập hợp trong thế giới. `s ∈ Applicable` là một fact trong `FactStore` | 02, 03 |
| Mệnh đề giữ mọi lý do của nó, còn một lý do thì vẫn đứng (17/12, 18/12, 22/12) | Xoá lý do nào thì fact ghi bởi lý do đó mất theo | 05 |
| Lý do nằm trong một bước viết thành Tuple (19/12) | Lý do nằm ở `Log`, theo từng thao tác ghi | 05 |
| Mệnh đề và luật viết bằng Tuple, như `(Mem, x, S)` (03/12, 19/12) | Statement theo hướng AST. Fact là cặp `x ∈ S` | 03 |
| Text và diff của file được lưu vào database (19/12, 22/12) | Database lưu entity và fact | 02 |
| Database là SQLite (đề xuất 22/12) | Graph database, qua `DatabaseAdapter`. SQLite có thể là một adapter khác | 02 |
| Dữ liệu chỉ ghi thêm, không xoá (22/12) | Chỉ còn đúng với entity. Fact thì xoá được | 02 |
| Inference đọc trạng thái, kiểm, rồi tự ghi kết quả vào (17/12, 22/12) | Inference chỉ kiểm. Database ghi xong thì Ontology mới nhận | 02 |
| Không gian lồng nhiều tầng dưới một không gian gốc (17/12) | Mỗi không gian là một thế giới riêng | 03 |
| Không gian con dùng được tri thức của không gian bao ngoài, và ghi nó dùng bản nào (17/12) | Không còn, vì không gian không lồng nhau | 03 |
| So hai không gian bằng cách tạo không gian thứ ba import cả hai (17/12) | Không còn, vì không gian không lồng nhau | 03 |
| Một hướng thử của LLM là một không gian con (17/12) | Không cần không gian riêng. Đặt giả định rồi suy luận từ đó, rút giả định thì những fact ghi vì nó mất theo | 05 |
| Tuple thuộc không gian sâu nhất trong các thành phần (17/12) | Mọi thành phần của Tuple cùng một không gian | 03 |
| Value là một trong ba kiểu entity, luôn ở không gian gốc (17/12) | Code hiện có hai kiểu, Declared và Tuple. Có thêm Value không là câu hỏi mở | 03 |
| "Thuộc" là quan hệ gốc, không phải một entity (bản `logic_execution_engine`, 20/03) | `thuộc_về` là một quan hệ bình thường, thuộc `REL` và `SET` | 03 |
| Module tách khỏi file, một module trải trên nhiều file (17/12) | Đơn vị compile là file | 04 |
| Các luật chia module: mỗi thư mục là một không gian, tri thức dùng chung đặt ở không gian ngoài, mỗi module một đường ghi (17/12) | Không còn, vì dựa trên module và không gian lồng nhau | 04 |
| Cần module nào thì import thẳng module đó (17/12) | Import thấy bắc cầu | 04 |
| Kho có xoá entity không, để chủ dự án quyết (19/12) | Entity đã lưu thì không xoá | 03 |
| Phép so Tuple và lỗi `TupleTooShort` nằm ở MetaModel (19/12) | Thuộc `EntityStore` | 08 |
| Ghi vào Ontology trước, thỉnh thoảng lưu xuống database (bàn 22/12) | Ghi database trước | 02 |
| `equals` nối entity chung với ba entity của ba bên (21/12, mục 1) | Projection cho hình dung, `equals` chỉ giữa các entity gốc | 06 |
