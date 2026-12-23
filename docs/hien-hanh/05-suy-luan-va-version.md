# 05. Suy luận và version

## Mỗi kết luận có lý do

Mỗi mệnh đề đang được phép áp dụng được ghi kèm **mọi** lý do khiến nó có mặt ở đó. Khi một mệnh đề đổi hoặc bị bỏ, các lý do dựa
vào nó mất hiệu lực. Kết luận còn ít nhất một lý do thì vẫn đứng. Kết luận không còn lý do nào thì không được áp dụng nữa.

## Một bước suy luận

LLM viết bước ra, Inference kiểm:

1. Luật được dùng có đang được phép áp dụng không.
2. Thế biến vào luật.
3. Từng tiền đề có đang được phép áp dụng không.
4. Kết luận có đúng là thứ luật cho ra không.

Đúng hết thì bước được nhận. Sai một chỗ thì báo lỗi.

**Lý do nằm trong bước (đang nghĩ)**, chứ không phải một entity đứng riêng trỏ tới bước. Một kết luận có nhiều lý do là khi có
nhiều bước cùng ra nó.

**Viết bước thành Tuple (đề xuất):**

```
(Step, q, (By, r, (p1, ..., pk)))
```

`q` là kết luận. `(By, r, (p1, ..., pk))` là lý do: luật `r` và các tiền đề `p1` tới `pk`. Các tên `Step`, `By` chỉ để minh hoạ.

**Tập nhìn thấy (đề xuất).** Mỗi file chỉ được dựa vào kết quả compile của các file nó import, trực tiếp hay bắc cầu, và các mục
đứng trước trong chính nó.

## Khi một file được sửa

Những file import nó được compile lại, và chỉ những kết luận dựa vào phần bị sửa mới mất hiệu lực.

Đường ghi chung ở [tài liệu 02](02-kien-truc.md) áp dụng cho cả lần sửa file: giữ khoá, kiểm, ghi database, Ontology nhận.

Các bước chi tiết dưới đây là **(đề xuất)**. Gọi `f` là file được sửa, `g` là mỗi file import `f`, trực tiếp hay bắc cầu. Một
"mục" là một khai báo, một fact, hoặc một bước.

**Bước 1. Mở.** Runtime mở Ontology, chưa mở thì nhờ Persistence nạp, rồi giữ khoá ghi.

**Bước 2. Đọc `f`.** Compiler đọc text mới của `f` thành các mục. Sai cú pháp thì báo lỗi, dừng.

**Bước 3. Kiểm `f`.** Từng mục được xử lý theo thứ tự trong file, trên tập nhìn thấy của `f`:
- Khai báo handle: lần compile trước `f` đã khai báo handle đó thì trỏ về entity cũ, chưa thì tạo Declared mới.
- Fact, ví dụ `x ∈ S`: đưa vào kết quả compile của `f`.
- Bước suy luận: kiểm như ở trên, đúng thì đưa vào kết quả.

Có một mục không hợp lệ thì cả lần sửa bị từ chối.

**Bước 4. Kiểm lại từng `g`** theo thứ tự import, trên kết quả mới của `f`. Text của `g` không đổi và không được đọc lại. Bước nào
không còn đủ tiền đề thì không nằm trong kết quả mới của `g`, và kết luận của nó mất lý do đó. Việc này không làm lần sửa bị từ
chối. Bước đó vẫn nằm trong `g` và được kiểm lại mỗi lần `g` được compile lại, nên khi tiền đề có lại thì nó có hiệu lực lại.

**Bước 5. Tính thay đổi.** So kết quả mới với kết quả cũ của `f` và của mỗi `g`, ra tập E gồm các cặp (mục, file) được thêm và tập
L gồm các cặp (mục, file) bị bỏ. Cả hai đều rỗng thì dừng, không tạo version.

**Bước 6. Lưu.** Persistence ghi trong một transaction: các entity mới, các thay đổi của version mới, diff text của `f` so với bản
trước, và text hiện tại của `f`. Lỗi thì dừng.

**Bước 7. Nhận.** Ontology nhận kết quả mới của `f` và của các `g`, rồi Runtime nhả khoá.

Dừng trước bước 7 thì những gì được phép áp dụng và số version đều không đổi. Entity lỡ tạo trong một lần bị từ chối thì xử lý
thế nào là **(mở)**: chúng không được phép áp dụng nên không làm sai kết luận nào, nhưng vẫn nằm trong kho.

## Version

Mọi ý tưởng về versioning tạm thời đều là **(đề xuất)**, theo lời chủ dự án ngày 22/12, kể cả những điểm ghi chú 19/12 xếp vào mục
"đã chốt".

**Lý do được version cùng với mệnh đề (đề xuất),** để hỏi được "ở version vₖ, hệ tin q vì sao".

**Theo ý tưởng của Tables cũ (đề xuất):** version và thay đổi là fact nằm trong ontology, không có gì bị xoá, và bộ hiện hành
được suy ra.

**Cách làm (đề xuất):**

- Mỗi version là một entity vₙ, đi sau vₙ₋₁, có timestamp, file được sửa cùng phiên bản của nó, và nhãn nếu có.
- Với mỗi cặp trong E, ghi "x được thêm vào kết quả compile của file đó ở vₙ". Với mỗi cặp trong L, ghi "x bị bỏ khỏi kết quả
  compile của file đó ở vₙ".
- Kèm một tiên đề đóng của vₙ: "ở vₙ, những gì bị bỏ là đúng tập L".
- Các fact này nằm ở phần chỉ hệ thống ghi được, trong cùng Ontology với những gì chúng nhắc tới, vì một Tuple không ghép entity
  của hai không gian.

**Bộ hiện hành (đề xuất).** Kết quả hiện tại của một file là những mục đã được thêm vào và chưa bị bỏ. Khi nạp từ database, kết quả
của mọi file được dựng lại từ các thay đổi đã ghi, không compile lại text.

**Các thay đổi nằm ở `Log` hay là fact (mở).** Kiến trúc có `Log` là một phần riêng của Ontology, còn cách của Tables cũ ghi lịch sử
thành fact, tức là entity trong `EntityStore`. Claude nghiêng về để chúng ở `Log`, vì đơn giản hơn và cần thì vẫn sinh fact ra được.

## Hỏi về quá khứ

**(đề xuất)** Hỏi "ở vₖ, trong file `g`, q được tin vì sao" thì tìm những bước có kết luận q nằm trong kết quả của `g` ở vₖ. Lý do
nằm sẵn trong từng bước.

Cần bằng chứng rằng một mục có hiệu lực ở vₖ thì dựng khi được hỏi: mục đó được thêm ở vₐ, rồi với từng version sau đó tới vₖ, tiên
đề đóng cho thấy nó không bị bỏ. Text của `f` ở vₖ có được bằng cách áp ngược các diff lên bản hiện tại.

**Nguồn:** [19/12, versioning](../notes/2026-12-19-de-xuat-versioning.md), [17/12, mục 8](../notes/2026-12-17-kien-truc-he-thong.md),
[18/12, import](../notes/2026-12-18-compile-va-import.md), [18/12, lazy](../notes/2026-12-18-metaform-lazy.md),
[22/12, kiến trúc tổng thể](../notes/2026-12-22-kien-truc-tong-the.md).
