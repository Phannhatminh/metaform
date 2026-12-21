# Projection và góc nhìn (2026-12-21)

**Ghi lúc:** 2026-12-21 15:58 CST. Bàn trong phiên chat giữa chủ dự án và Claude, đêm 20 sang 21/12.

Ghi chú trước là [2026-12-19-ke-hoach-build.md](2026-12-19-ke-hoach-build.md).

Mỗi điểm ghi rõ ai đưa ra. "Claude đề xuất" nghĩa là chủ dự án chưa duyệt.

## 0. Nguồn gốc câu hỏi

Ngày 14/10/2026, trong app Tables bản rooms (chat `4bac4a0b`, tin 26 đến 30, file
`tables-rooms/data/spaces/root/chats/4bac4a0b/chat.json`), chủ dự án hỏi:

> trong owner's idea thì mình có một đối tượng là cái điện thoại. trong Lan's idea, mình cũng có điện
> thoại. sau đó, cuối cùng, là mình có cái object "điện thoại" được ghi trong báo cáo. vấn đề là, ko có cái
> gì là source of truth cả. [...] vậy thì, ba cái "điện thoại" đó có còn cùng là một object?

Hồi đó chủ dự án nói thêm: X (cái mà ba cái điện thoại cùng chỉ tới) phải tồn tại trong hệ thống, nhưng không
vào qua lời hay văn bản nào, mà LLM phải nhận ra và tự dựng.

## 1. Ba entity riêng, nối bằng equals

**Chủ dự án đưa ra:** có ba entity khác nhau: điện thoại (báo cáo), điện thoại (Lan), điện thoại (owner). Phần
trong ngoặc chỉ để phân biệt, không có nghĩa cái điện thoại thuộc về Lan hay owner. Khi hóa ra cả ba nói về
cùng một cái điện thoại thì có entity "điện thoại", và đơn giản nhất là quan hệ `equals` nối nó tới ba entity
kia.

## 2. Quan hệ Projection

