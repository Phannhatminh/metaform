# Đề xuất của Claude về cách tổ chức runtime (2026-12-03)

**Ghi lúc:** 2026-12-03 CST, ngay sau ghi chú
[2026-12-03-de-xuat-to-chuc-he-thong.md](2026-12-03-de-xuat-to-chuc-he-thong.md), gọi tắt là "ghi chú tổ chức
hệ thống".

Ghi chú này chép lại một **đề xuất** mà Claude đưa ra khi chủ dự án hỏi trong phiên ngày 03/12/2026. Đây không
phải quyết định. Chủ dự án có thể giữ, sửa hoặc bỏ bất kỳ phần nào.

Ghi chú tổ chức hệ thống nói về các tầng của cả hệ thống. Ghi chú này chỉ nói về phần runtime, tức là ba tầng
`TBLS.MetaModel`, `TBLS.Entities` và `TBLS.Runtime`, và về các kiểu entity.

## 1. Nền giả định

Các nền G1 đến G5 giữ nguyên như trong ghi chú tổ chức hệ thống. Ghi chú này thêm hai nền:

- **G6 (Claude tự đặt):** kiểu entity được chia theo **cách xác định danh tính**, tức là khi nào hai cách
  dựng cho ra cùng một entity. Kiểu entity không được chia theo **vai trò** (luật, khái niệm, sự kiện, …). Lý
  do: chia theo vai trò sẽ quay về cách phân hoạch của BMMDL, mà chủ dự án đã nói không theo ở tầng
  ontological framework.
- **G7 (Claude tự đặt, mượn ý từ `rebuild`):** mệnh đề cần có cấu trúc bên trong để đọc được các thành phần
  của nó, ví dụ để thế biến hay so khớp với một luật.

## 2. Ba phần của runtime

Theo G1, runtime lưu ba loại thông tin. Ba loại này được chia vào các tầng như sau:

| Thông tin (G1) | Nằm ở tầng | Ghi chú |
|---|---|---|
| Có những entity nào | `TBLS.Entities` (kho entity) | Kiểu entity định nghĩa ở `TBLS.MetaModel` (mục 3) |
| Có những mệnh đề nào được phép áp dụng | `TBLS.Runtime` | Mệnh đề là entity trong kho; tập áp dụng chỉ trỏ tới chúng |
| Log | `TBLS.Runtime` | Theo S1 của ghi chú tổ chức hệ thống |

Một aggregate root trong `TBLS.Runtime` gói kho entity, tập được phép áp dụng, log và các chỉ mục. Chỉ mục
tách khỏi dữ liệu, giống `MetaModelCache` của BMMDL. Hai điểm này là điểm 2 và 3 ở mục 4 của ghi chú tổ chức
hệ thống.

## 3. Các kiểu entity

Có ba kiểu entity, dùng chung một gốc `Entity`, dùng chung `EntityId`, và được đi qua bằng `EntityVisitor`
(học theo nguyên tắc thiết kế của BMMDL, theo G3).

| Kiểu | Là gì | Danh tính | Ví dụ |
|---|---|---|---|
| **Declared** | Entity không có cấu trúc bên trong, sinh ra từ một lần khai báo | Mỗi lần khai báo cho ra một entity mới | `alice`, `SET`, `Mem`, `And`, một khái niệm, một tài liệu |
| **Value** | Dữ liệu nguyên thuỷ | Theo giá trị: hai giá trị bằng nhau là cùng một entity | Số nguyên hoặc số hữu tỉ, chuỗi, bool |
| **Tuple** | Dãy có thứ tự gồm các entity | Theo cấu trúc: cùng thành phần và cùng thứ tự là cùng một entity | `(Mem, alice, S)`, `(And, a, b)`, `(Var, 0)` |

Theo G6, vai trò của một entity được nói bằng **mệnh đề về entity đó**, không bằng class của nó:

- **Mệnh đề** là một `Tuple` có đầu là một connective hay một quan hệ (`Mem`, `And`, `All`, …).
- **Luật** là một mệnh đề, nên cũng là một `Tuple`. Một luật có được dùng hay không là do nó có nằm trong tập
  được phép áp dụng hay không, không phải do kiểu của nó.
- **Bound variable** là `(Var, k)`, một `Tuple` mà thành phần thứ hai là một `Value`.
- **Connective và quan hệ** (`And`, `Mem`, …) là các `Declared` được tạo sẵn.

## 4. Scope Claude tự đặt thêm (gợi ý, chưa phải việc của chủ dự án)

- **S3:** thêm kiểu **Reference**, trỏ tới thứ nằm ngoài hệ thống như một đoạn văn bản gốc, một URL hay một
  embedding, vì mục tiêu của dự án là tri thức cho LLM. Reference cũng có thể chỉ là một `Value` dạng chuỗi.
  Kiểu này chưa được đưa vào bảng ở mục 3 vì chưa có nền nào từ chủ dự án.
- **S4:** tách `Value` thành nhiều kiểu con, mỗi loại giá trị một kiểu, hoặc giữ một kiểu `Value` duy nhất có
  thẻ đánh dấu loại giá trị. Cả hai cách đều hợp với G6.
