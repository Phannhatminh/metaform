# Compile theo file và import (2026-12-18)

**Ghi lúc:** 2026-12-18 20:37 CST. Chốt trong phiên chat giữa chủ dự án và Claude ngày 18/12, từ 20:01 tới
20:33 CST.

Ghi chú trước là [2026-12-18-ly-thuyet.md](2026-12-18-ly-thuyet.md).

Mỗi điểm ghi rõ ai đưa ra. "Claude đề xuất, chủ dự án đồng ý" nghĩa là Claude nêu ý đó và chủ dự án đã đồng ý
trong phiên.

## 1. Những điểm đã chốt

1. **Compile theo file.** (Chủ dự án đưa ra.)
2. **Lý thuyết cũng chỉ là file.** Ví dụ, có một file cho lý thuyết nhóm, trong đó khai báo sẵn các entity của
   lý thuyết nhóm. Muốn làm Abelian group thì viết một file khác, import file chứa các object được định nghĩa
   cho lý thuyết nhóm, rồi phát triển thêm. Suy cho cùng đây chỉ là code reuse. (Chủ dự án đưa ra.)
3. **Trong lúc nghĩ, AI có thể tạo thêm entity** để mô tả suy nghĩ của nó, chạy suy nghĩ đó và lưu lại suy
   nghĩ đó. (Chủ dự án đưa ra.)
4. **Import là dùng chung, không phải chép text.** Mỗi file được compile đúng một lần. Kết quả compile gồm các
   entity file đó tạo ra, các mệnh đề và luật nó đặt ra, và các định lý đã được kiểm, và kết quả này được lưu
   lại. Import một file nghĩa là dựa vào kết quả đã compile của file đó: nếu file đó chưa được compile thì
   compile nó trước, nếu đã compile thì dùng lại kết quả. Import cùng một file từ nhiều nơi, trực tiếp hay gián
   tiếp, đều trỏ về cùng một kết quả. (Claude đề xuất, chủ dự án đồng ý.)
5. **Handle phải được tạo tường minh. Tạo một handle đã có thì báo lỗi.** (Claude đề xuất, chủ dự án đồng ý.)
6. **Không cho import vòng.** Nếu hai file cần lẫn nhau thì tách phần chung ra một file thứ ba. (Claude đề
   xuất, chủ dự án đồng ý.)
7. **Khi một file được import bị sửa,** những file import nó được compile lại, và chỉ những kết luận dựa vào
   phần bị sửa mới mất hiệu lực, nhờ mỗi kết luận đều ghi lý do. (Claude đề xuất, chủ dự án đồng ý.)
8. **Import thấy bắc cầu.** Import một file thì thấy luôn mọi thứ mà file đó đã import, giống `#include` của C.
   (Chủ dự án chọn.)

## 2. Vì sao import không được là chép text

Nếu import là chép text, như `#include` của C khi không có include guard, thì một file được import theo hai
đường sẽ bị chạy hai lần. Ví dụ (cú pháp minh hoạ, chưa quyết):

```
-- group.mfx
new GROUP
Rule (assoc): for every G in GROUP, ...

-- abelian.mfx
import group.mfx
new ABELIAN
Rule (comm): for every G in ABELIAN, ...

-- ring.mfx
import group.mfx
...

-- x.mfx
import abelian.mfx
import ring.mfx
```

Nếu chép text, phần khai báo `GROUP` chạy hai lần trong `x.mfx` và tạo ra hai `GROUP` khác nhau. Đây cùng loại
lỗi với `Import` của bản V cũ, nơi việc chạy lại `Let Carrier be a set.` thành `Let People be a set.` tạo ra
một `People` mới. C cũng gặp vấn đề này, nhưng compiler của C báo lỗi `redefinition`, còn V cũ thì lặng lẽ tạo
entity mới. Điểm 4 bỏ hẳn khả năng chạy lại, và điểm 5 bảo đảm nếu vẫn có khai báo trùng thì hệ thống báo lỗi
như C.

Với điểm 8, trong ví dụ trên `x.mfx` chỉ import `abelian.mfx` nhưng vẫn viết được `GROUP` và dùng được luật
`(assoc)`.

## 3. Chỗ khác với các ghi chú trước

- Mục 7 của ghi chú 17/12 (module tách khỏi file, một module trải trên nhiều file) không còn đúng. Đơn vị compile
  là file.
- Mục 8 của ghi chú 17/12 có luật "module cần gì thì import thẳng cái đó". Điểm 8 ở trên thay luật đó bằng
  import bắc cầu.
- Mục 9 của ghi chú 17/12 nói Declared là "mỗi lần khai báo là một entity mới". Với điểm 5, khai báo một handle
  đã có là lỗi, không phải tạo thêm một entity mới.

Ghi chú 17/12 được giữ nguyên nội dung.
