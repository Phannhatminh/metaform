# 03. Không gian và entity

## Không gian

Mỗi không gian là một thế giới riêng. Trong một không gian không dùng được entity của không gian khác. Mỗi không gian là một
object `Ontology`, tự giữ các entity của mình.

Không có không gian gốc và không gian không lồng nhau.

**Tri thức nền (đề xuất).** `And` và các luật logic được viết một lần trong file. Mỗi không gian import file đó và tạo entity riêng của
mình. `SET` không nằm trong file này, vì nó là [entity dựng sẵn](#entity-dựng-sẵn).

## Entity và fact

Fact là một điều đã được khẳng định, dạng `x ∈ S`. Nó là một cặp hai `EntityId`, của `x` và của `S`. Nó không phải entity, và không có id
riêng. Quan hệ nhiều bên cũng về dạng này, với `x` là một Tuple.

```
alice ∈ People
(Lan, a, a_Lan) ∈ Projection
s ∈ Applicable                  -- s là một statement
```

`EntityStore` giữ entity, `FactStore` giữ fact. Không có fact nghĩa là **chưa biết**, không phải "không thuộc".

**"Alice is a Human"** là hai fact:

```
Human ∈ SET
Alice ∈ Human
```

`Human` là một tập vì có fact `Human ∈ SET`, không phải vì có class riêng. Câu "Humans are Mammals" thì khác, nó là một luật: với mọi x, nếu
`x ∈ Human` thì `x ∈ Mammal`.

## `thuộc_về` là một quan hệ bình thường

"Thuộc" cũng là một entity trong thế giới, ngang hàng với `Duyệt` hay `Projection`. Một `REL` là một `SET`, nên `thuộc_về` thuộc cả hai:

```
thuộc_về ∈ REL
thuộc_về ∈ SET
(thuộc_về, REL) ∈ thuộc_về
```

`x ∈ S` và `(x, S) ∈ thuộc_về` là hai fact riêng. Đi từ cái này sang cái kia là một bước suy luận, theo luật "`x ∈ S` khi và chỉ khi
`(x, S) ∈ thuộc_về`". Không có gì tự đẻ ra mãi, vì [fact chỉ được ghi khi có lập luận dẫn tới nó](05-suy-luan-va-version.md).

## Entity dựng sẵn

`Ontology` của mỗi không gian tạo sẵn bốn entity, luôn mang số 1 đến 4, và ghi các fact đi kèm (chủ dự án duyệt 24/12):

```
#1 SET     #2 REL     #3 thuộc_về     #4 Applicable

SET ∈ SET            REL ∈ SET
thuộc_về ∈ REL       thuộc_về ∈ SET
Applicable ∈ SET
```

Chúng là entity bình thường, chỉ khác ở chỗ biết trước `EntityId`. Cách này theo `World::bootstrap()` của bản `logic_execution_engine`.

**Muốn ghi `x ∈ S` thì phải có `S ∈ SET` trước** (chủ dự án chốt 24/12). Nhờ vậy ghi nhầm như `People ∈ alice` bị chặn. Code chưa có phép kiểm
này. Kiểm ở đâu và thế nào thì chưa bàn. Claude đề xuất kiểm trước khi ghi database, còn `FactStore` chỉ lưu.

## Statement cũng là entity

Statement là mệnh đề hay luật. Nó là một entity, viết theo hướng AST và dựng bằng chính ngôn ngữ của mình. Gồm những loại nút nào thì
tính lúc build. Viết statement bằng Tuple thì không hợp (chủ dự án nói 23/12).

Vai trò của một entity được nói bằng fact về entity đó, không bằng class của nó **(đề xuất)**. Một entity là luật không phải vì nó
thuộc class `Rule`.

**`Applicable` là một tập hợp trong thế giới.** Statement `s` được phép áp dụng khi có fact `s ∈ Applicable`. Fact này được ghi, có lý do
và bị xoá như mọi fact khác.

`alice ∈ People` và "`s ∈ Applicable`, với `s` là statement alice ∈ People" là **hai fact khác nhau**. Ghi fact này không tự sinh ra fact kia.

**Có trong `EntityStore` không có nghĩa là được khẳng định.** Luật "nếu bob thuộc S thì ..." phải nhắc được "bob thuộc S" mà không
khẳng định nó. Statement nằm trong `EntityStore` mới chỉ là có statement đó.

## Các kiểu entity

Kiểu được chia theo cách xác định danh tính, tức là khi nào hai entity là một.

| Kiểu | Là gì | Khi nào là một | Ví dụ |
|---|---|---|---|
| **Declared** | Thứ được khai báo, không có cấu trúc bên trong | Mỗi lần tạo là một entity mới | `alice`, `GROUP`, `And`, một khái niệm, một tài liệu |
| **Tuple** | Dãy có thứ tự từ 2 entity trở lên | Cùng thành phần, cùng thứ tự | `(Lan, a, a_Lan)` |

- Declared mang một nhãn để in ra và vị trí khai báo. Cả hai không tính vào danh tính.
- Mọi thành phần của một Tuple phải cùng một không gian. Tuple có ít hơn 2 thành phần là lỗi `TupleTooShort`.
- Entity không đổi sau khi tạo.
- Hai kiểu này đã có trong code. Statement dạng AST thì chưa.
- Entity đã lưu thì không bị xoá. Thôi áp dụng một statement là xoá fact `s ∈ Applicable`, còn `s` vẫn nằm trong `EntityStore`.

**Value (mở).** Ghi chú trước có kiểu thứ ba cho số, chuỗi, đúng hoặc sai, với hai giá trị bằng nhau là một entity. Code hiện
không có. Có thêm không, gồm những loại nào, và là một kiểu hay nhiều kiểu thì chưa quyết. Ví dụ hợp đồng 5 tỉ ở
[tài liệu 07](07-vi-du-mo-hinh-hoa.md) cần tới nó.

## `EntityId`

Là cách các tầng khác trỏ tới một entity. Một số 64 bit gồm hai phần:

| Phần | Số bit | Nghĩa |
|---|---|---|
| Mã không gian | 24 | Entity thuộc không gian nào |
| Số thứ tự | 40 | Entity thứ mấy trong không gian đó |

- Số 0 nghĩa là không có entity nào.
- Hai `EntityId` bằng nhau khi và chỉ khi là cùng một entity.
- Mã không gian giữ nguyên qua các lần chạy, nên một `EntityId` luôn trỏ tới cùng một entity.
- Mọi entity của một không gian được tạo qua cùng một `EntityStore`, kể cả khi agent đang làm nháp. `declare` luôn tạo entity mới với một
  số mới, nên entity tạo trong nháp này khác mọi entity tạo ở nháp khác hay ở ngoài (chủ dự án chốt 24/12).
- Runtime cấp mã không gian, và bảo đảm mỗi không gian chỉ được mở một lần **(đề xuất)**.

## Trong code

- Chỉ lớp kế thừa `EntityFactory` tạo được entity, nhờ `CreationKey`. `EntityStore` là lớp đó.
- Tầng trên xử lý từng kiểu qua `EntityVisitor`. Thêm một kiểu mới thì visitor nào thiếu sẽ không compile được.
- Tên file C++ viết chữ thường hết, ví dụ `entityid.hpp`. Tên class giữ nguyên, ví dụ `EntityId`.

**Nguồn:** [24/12, FactStore và database](../notes/2026-12-24-factstore-graph-database.md),
[23/12, FactStore](../notes/2026-12-23-factstore.md),
[22/12, kiến trúc mới](../notes/2026-12-22-kien-truc-moi.md),
[22/12, kiến trúc tổng thể](../notes/2026-12-22-kien-truc-tong-the.md),
[18/12, không gian](../notes/2026-12-18-khong-gian-tam-thoi.md), [03/12, runtime](../notes/2026-12-03-de-xuat-to-chuc-runtime.md),
[17/12, mục 9](../notes/2026-12-17-kien-truc-he-thong.md).
