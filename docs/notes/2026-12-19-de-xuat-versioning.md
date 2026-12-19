# Đề xuất versioning (2026-12-19)

**Ghi lúc:** 2026-12-19 03:55 CST, trong phiên chat giữa chủ dự án và Claude bắt đầu ngày 18/12.

Ghi chú trước là [2026-12-18-metaform-lazy.md](2026-12-18-metaform-lazy.md).

**Trạng thái: đề xuất, chưa duyệt toàn bộ.** Chủ dự án tương đối đồng ý với ý tưởng chung, nhưng nhiều điểm
vẫn chưa được duyệt. Mục 1 ghi những gì đã chốt. Mọi phần còn lại là đề xuất của Claude. Tên quan hệ như
`Mem`, `Step`, `By` chỉ để minh hoạ.

## 0. Nền giả định chưa duyệt

**Bổ sung lúc 2026-12-19 03:57 CST, theo lời chủ dự án:** file này được viết trên một số nền giả định mà chủ dự
án chưa duyệt. Những giả định đó là của Claude, gồm:

- Một bước suy luận được viết thành Tuple `(Step, q, (By, r, (p1, ..., pk)))`, trong đó lý do là
  `(By, r, (p1, ..., pk))`.
- Fact "x thuộc S" là Tuple `(Mem, x, S)`. Claude lấy cấu trúc này từ ví dụ trong ghi chú 03/12.
- Tập nhìn thấy của một file gồm kết quả compile của các file nó import và các mục đứng trước nó trong file.
  Claude suy ra điều này từ ghi chú import.
- Các mục trong một file được kiểm tuần tự, và một mục không hợp lệ làm cả lần sửa bị từ chối.
- Ở mục 1, dòng "Chủ dự án chọn: lấy theo ý tưởng versioning của Tables cũ" và dòng "Chủ dự án đưa ra: lý do sinh
  ra kết luận nằm ở trong một bước" ghi lại những câu chủ dự án nói dưới dạng câu hỏi ("tao nghĩ là lấy theo ý
  tưởng cũ, mày thấy sao" và "tao tưởng lý do q được sinh ra là nằm ở trong 1 bước? nhỉ"), chứ chưa phải quyết
  định.

## 1. Những gì đã chốt

- **Chủ dự án chọn:** lấy theo ý tưởng versioning của Tables cũ, ở mức ý tưởng. Version và thay đổi là fact
  nằm trong ontology, không có gì bị xoá, và bộ hiện hành được suy ra. Các tên như `Holds`, `AddedAt`,
  `RemovedAt`, `Next` của Tables cũ chưa được tính.
- **Chủ dự án chốt:** lý do được version cùng với mệnh đề, để hỏi được "ở version vₖ, hệ tin q vì sao".
- **Claude đề xuất, chủ dự án đồng ý:** khi compile lại một file, handle mà file đó khai báo lại thì trỏ về
  entity cũ. Lỗi "tạo handle đã có" chỉ xảy ra khi hai khai báo của cùng một handle cùng tồn tại.
- **Chủ dự án đưa ra:** lý do sinh ra kết luận nằm ở trong một bước, chứ không phải một entity đứng riêng trỏ
  tới bước.

## 2. Đề xuất triển khai

Mô tả bằng những gì xảy ra khi LLM sửa một file `f`.

**Bước 1. Compile `f`.**
Compiler đọc `f` mới và xử lý từng mục theo thứ tự trong file. Mỗi mục được kiểm trên tập nhìn thấy của `f`.
Tập nhìn thấy gồm kết quả compile hiện tại của các file mà `f` import, trực tiếp hay bắc cầu, cộng với các mục
đứng trước nó trong `f`. Với khai báo handle: nếu `f` đã khai báo handle đó ở lần compile trước thì handle trỏ
về entity cũ, còn nếu không thì hệ thống tạo entity Declared mới. Với fact, ví dụ "x thuộc S", hệ thống đưa
Tuple `(Mem, x, S)` vào kết quả compile của `f`. Với bước, hệ thống đọc Tuple
`(Step, q, (By, r, (p1, ..., pk)))`: `q` là kết luận, còn `(By, r, (p1, ..., pk))` là lý do. Hệ thống kiểm `r`
và `p1, ..., pk` có nằm trong tập nhìn thấy không, và `q` có đúng là thứ `r` cho ra sau khi thế biến không. Nếu
đúng, bước được đưa vào kết quả compile của `f`, và `q` có lý do nằm trong bước đó. Nếu có một mục nào của `f`
không hợp lệ, cả lần sửa bị từ chối với lỗi của `TBLS.Core`.

**Bước 2. Compile lại các file import `f`.**
Theo thứ tự import, mỗi file `g` import `f`, trực tiếp hay bắc cầu, được kiểm lại toàn bộ trên kết quả compile
mới của `f`. Text của `g` không đổi và không được đọc lại. Hệ thống kiểm lại từng bước đã có trong kết quả
compile của `g`. Bước nào hợp lệ thì nằm trong kết quả mới của `g`. Bước nào không hợp lệ, vì tiền đề của nó
không còn trong tập nhìn thấy của `g`, thì không nằm trong kết quả mới, và kết luận của nó mất lý do đó. Trường
hợp này không làm lần sửa bị từ chối. Bước đó vẫn nằm trong `g` và được kiểm lại mỗi lần `g` được compile lại.
Vì vậy khi tiền đề có lại, bước đó có hiệu lực lại.