**Chủ dự án đưa ra:** cách khác là dựng Lan, owner, báo cáo thành entity, và có quan hệ ba ngôi Projection:
(x, a, a') ∈ Projection nghĩa là a' là projection của a dưới view của x.

**Chủ dự án đưa ra:** tạm coi Projection là quan hệ, không phải hàm. Lý do chủ dự án nêu: để chứa trường hợp
điện thoại 1 và điện thoại 2 đều là projection của điện thoại thật dưới view của Lan.

## 3. Tạo entity gốc ngay khi được nhắc, nối bằng equals

**Chủ dự án chọn:** khi ai đó nhắc tới một thứ, tạo luôn entity gốc a, không cần khái niệm mới. Khi hai entity
gốc hóa ra là một thì dùng `equals` giữa chúng. (Thay cho cách chỉ tạo entity gốc sau khi đã nhận ra các lần
nhắc là một.)

## 4. Biết về điều người khác nghĩ: chiếu chính quan hệ Projection

Tình huống: Lan nghĩ điện thoại màu xanh, thực ra nó màu đen. Hoàng biết nó màu đen, và biết Lan nghĩ nó màu
xanh.

**Chủ dự án đưa ra:** chiếu luôn quan hệ Projection vào Hoàng. Kết quả P_H là hình dung của Hoàng về quan hệ
Projection, không phải chính quan hệ đó.

## 5. Tài liệu như một view

**Chủ dự án đưa ra:**
- Tài liệu D chứa entity công ty A, doanh nghiệp B, công ty TNHH G, với "TNHH" được định nghĩa theo văn bản X.
  Ngoài D cũng có các doanh nghiệp thật và quan hệ giữa chúng.
- Phải mô hình hóa văn bản X ở ngoài D, và projection của X ở trong D. X_D về bản chất không thể bằng X.
- Muốn dùng X trong D để suy ra TNHH nghĩa là gì thì phải giả định D không hiểu sai X.
- Mô hình hóa chuẩn chuyện này rất unobvious và painful.

## 6. Tài liệu, lời nói và thực tế là ba thứ riêng

**Chủ dự án đưa ra:**
- Thường thì, và thậm chí nên, mô hình hóa ngây thơ theo tài liệu: có công ty X, Y, và các fact tài liệu ghi.
  Thường vẫn ổn vì LLM track lại được fact lấy từ tài liệu nào.
- Cái sợ nhất là lẫn giữa mô hình doanh nghiệp ở trong tài liệu và mô hình doanh nghiệp mà chính hệ thống
  đang mô hình hóa trong thực tế. Mô hình thế giới lúc đó có: doanh nghiệp, tài liệu, và mô hình doanh
  nghiệp mà tài liệu đang mô hình.
- Hợp đồng bảo 5 tỉ, người ta nói 8 tỉ, và thực tế là một con số nào đó: ba thứ riêng.
- LLM khỏe làm tốt trên setup này nếu được setup ra cho nó. Không thì bình thường nó không tự nghĩ ra cách mô
  hình hóa chặt như vậy.
- Cách setup này thực sự là những gì xảy ra trong suy nghĩ, dù người ta chạy các suy luận đó phát một.

**Response của Claude** (trả lời ví dụ tài liệu D ở mục 5, chép nguyên văn):

> Đúng, và cái khó thấy nhất là ở chỗ người đọc bình thường làm hết mấy bước đó trong một nhịp mà không biết
> mình đang giả định. Thử viết ra bằng đúng Projection và equals, coi $D$ là một view giống như Lan với Hoàng.
>
> 1. **Ngoài đời** có $A, B, G$, văn bản $X$, và quan hệ $R$ giữa $A$ với $B$. Gọi $T_X$ là khái niệm TNHH do
>    $X$ định nghĩa, ví dụ $X$ quy định: công ty nào thuộc $T_X$ thì thành viên chỉ chịu trách nhiệm trong
>    phạm vi vốn góp.
> 2. **Trong $D$** là các projection:
>    $$(D, A, A_D),\ (D, B, B_D),\ (D, G, G_D),\ (D, X, X_D),\ (D, R, R_D) \in \text{Projection}$$
> 3. **Những gì $D$ nói** đều là về các projection đó:
>    $$(A_D, B_D) \in R_D, \qquad G_D \in T_D, \qquad T_D \text{ được định nghĩa theo } X_D$$
>    $T_D$ là chữ "TNHH" như $D$ dùng. Tới đây vẫn chưa biết nó nghĩa là gì, vì $D$ chỉ trỏ sang $X_D$ chứ
>    không chép định nghĩa ra.
> 4. **Giả định thứ nhất: $D$ không hiểu sai $X$.** Nhờ nó mới có
>    $$T_D = T_X$$
>    Từ đó $G_D \in T_X$, và suy ra được: *theo $D$*, thành viên của $G$ chỉ chịu trách nhiệm trong phạm vi
>    vốn góp.
> 5. **Giả định thứ hai, rất dễ bị bỏ sót: $D$ nói đúng về $G$.** Kết luận ở bước 4 mới là về $G_D$. Muốn nói
>    về $G$ thật thì còn cần tin rằng $D$ mô tả đúng $G$. Hai giả định này độc lập: $D$ có thể hiểu $X$ rất
>    chuẩn mà ghi nhầm loại hình của $G$, hoặc ngược lại.
>
> **Vì sao không viết thẳng $X_D = X$ cho gọn?** Vì dấu bằng đi hai chiều. $D$ ghi nhầm năm ban hành của $X$
> thì cái nhầm đó cũng truyền sang $X$ thật. Nên chỉ đặt dấu bằng ở đúng cái $D$ mượn, là khái niệm TNHH.
>
> **Còn một bẫy nữa là phiên bản.** Văn bản luật hay được sửa. $X_D$ là projection của bản nào, bản lúc $D$
> được viết hay bản đang có hiệu lực? Hai bản là hai entity, và chọn nhầm thì $T_X$ khác đi, kéo theo mọi kết
> luận sau đó.
>
> Mô hình thì dài, nhưng mình nghĩ không ai phải viết tay từng dòng. Mẫu "tài liệu này mượn khái niệm từ tài
> liệu kia" lặp đi lặp lại khắp hợp đồng, luật và báo cáo, nên định nghĩa nó một lần trong base ontology là
> dùng lại được. LLM chỉ cần nhận ra "đây là một chỗ mượn khái niệm", rồi hệ thống tự bung ra các bước trên,
> kèm hai giả định được ghi rõ tên. Sau này kết luận có sai thì nhìn vào là biết sai do $D$ hiểu nhầm $X$, hay
> do $D$ ghi nhầm về $G$.

## 7. Đề xuất của Claude, chưa duyệt

- Thuộc tính được ghi lên projection, không lên entity gốc. Ví dụ màu xanh ghi lên a_L, màu đen ghi lên a_H.
- Quan hệ và giá trị cũng chiếu được, ví dụ Color_H, xanh_H, để mô tả hai người dùng cùng một chữ mà hiểu khác
  nhau. Mặc định dùng chung, chỉ chiếu khi có dấu hiệu hiểu khác.
- Luật viết cho Projection không tự áp cho P_H. Muốn suy luận thay Hoàng thì phải chiếu luật sang. Chưa quyết
  mặc định là tự chiếu mọi luật, hay chỉ chiếu luật có căn cứ là Hoàng biết.
- Với tài liệu: chiếu từng mệnh đề φ thành φ_D. Hai loại giả định: chiều vào (φ ⇒ φ_D, D hiểu đúng) và chiều
  ra (φ_D ⇒ φ, D nói đúng). Chỉ chiếu những mệnh đề mà câu hỏi đang cần.
- Compiler báo lỗi khi có `equals` giữa một entity trong view và một entity ngoài view.
- Cú pháp minh họa: khối `trong D:` để LLM viết ngây thơ, compiler tự sinh các dòng Projection; dòng
  `tin D về: ...` là giả định chiều ra.
- Mọi thứ đi vào hệ thống đều là "x nói thế". Kết luận về thực tế là một bước riêng có lý do. Chưa đủ căn cứ
  thì giá trị thật để chưa biết.

## 8. Còn mở

- Projection là quan hệ chỉ là tạm.
- Ai tạo ra một projection mới: LLM, người dùng, hay compiler.
- Ai quyết định `equals` giữa hai entity gốc, và rút nó ra thế nào khi nhầm.
- Có cần quan hệ riêng kiểu InView khi chưa có entity gốc không. (Mục 3 làm điểm này không cần nữa, nếu giữ
  mục 3.)
- LLM dựa vào đâu để nhận ra φ_D là projection của φ.
