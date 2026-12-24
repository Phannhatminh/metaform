# 04. File, import và lý thuyết

## File là đơn vị compile

Một file khai báo các handle, đặt ra mệnh đề và luật, và viết các bước suy luận. Lệnh là `mtx`, file có
đuôi `.mtx`. Cú pháp thì **(mở)**.

Ghi tri thức qua file thì lý do cũng nằm sẵn trên file.

## Handle

Handle là tên của một entity.

- Handle phải được tạo tường minh.
- Tạo một handle đã có thì báo lỗi. Lỗi này chỉ xảy ra khi hai khai báo của cùng một handle **cùng tồn tại (đề xuất)**.
- **(đề xuất)** Khi compile lại một file, handle mà file đó khai báo lại thì trỏ về entity cũ. Nhờ vậy những gì đã nói về entity đó không bị
  mất.

Điều này không trái với "mỗi lần tạo Declared là một entity mới" ở [tài liệu 03](03-khong-gian-va-entity.md): kho luôn tạo mới
khi được bảo tạo, còn quyết định tạo mới hay dùng lại nằm ở bên giữ bảng từ handle tới entity. Bên nào giữ bảng đó thì
**(mở)**.

Trong code của `rebuild`, chữ "handle" lại chỉ `EntityId`. Ở Metaform thì "handle" chỉ có một nghĩa là tên của entity.

## Import

**Import là dùng chung, không phải chép text.** Mỗi file được compile đúng một lần và kết quả được lưu lại. Kết quả gồm:

- các entity file đó tạo ra;
- các fact nó đặt ra, gồm cả việc đưa luật vào `Applicable`;
- các định lý đã được kiểm.

Import một file là dựa vào kết quả đó. File chưa được compile thì compile nó trước, đã compile thì dùng lại. Import cùng một file
từ nhiều nơi, trực tiếp hay gián tiếp, đều trỏ về cùng một kết quả.

**Import là ở tầng compile** (chủ dự án nói 23/12). Phải import một lý thuyết vào thì mới dùng được nó, và file mới compile được.

**Import thấy bắc cầu.** Import một file thì thấy luôn mọi thứ file đó đã import, giống `#include` của C.

**Không cho import vòng.** Hai file cần lẫn nhau thì tách phần chung ra một file thứ ba.

### Vì sao không được là chép text

```
-- group.mtx
new GROUP
Rule (assoc): for every G in GROUP, ...

-- abelian.mtx
import group.mtx
new ABELIAN
Rule (comm): for every G in ABELIAN, ...

-- ring.mtx
import group.mtx
...

-- x.mtx
import abelian.mtx
import ring.mtx
```

`x.mtx` tới được `group.mtx` theo hai đường. Nếu chép text, phần khai báo `GROUP` chạy hai lần và tạo ra hai `GROUP` khác nhau. C
gặp chuyện này thì compiler báo `redefinition`. Bản V cũ thì lặng lẽ tạo entity mới. Import dùng chung kết quả bỏ hẳn khả năng
chạy lại, và lỗi "tạo handle đã có" bắt nốt trường hợp khai báo trùng.

Vì import thấy bắc cầu, `x.mtx` chỉ cần import `abelian.mtx` là đã viết được `GROUP` và dùng được luật `(assoc)`.

### Khi hai không gian cùng import một file

**(mở)** Trong một không gian thì mọi nơi import đều trỏ về cùng một kết quả. Nhưng hai không gian không dùng chung entity, nên
không thể trỏ về cùng một kết quả. Claude đề xuất hiểu "một lần" theo từng không gian: file được compile một lần cho mỗi không
gian dùng nó.

## Lý thuyết

Lý thuyết cũng chỉ là file. Import nó là code reuse.

Trên đời có group theory, là lý thuyết về group. Trong đó có định nghĩa của khái niệm group: một tập `GROUP`, và các phần tử thuộc
tập đó phải thoả một số luật, tức là các tiên đề của group. Import lý thuyết này coi như đã khai báo các object cần thiết để tạo
thêm một group mới mà không phải setup lại từ đầu. Lý thuyết có thể được trang bị sẵn một loạt định lý đã chứng minh, để import
vào là dùng lại được luôn.

**Khái niệm `GROUP` chỉ tồn tại một lần.** Một group cụ thể là một phần tử của `GROUP`. Tiên đề và định lý được phát biểu cho mọi
phần tử của `GROUP`, nên chúng áp được cho một group mới mà không phải chép lại gì. Áp ở đây là LLM viết bước đó ra và Metaform
kiểm, vì [cơ chế không tự suy ra gì](01-muc-dich.md).

**Phát triển thêm.** Muốn làm Abelian group thì viết một file khác, import file lý thuyết nhóm, rồi phát triển tiếp. Cũng theo
cách đó, có thể có những lý thuyết cho logic vận hành doanh nghiệp.

Mô hình đầy đủ nằm ở mục 1 của [tài liệu 07](07-vi-du-mo-hinh-hoa.md).

### Khác `Theory` của bản V cũ

Ở bản V cũ (`metaform-rooms`, `examples/theory.v`), `Carrier` và `Below` của `Preorder` là chỗ trống. Mỗi lần
`Import Preorder as Age with (Carrier := People, Below := Older)` chép thân lý thuyết ra một bản mới, thay tên, rồi chạy lại.
Claude đã chạy thử ngày 18/12: vì `Let Carrier be a set.` được chạy lại thành `Let People be a set.`, lệnh `Import` tạo ra `People`
và `Older` mới, và những gì đã nói về hai cái cũ không còn dùng được qua hai tên đó. Metaform không làm theo cách này.

**Nguồn:** [18/12, import](../notes/2026-12-18-compile-va-import.md), [18/12, lý thuyết](../notes/2026-12-18-ly-thuyet.md),
[19/12, versioning, mục 1](../notes/2026-12-19-de-xuat-versioning.md), [21/12, mtx](../notes/2026-12-21-ten-lenh-mtx.md).
