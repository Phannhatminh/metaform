# Sửa tri thức và versioning (2026-12-18)

**Ghi lúc:** 2026-12-18 21:21 CST. Chốt trong phiên chat giữa chủ dự án và Claude ngày 18/12, từ 20:38 tới
21:20 CST.

**Khôi phục lúc:** 2026-12-19 00:48 CST, theo lời chủ dự án ("dùng lại cơ chế versioning như lúc nãy mình
chốt"). Lúc 23:34 ngày 18/12 file này đã bị viết lại chỉ còn mục 1. Mục 2 đến mục 7 dưới đây được khôi phục
nguyên văn. Mục 1 (Metaform lazy) nằm ở [2026-12-18-metaform-lazy.md](2026-12-18-metaform-lazy.md).

Ghi chú trước là [2026-12-18-metaform-lazy.md](2026-12-18-metaform-lazy.md).

Mỗi điểm ghi rõ ai đưa ra. "Claude đề xuất, chủ dự án đồng ý" nghĩa là Claude nêu ý đó và chủ dự án đã đồng ý
hoặc xác nhận trong phiên.

## 2. Thế giới thay đổi thì sửa thẳng, nhưng backup bản trước

**Chủ dự án chọn:** khi thế giới thay đổi, fact cũ được sửa thẳng. Ví dụ "ông A là nhân viên" được sửa thành
"ông A là trưởng phòng". Cách còn lại, ghi thêm một sự kiện có thời điểm mà không sửa gì cũ, không được chọn.

**Chủ dự án đưa ra:** sửa thẳng, nhưng backup lại phiên bản trước. Bản sau khi sửa là bản hiện tại. Mỗi lần sửa
gắn timestamp của chính lần sửa đó.

## 3. Versioning của file (tầng 1)

**Claude đề xuất, chủ dự án đồng ý:**

- Không lưu nguyên text cũ. Mỗi lần file bị sửa chỉ lưu diff giữa hai bản. Bản hiện tại luôn được giữ đầy đủ.
  Muốn mở một bản cũ thì lấy bản hiện tại rồi áp ngược các diff (reverse delta).
- Mỗi lần sửa sinh ra một phiên bản mới của file, có số phiên bản và timestamp của lần sửa. Bản hiện tại là
  phiên bản có số lớn nhất.

Claude ghi thêm, chưa phải quyết định: phần này có thể giao cho git thay vì tự làm.

## 4. Lịch sử ở mức mệnh đề (tầng 2)

**Claude đề xuất, chủ dự án xác nhận:**

- Khi compile lại một file, compiler so bản mới với bản cũ ở mức mệnh đề để biết mệnh đề nào được thêm và mệnh
  đề nào bị bỏ. Việc so này rõ ràng vì Tuple định danh theo cấu trúc.
- Kết quả được ghi lại thành bản ghi, ví dụ "mệnh đề P được thêm lúc t1, từ file f phiên bản 3" và "mệnh đề P
  bị bỏ lúc t2, do file f phiên bản 4". Mỗi bản ghi mang timestamp của lần sửa gây ra nó.
- Mệnh đề bị bỏ không bị xoá khỏi kho, chỉ không còn thuộc bản hiện tại.
- Kết luận mất hết lý do được ghi là mất hiệu lực, kèm thời điểm và lý do bị mất, chứ không bị xoá.
- Bản hiện tại là tập những mệnh đề và kết luận chưa bị đánh dấu là bỏ hoặc mất hiệu lực.

## 5. Luồng sửa tri thức

**Claude mô tả, chủ dự án xác nhận:**

1. Fact cũ bị sửa thẳng trong file.
2. Bản trước được backup bằng diff. Một phiên bản mới của file được tạo, có số phiên bản và timestamp.
3. Compiler so bản mới với bản cũ ở mức mệnh đề.
4. Inference lần ngược theo lý do và đánh dấu những kết luận không còn lý do nào. Kết luận còn ít nhất một lý
   do khác thì vẫn đứng.
5. Kết luận mới của trạng thái mới do LLM tự viết thêm.

## 6. Versioning của không gian

**Claude đề xuất, chủ dự án duyệt:**

1. Không gian có một bộ đếm phiên bản riêng. Mỗi lần có thay đổi trong không gian, bộ đếm tăng lên một và gắn
   timestamp của lần thay đổi đó.
2. Mỗi phiên bản của file ghi lại nó xảy ra ở phiên bản nào của không gian. Nhờ vậy, phiên bản n của không gian
   xác định được đúng tập file và phiên bản của từng file ở thời điểm đó.
3. Một lần sửa và mọi thứ nó kéo theo (compile lại các file import nó, kết luận mất hiệu lực) là một phiên bản
   duy nhất của không gian, từ n sang n+1. Không bao giờ có trạng thái cập nhật dở dang.
4. Trạng thái của không gian ở phiên bản n dựng lại được từ lịch sử mệnh đề ở tầng 2. Không cần chụp lại toàn
   bộ không gian ở mỗi phiên bản.

**Chủ dự án chọn:** có gắn nhãn cho phiên bản của không gian.

## 7. Còn mở

- Handle của một entity đã bị bỏ có được dùng lại cho entity mới không. Claude nghiêng về không cho dùng lại,
  vì nếu dùng lại thì lịch sử sẽ có hai entity khác nhau mang cùng một handle.
