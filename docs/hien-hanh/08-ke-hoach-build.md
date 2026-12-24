# 08. Hiện trạng và kế hoạch build

Hiện trạng tới ngày 23/12/2026. Thư mục dự án là `metaform/metaform`, C++20, CMake.

## Hiện trạng

| Phần | Trạng thái |
|---|---|
| `TBLS.Core` | Có code và test |
| `TBLS.MetaModel` | Có code và test |
| `TBLS.Ontology` | Khung trống |
| Inference, Persistence, Runtime, Compiler, API | Chưa có |

Build sạch với `-Wall -Wextra -Wpedantic -Werror`, và 3/3 chương trình test pass.

## Framework lập luận

Chủ dự án quyết ngày 22/12. Bước 1 đã xong ngày 23/12, bước 2 và 3 chưa bắt đầu:

1. Gom toàn bộ các luồng lập luận được mô tả ở những bản trước của hệ thống. Chỉ lấy phần lập luận thuần tuý.
   **Xong:** 111 ca trong [docs/ca-nhan-thuc](../ca-nhan-thuc/README.md), kèm
   [86 đoạn chưa chắc](../ca-nhan-thuc/chua-chac.md) có phải ca không.
2. Rút chúng ra thành một framework.
3. Build bản này dựa trên framework đó, từng mảnh một.

Phần thứ tự các tầng dưới đây có từ trước quyết định này.

## Thứ tự

Thứ tự của ba phần đầu trong Ontology do Claude đề xuất, vì `Applicable` và `Log` đều trỏ tới entity trong `EntityStore`.

1. `TBLS.MetaModel`: **xong**
2. `TBLS.Ontology`: `EntityStore`, rồi `Applicable`, rồi `Log`. Chưa bắt đầu code
3. `TBLS.Inference`
4. Compiler, Persistence, Runtime và API. Chủ dự án đã quyết làm Ontology trước rồi mới tới database

## Giai đoạn 1. `TBLS.MetaModel`: xong

Làm giống bản `rebuild`: `EntityId`, `Entity`, `Declared`, `Tuple`, `EntityVisitor`, `EntityFactory`, `CreationKey`. Khác `rebuild` ở
`EntityId`: phần đầu là mã không gian, thay cho mã kho.

Kế hoạch gốc có bốn điểm phải quyết. Hai điểm đã xong: `EntityId` có phần không gian, và dùng visitor. Hai điểm về Value vẫn mở.

## Giai đoạn 2. `EntityStore`: chưa bắt đầu

Phải làm được:

- Tạo Declared, mỗi lần là một entity mới.
- Tạo Tuple sao cho cùng thành phần và cùng thứ tự thì trả về đúng entity đã có.
- Báo lỗi khi Tuple có ít hơn 2 thành phần, hoặc có thành phần thuộc không gian khác.
- Tra entity theo `EntityId`.
- Có test cho từng điểm.

**Không có `Mark` và `rollback`** (chốt 22/12). Kho chỉ thêm, không bớt. Đóng một giả định là việc của `Applicable`: rút quyền áp
dụng, còn entity vẫn ở lại, vì kết luận "nếu P thì Q" vẫn nhắc tới P và Q.

Mã lỗi của kho, đã có trong Core:

| Mã | Tên | Khi nào |
|---|---|---|
| `ENT001` | `TupleTooShort` | Tuple có ít hơn 2 thành phần |
| `ENT002` | `UnknownEntity` | Id rỗng, id của không gian khác, hoặc id chưa được cấp trong không gian này |
| `ENT003` | `IdsExhausted` | Không gian đã hết số thứ tự để cấp |

Đề xuất của Claude khi dựa theo kho trong `rebuild`:

- Giữ `declare`, `tuple`, `get`, `contains`, `show` và `TupleIndex`.
- Bỏ `StoreTags`. Mã không gian được đưa vào lúc tạo Ontology.
- `Ontology` không tự khoá. Khoá do Runtime giữ.

## Sau `EntityStore`

- **`Applicable`** cần quyết nó là một tập chung hay chia theo file.
- **`Log`** cần quyết các thay đổi nằm ở đó hay là fact trong ontology.
- **Inference và Compiler** cần cú pháp của một bước suy luận.

**Nguồn:** [19/12, kế hoạch build](../notes/2026-12-19-ke-hoach-build.md), [17/12, mục 4](../notes/2026-12-17-kien-truc-he-thong.md),
[22/12, kiến trúc tổng thể](../notes/2026-12-22-kien-truc-tong-the.md), và code trong `src/`.