**Bước 3. Tính thay đổi.**
Với `f` và với mỗi `g`, hệ thống so kết quả compile mới với kết quả compile cũ. Một mục ở đây là một khai báo,
một fact, hoặc một bước hợp lệ. Phép so cho ra hai tập: E gồm các cặp (mục, file) được thêm, và L gồm các cặp
(mục, file) bị bỏ. Nếu cả E và L đều rỗng thì dừng ở đây và không tạo version.

**Bước 4. Tạo version.**
Hệ thống tạo entity vₙ và ghi các fact về nó: vₙ đi sau vₙ₋₁, timestamp, `f` cùng phiên bản của nó, và nhãn nếu có. Với mỗi
cặp (x, file) thuộc E, hệ thống ghi "x được thêm vào kết quả compile của file đó ở vₙ". Với mỗi cặp thuộc L, hệ
thống ghi "x bị bỏ khỏi kết quả compile của file đó ở vₙ". Cuối cùng, hệ thống ghi tiên đề đóng của vₙ: "ở vₙ,
những gì bị bỏ là đúng tập L". Các fact này nằm ở phần không gian chỉ hệ thống ghi được.

**Bước 5. Chốt.**
Persistence ghi trong một lần ghi append-only:

- các entity mới: entity Declared kèm handle và file khai báo nó, Tuple của các fact mới, và Tuple của các bước
  mới, mà lý do nằm sẵn bên trong;
- các fact version của vₙ;
- diff text của `f` so với bản trước, và text hiện tại của `f`.

Ghi xong thì runtime áp kết quả compile mới của `f` và của các `g`. Nếu bất kỳ bước nào trước đó lỗi, trạng
thái thật và số version đều không đổi.

**Bộ hiện hành.**
Kết quả compile hiện tại của một file là những mục đã được thêm vào kết quả của file đó và chưa bị bỏ. Tập nhìn
thấy của một file được dựng từ kết quả compile của những file nó import. Khi load từ database, runtime dựng lại
kết quả compile của mọi file từ các fact version, không cần compile lại text.

**Hỏi quá khứ.**
Hỏi "ở vₖ, trong file `g`, q được tin vì sao" thì hệ thống tìm những bước có kết luận q nằm trong kết quả compile
của `g` ở vₖ. Lý do nằm sẵn trong từng bước đó. Nếu cần bằng chứng rằng một mục có hiệu lực ở vₖ, hệ dựng nó
khi được hỏi: mục đó được thêm ở vₐ, rồi với từng version sau đó tới vₖ, tiên đề đóng của version đó cho thấy
mục không bị bỏ. Text của `f` ở vₖ có được bằng cách áp ngược các diff lên bản hiện tại.

## 3. Những điểm chưa quyết

1. Một bước không hợp lệ nằm trong chính `f` làm cả lần sửa bị từ chối, còn một bước không hợp lệ nằm trong file
   import `f` thì không. Cách chia này có được giữ không.
2. Khi `f` bỏ một handle mà `g` đang dùng, lần sửa bị từ chối, hay được nhận và `g` bị đánh dấu là lỗi.
3. Tri thức ghi qua API nằm ở đâu trong tập nhìn thấy của các file, và được version như thế nào.
4. Suy luận trên một version cũ chỉ được đọc, hay được ghi.
5. Handle của entity đã bị bỏ có được dùng lại không. Mục 7 của ghi chú versioning 18/12 đã ghi điểm này là còn
   mở.
6. Cách viết bước và lý do thành Tuple ở bước 1 là của Claude, chưa được duyệt.
7. Mâu thuẫn giữa sửa thẳng fact cũ và thêm tri thức dạng "ở thời điểm (...) thì (...)" khi thế giới thay đổi
   vẫn chưa được giải quyết. Đề xuất này chỉ nói về việc sửa file.

## 4. Chỗ khác với các ghi chú trước

Với ghi chú versioning ngày 18/12 (`2026-12-18-versioning.md`, đã xoá, còn trong commit `3d9cec5`):

- Mục 3 (versioning của file bằng diff, số phiên bản và timestamp) được giữ nguyên.
- Mục 4 ghi lịch sử mệnh đề thành bản ghi, là dữ liệu của cơ chế. Trong đề xuất này, lịch sử là fact nằm trong
  ontology, theo ý tưởng Tables cũ. Thứ được ghi là việc một mục được thêm vào hay bị bỏ khỏi kết quả compile của
  một file, chứ không phải việc một mệnh đề thuộc hay không thuộc một tập chung.
- Mục 5, bước 4 (lần ngược theo lý do để đánh dấu kết luận) được thay bằng bước 2 của đề xuất này: các file
  import `f` được kiểm lại toàn bộ trên kết quả compile mới của `f`.
- Mục 6 (bộ đếm phiên bản của không gian, một lần sửa là một phiên bản, có nhãn) được giữ, với phiên bản là
  entity vₙ trong ontology thay vì một bộ đếm của cơ chế.
- Mục 2 (thế giới thay đổi thì sửa thẳng fact cũ) không đổi. Điểm 7 ở mục 3 của ghi chú này ghi lại rằng chủ đề
  đó vẫn đang được bàn.

Với các ghi chú khác:

- Mục 8 của [2026-12-17-kien-truc-he-thong.md](2026-12-17-kien-truc-he-thong.md) nói mỗi mệnh đề trong tập được
  phép áp dụng được ghi kèm mọi lý do. Trong đề xuất này, lý do nằm trong bước, và đơn vị là kết quả compile của
  từng file.
- Điểm 5 của [2026-12-18-compile-va-import.md](2026-12-18-compile-va-import.md) nói tạo một handle đã có thì báo
  lỗi. Mục 1 ở trên làm rõ rằng khai báo lại handle khi compile lại cùng một file không phải lỗi.

Các ghi chú trước được giữ nguyên nội dung.
