# 08. Hiện trạng và kế hoạch build

Hiện trạng tới ngày 24/12/2026. Thư mục dự án là `metaform/metaform`, C++20, CMake.

## Hiện trạng

| Phần | Trạng thái |
|---|---|
| `TBLS.Core` | Có code và test |
| `TBLS.MetaModel` | Có code và test |
| `TBLS.Ontology` | Lớp `Ontology`, `EntityStore`, `FactStore`, `Graph` có code và test. `Applicable`, Statement dạng AST và `Log` chưa có |
| Inference, Persistence, Runtime, Compiler, API | Chưa có |

Build sạch với `-Wall -Wextra -Wpedantic -Werror`, và 8/8 chương trình test pass.

## Thứ tự

Chủ dự án quyết ngày 23/12, và ngày 24/12 thêm hai việc chạy song song:

1. `TBLS.MetaModel`: **xong**
2. `TBLS.Ontology`, làm cho xong: `EntityStore`, `FactStore`, `Applicable`, `Log`. Statement dạng AST làm luôn trong lúc làm
   `Applicable`, vì statement là entity
3. Persistence cùng các adapter, Runtime và Versioning
4. API, Compiler, Inference Engine

**Song song với các bước trên:**

- **[Framework lập luận](#framework-lập-luận).** Nó rút từ các ca nên không phải chờ code. Cần xong trước Inference Engine, vì nó cho biết
  Inference phải kiểm được những kiểu lập luận nào **(đề xuất)**.
- **Review bộ test.** Học **cách** xây requirement và xây test từ K ontology và Mudop, chứ không phải lấy requirement hay test của họ (chủ dự án
  nói 24/12). Đã đọc cách làm của cả hai và rút ra một framework **(đề xuất)**, ở
  [ghi chú 24/12](../notes/2026-12-24-cach-xay-requirement-va-test.md). Cách K dựng bản đặc tả
  ở [ghi chú riêng](../notes/2026-12-24-cach-k-dung-dac-ta.md). Chưa review bộ test của Metaform.

## `TBLS.MetaModel`: xong

Làm giống bản `rebuild`: `EntityId`, `Entity`, `Declared`, `Tuple`, `EntityVisitor`, `EntityFactory`, `CreationKey`. Khác `rebuild` ở
`EntityId`: phần đầu là mã không gian, thay cho mã kho.

Kế hoạch gốc có bốn điểm phải quyết. Hai điểm đã xong: `EntityId` có phần không gian, và dùng visitor. Hai điểm về Value vẫn mở.

## `EntityStore`: xong

Làm được:

- Tạo Declared, mỗi lần là một entity mới.
- Tạo Tuple sao cho cùng thành phần và cùng thứ tự thì trả về đúng entity đã có.
- Báo lỗi khi Tuple có ít hơn 2 thành phần, hoặc có thành phần thuộc không gian khác.
- Tra entity theo `EntityId`.
- Tìm mọi Tuple chứa một entity, bằng `tuplesWith`.
- In entity ra chữ bằng `show`.
- Có test cho từng điểm.

**Không có `Mark` và `rollback`** (chốt 22/12). Kho chỉ thêm, không bớt. Đóng một giả định là xoá fact đã đặt nó ra khỏi `FactStore`, còn
entity vẫn ở lại, vì kết luận "nếu P thì Q" vẫn nhắc tới P và Q.

Mã lỗi của kho, đã có trong Core:

| Mã | Tên | Khi nào |
|---|---|---|
| `ENT001` | `TupleTooShort` | Tuple có ít hơn 2 thành phần |
| `ENT002` | `UnknownEntity` | Id rỗng, id của không gian khác, hoặc id chưa được cấp trong không gian này |
| `ENT003` | `IdsExhausted` | Không gian đã hết số thứ tự để cấp |

So với kho trong `rebuild`:

- Giữ `declare`, `tuple`, `get`, `contains`, `show` và `TupleIndex`.
- Bỏ `StoreTags`. Mã không gian được đưa vào lúc tạo `EntityStore`.
- Bỏ `origin` và `liveCount`. Vị trí khai báo đọc từ `Declared`.
- `EntityStore` không tự khoá. Khoá do Runtime giữ.

## `FactStore`: xong

`FactStore` chỉ là nơi lưu các fact. Lưu bằng graph, ma trận hay cách khác là chuyện của bản cài đặt (chủ dự án nói 24/12). Vì vậy nó là một
interface, và các phần khác chỉ biết interface này:

```cpp
struct Fact {
  EntityId element;
  EntityId set;
};

class FactStore {
 public:
  virtual bool add(Fact fact) = 0;             // true nếu fact mới, false nếu đã có
  virtual bool remove(Fact fact) = 0;          // true nếu đã xoá, false nếu vốn không có
  virtual bool contains(Fact fact) const = 0;

  virtual std::vector<EntityId> members(EntityId set) const = 0;
  virtual std::vector<EntityId> sets(EntityId element) const = 0;
};
```

Mọi bản cài đặt phải giữ các quy tắc sau, và phải qua cùng một bộ test:

- Một fact chỉ có một bản. Thêm lần nữa thì kho không đổi.
- `add` gặp id không có trong `EntityStore` thì báo `ENT002`, và kho giữ nguyên.
- Kho không tự suy ra gì, và không coi `thuộc_về` hay `Applicable` là đặc biệt.
- Danh sách trả về xếp theo `EntityId`.
- Kho không giữ lý do, không kiểm bước suy luận, và không tự khoá.

Hiện có một bản cài đặt là **`AdjacencyFactStore`**: hai bảng băm tra theo hai chiều, luôn khớp nhau. Thêm, xoá và tra một fact đều là O(1)
trung bình. `Ontology` dùng bản này nếu không được bảo dùng bản khác. Thêm một bản mới thì không phải sửa `Ontology`, `Graph` hay chỗ nào
dùng `FactStore`.

## `Graph`: xong

Đọc hai kho như một graph. Không giữ dữ liệu riêng.

- `edgesFrom(node)`: mọi cạnh đi ra từ một đỉnh.
- `edgesTo(node)`: mọi cạnh đi vào một đỉnh.
- Mỗi cạnh có loại (`MemberOf` hay `Component`), hai đầu, và vị trí. Trong code, vị trí đếm từ 0.

## Lớp `Ontology` và entity dựng sẵn: xong

`Ontology` gom `EntityStore`, `FactStore` và `Graph` của một không gian. Lúc được tạo, nó dựng `SET`, `REL`, `thuộc_về`, `Applicable` cùng năm
fact ở [tài liệu 03](03-khong-gian-va-entity.md#entity-dựng-sẵn). Lấy id của chúng qua `system()`.

Thứ tự tạo bốn entity này không được đổi, vì `EntityId` của chúng sẽ nằm trong database.

## Phần còn lại của Ontology: chưa bắt đầu

Gồm hai phần, thứ tự chưa chốt:

- **`Applicable`** là một entity, và `s ∈ Applicable` là một fact trong `FactStore`. Statement dạng AST làm cùng lúc.
- **`Log`** giữ các thao tác ghi kèm lý do. Xoá một lý do thì lần theo đây để xoá fact ghi bởi nó.

Thiết kế ở [tài liệu 02](02-kien-truc.md), [03](03-khong-gian-va-entity.md) và [05](05-suy-luan-va-version.md).

## Những phần bị `FactStore` ảnh hưởng

Thêm `FactStore` làm thay đổi mười phần. Tới ngày 24/12:

| Phần | Tình trạng |
|---|---|
| Thành phần của Ontology | Đã chốt, [tài liệu 02](02-kien-truc.md) |
| `Applicable`: là gì, nằm ở đâu | Đã chốt, [tài liệu 03](03-khong-gian-va-entity.md) |
| Ranh giới giữa "có một mệnh đề" và "khẳng định mệnh đề đó" | Đã chốt, [tài liệu 03](03-khong-gian-va-entity.md) |
| Cách biểu diễn fact | Đã chốt, ở phần `FactStore` phía trên |
| Database: lưu những gì | Đã chốt là graph database, lưu entity và fact. Cách lưu còn là đề xuất, [tài liệu 02](02-kien-truc.md#database) |
| Lý do: nằm ở đâu, gắn với cái gì | Đã chốt là nằm ở `Log`, theo từng thao tác ghi. Một lý do gồm những gì thì chưa |
| `Log`: ghi lại những gì | Chưa thiết kế |
| Inference: kiểm cửa nào, tra vào đâu | Mới có đề xuất, [tài liệu 05](05-suy-luan-va-version.md) |
| Đường ghi: cái gì được ghi vào Ontology ở bước cuối | Mới có đề xuất, [tài liệu 02](02-kien-truc.md#ghi) |
| Versioning: cái gì được version, sửa tri thức thì tính lại cái gì | Chưa thiết kế |

## Framework lập luận

Chủ dự án quyết ngày 22/12. Bước 1 đã xong ngày 23/12, bước 2 và 3 chưa bắt đầu:

1. Gom toàn bộ các luồng lập luận được mô tả ở những bản trước của hệ thống. Chỉ lấy phần lập luận thuần tuý.
   **Xong:** 111 ca trong [docs/ca-nhan-thuc](../ca-nhan-thuc/README.md), kèm
   [86 đoạn chưa chắc](../ca-nhan-thuc/chua-chac.md) có phải ca không.
2. Rút chúng ra thành một framework.
3. Build bản này dựa trên framework đó, từng mảnh một.

**Nguồn:** [24/12, FactStore và database](../notes/2026-12-24-factstore-graph-database.md),
[23/12, FactStore](../notes/2026-12-23-factstore.md),
[19/12, kế hoạch build](../notes/2026-12-19-ke-hoach-build.md), [17/12, mục 4](../notes/2026-12-17-kien-truc-he-thong.md),
[22/12, kiến trúc tổng thể](../notes/2026-12-22-kien-truc-tong-the.md), và code trong `src/`.
