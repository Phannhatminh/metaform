# 03. Không gian và entity

## Không gian

Mỗi không gian là một thế giới riêng. Trong một không gian không dùng được entity của không gian khác. Mỗi không gian là một
object `Ontology`, tự giữ các entity của mình.

Không có không gian gốc và không gian không lồng nhau.

**Tri thức nền (đề xuất).** `And`, `SET` và các luật logic được viết một lần trong file. Mỗi không gian import file đó và tạo
entity riêng của mình.

## Mệnh đề và luật cũng là entity

Vai trò của một entity được nói bằng mệnh đề về entity đó, không bằng class của nó **(đề xuất)**. Một entity là luật không phải
vì nó thuộc class `Rule`.

**Có trong `EntityStore` không có nghĩa là được phép áp dụng.** Luật "nếu bob thuộc S thì ..." phải nhắc được "bob thuộc S" mà
không khẳng định nó. Vì vậy "có những entity nào" và "mệnh đề nào được phép áp dụng" là hai thứ tách nhau, do `EntityStore` và
`Applicable` giữ.

## Các kiểu entity

Kiểu được chia theo cách xác định danh tính, tức là khi nào hai entity là một.

| Kiểu | Là gì | Khi nào là một | Ví dụ |
|---|---|---|---|
| **Declared** | Thứ được khai báo, không có cấu trúc bên trong | Mỗi lần tạo là một entity mới | `alice`, `GROUP`, `And`, một khái niệm, một tài liệu |
| **Tuple** | Dãy có thứ tự từ 2 entity trở lên | Cùng thành phần, cùng thứ tự | `(Lan, a, a_Lan)` |

- Declared mang một nhãn để in ra và vị trí khai báo. Cả hai không tính vào danh tính.
- Mọi thành phần của một Tuple phải cùng một không gian. Tuple có ít hơn 2 thành phần là lỗi `TupleTooShort`.
- Entity không đổi sau khi tạo.
- Entity đã lưu thì không bị xoá, vì dữ liệu chỉ ghi thêm. Bỏ một mệnh đề là đưa nó ra khỏi `Applicable`, còn entity vẫn nằm
  trong `EntityStore`.

**Value (mở).** Ghi chú trước có kiểu thứ ba cho số, chuỗi, đúng hoặc sai, với hai giá trị bằng nhau là một entity. Code hiện
không có. Có thêm không, gồm những loại nào, và là một kiểu hay nhiều kiểu thì chưa quyết. Ví dụ hợp đồng 5 tỉ ở
[tài liệu 07](07-vi-du-mo-hinh-hoa.md) cần tới nó.

**Cách viết mệnh đề thành Tuple (đề xuất).** Mệnh đề là một Tuple có đầu là một quan hệ hay một connective, ví dụ
`(Mem, x, S)` cho `x ∈ S`, `(And, a, b)` cho "a và b". Biến là `(Var, k)` với k là một số. Các tài liệu ở đây viết theo lối
`x ∈ S`, và cách ghi xuống thành Tuple thì chưa quyết.

## `EntityId`

Là cách các tầng khác trỏ tới một entity. Một số 64 bit gồm hai phần:

| Phần | Số bit | Nghĩa |
|---|---|---|
| Mã không gian | 24 | Entity thuộc không gian nào |
| Số thứ tự | 40 | Entity thứ mấy trong không gian đó |

- Số 0 nghĩa là không có entity nào.
- Hai `EntityId` bằng nhau khi và chỉ khi là cùng một entity.
- Mã không gian giữ nguyên qua các lần chạy, nên một `EntityId` luôn trỏ tới cùng một entity.
- Runtime cấp mã không gian, và bảo đảm mỗi không gian chỉ được mở một lần **(đề xuất)**.

## Trong code

- Chỉ lớp kế thừa `EntityFactory` tạo được entity, nhờ `CreationKey`. `EntityStore` sẽ là lớp đó.
- Tầng trên xử lý từng kiểu qua `EntityVisitor`. Thêm một kiểu mới thì visitor nào thiếu sẽ không compile được.
- Tên file C++ viết chữ thường hết, ví dụ `entityid.hpp`. Tên class giữ nguyên, ví dụ `EntityId`.

**Nguồn:** [22/12, kiến trúc mới](../notes/2026-12-22-kien-truc-moi.md),
[22/12, kiến trúc tổng thể](../notes/2026-12-22-kien-truc-tong-the.md),
[18/12, không gian](../notes/2026-12-18-khong-gian-tam-thoi.md), [03/12, runtime](../notes/2026-12-03-de-xuat-to-chuc-runtime.md),
[17/12, mục 9](../notes/2026-12-17-kien-truc-he-thong.md).
