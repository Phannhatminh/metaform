# 01. Mục đích

## Metaform để làm gì

Metaform là hạ tầng quản lý tri thức cho LLM và AI nói chung, tức là một knowledge layer. Nó tổ chức suy luận và tri thức về
bất cứ thứ gì, gồm cả hoạt động của doanh nghiệp, suy luận toán học hình thức, ...

Metaform thực thi suy nghĩ của LLM. Suy nghĩ đó có thể là cả một luồng suy luận đi qua một chứng minh toán học. Trong lúc
nghĩ, AI có thể tạo thêm entity để mô tả suy nghĩ của nó, chạy suy nghĩ đó, và lưu lại.

## Metaform lazy

Cơ chế không tự suy ra gì. Nó chỉ thực thi và kiểm những bước LLM viết ra. Thêm một fact hay một luật mới thì chưa có gì được tính
ra thêm: fact chỉ được ghi khi có luồng lập luận dẫn tới việc ghi nó. Khi một lý do bị xoá, fact được ghi bởi lý do đó mất theo.
Kết luận mới thì LLM tự nghĩ và viết thêm. Chi tiết ở [tài liệu 05](05-suy-luan-va-version.md).

## Metaform mô tả trạng thái

Metaform mô tả câu chuyện ở một trạng thái, ví dụ ông A là như này, ông B là như kia, luật đang là như này. Từ trạng thái đó,
nó cho phép trạng thái tiếp theo, ví dụ ông A được thăng chức do ông B duyệt.

## Khác Mudop

| | Metaform | Mudop |
|---|---|---|
| Thực thi | Suy luận | Điều hành |
| Nhắm đến | Tổ chức suy luận và tri thức về mọi thứ | Điều hành doanh nghiệp |

Mudop chính là thực tại của thế giới, và thực tại đó biểu diễn được vào trong Metaform. Metaform có God's eye hơn.

## Khác BMMDL, và học gì từ BMMDL

BMMDL là lõi của Mudop, nằm trong `mudop-core`.

**Giống** ở lõi tư tưởng: mô tả kiến thức thành thực thể và quan hệ.

**Khác** ở ba chỗ:

- **Mục tiêu.** BMMDL bảo đảm compliance theo một tập luật. Metaform không phải rule engine. Nhưng LLM có thể dựa vào tri thức
  trong Metaform để dựng ra một rule engine như vậy, rồi mô hình hoá tri thức của nó về rule engine đó ngược lại vào Metaform.
- **Tầm nhìn về semantic.** Của Metaform linh hoạt hơn, rộng hơn, mạnh hơn.
- **Ontological framework**, tức là hệ thống cho rằng có những loại thứ gì tồn tại. Trong BMMDL, mỗi loại khai báo (entity,
  rule, type, ...) có một class và một danh sách riêng, và rule không phải entity. Metaform không theo cách đó: mệnh đề và luật
  cũng là entity.

**Học từ BMMDL** ở tầng software design:

- Kiến trúc MetaModel, BmModel, Registry.
- Cách tổ chức code khi xây compiler.
- Tư tưởng về API.
- Tư tưởng về object oriented principle.
- Cách tổ chức tài liệu.

Principle thì học từ BMMDL. Design pattern thì chủ dự án tự chọn theo cách của mình.

## Các bản trước

- `rebuild` là context để đọc tiếp, không phải bản phải giữ nguyên.
- Các bản V cũ dùng lệnh `vlg`. Lệnh của Metaform là `mtx`.

**Nguồn:** [02/12](../notes/2026-12-02-chuyen-sang-metaform.md), [03/12, hệ thống](../notes/2026-12-03-de-xuat-to-chuc-he-thong.md),
[18/12, Mudop](../notes/2026-12-18-metaform-va-mudop.md), [18/12, lazy](../notes/2026-12-18-metaform-lazy.md),
[18/12, import](../notes/2026-12-18-compile-va-import.md), [21/12, mtx](../notes/2026-12-21-ten-lenh-mtx.md),
[23/12, FactStore](../notes/2026-12-23-factstore.md).
