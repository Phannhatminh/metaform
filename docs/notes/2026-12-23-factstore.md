# FactStore, Applicable và lý do (2026-12-23)

**Ghi lúc:** 2026-12-23 23:04 CST, từ phiên chat giữa chủ dự án và Claude ngày 23/12.

Mỗi điểm ghi rõ ai đưa ra. Phần này thay cách hiểu cũ về `Applicable` và lý do ở tài liệu hiện hành
[02](../hien-hanh/02-kien-truc.md) và [05](../hien-hanh/05-suy-luan-va-version.md).

## 1. Ontology có thêm FactStore

**Chủ dự án đưa ra:** Ontology thiếu `FactStore`. Bản V cũ dùng ma trận membership, bản mới có thể xây khác đi.

```
Ontology
 ├ EntityStore   có những entity nào, gồm cả statement và chính Applicable
 ├ FactStore     có những fact nào
 └ Log           các thao tác ghi, kèm lý do
```

**Claude trả lời khi chủ dự án hỏi:** đơn vị nhỏ nhất của fact là `x ∈ S`, tức một cặp hai `EntityId`. Quan hệ nhiều bên thì
`x` là một `Tuple`, ví dụ `(chị Lan, DM-5) ∈ Duyệt`.

## 2. Applicable là một tập hợp trong thế giới

**Chủ dự án nói:** `Applicable` là một phần của thế giới. `FactStore` chứa fact "statement nào đang thuộc `Applicable`". Nó không
phải một kho đứng ngang `FactStore`.

```
alice ∈ People
A ∈ GiámĐốc
s ∈ Applicable        s là một statement
```

## 3. Lazy, và xoá lý do

**Chủ dự án nói:**

- Mỗi thao tác ghi fact được track theo lý do, nên khi `Applicable` đổi thì `FactStore` tính lại được. Đây là chuyện versioning
  của `Applicable`, không phải chuyện nạp từ database.
- Thêm fact hay luật mới thì chưa tính ra gì thêm. Fact chỉ được ghi khi có luồng lập luận dẫn tới việc ghi nó.
- `F` được ghi vì `R1`, và cũng đúng vì `R2`. Xoá `R1` thì `F` bị xoá theo, vì reasoning đó không còn hợp lệ. Muốn có lại `F` thì
  phải có luồng lập luận đi từ `R2` đến `F`.

## 4. Lý do nằm ở Log

**Chủ dự án nói:**

- Lý do một mệnh đề được ghi vào `Applicable` được xử lý như mọi fact khác: vào qua file `.mtx` hoặc API, lưu ở `Log`. Có ghi file
  `.mtx` thì trên file cũng có lý do.
- Agent đọc `Log` là đủ hình dung về lý do, không cần đưa vào ontology. Khi cần thì agent tự dựng lý do thành entity, nhưng để
  chạy nó thì vẫn phải nằm trong khuôn khổ của một cái lý khác.
- Đằng nào cũng không mô hình hoá hết được. Chủ dự án gọi đây là tiên đề **"stop the bullshitting and just do the fucking
  thing"**, và nói mô hình của mình mô hình hoá được chứng minh này, bằng induction.

## 5. Statement dạng AST, và việc áp luật

**Chủ dự án nói:** statement viết bằng `Tuple` không hợp, nên theo hướng AST, dựng bằng chính ngôn ngữ của mình.

**Chưa chốt:** áp luật để ghi fact bằng cách nào, tính trong lúc build. Hai hướng chủ dự án nêu:

- thuật toán xử lý ở bên ngoài;
- một hệ tiên đề để suy luận thẳng trên cấu trúc AST được dựng trong ontology.

## 6. Database

**Chủ dự án nói:** database để store các entity và fact.
