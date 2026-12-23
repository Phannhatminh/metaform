# 06. Projection và góc nhìn

Tài liệu này đi theo mạch của [ghi chú 21/12](../notes/2026-12-21-projection-va-goc-nhin.md), và thêm những gì chốt ngày 22/12.

Mỗi điểm ghi rõ ai đưa ra. "Claude đề xuất" nghĩa là chủ dự án chưa duyệt.

## 0. Nguồn gốc câu hỏi

Ngày 14/10/2026, trong app Tables bản rooms (chat `4bac4a0b`, tin 26 đến 30, file
`tables-rooms/data/spaces/root/chats/4bac4a0b/chat.json`), chủ dự án hỏi:

> trong owner's idea thì mình có một đối tượng là cái điện thoại. trong Lan's idea, mình cũng có điện
> thoại. sau đó, cuối cùng, là mình có cái object "điện thoại" được ghi trong báo cáo. vấn đề là, ko có cái
> gì là source of truth cả. [...] vậy thì, ba cái "điện thoại" đó có còn cùng là một object?

Hồi đó chủ dự án nói thêm: X (cái mà ba cái điện thoại cùng chỉ tới) phải tồn tại trong hệ thống, nhưng không
vào qua lời hay văn bản nào, mà LLM phải nhận ra và tự dựng.

## 1. Ba entity riêng

**Chủ dự án đưa ra:** có ba entity khác nhau: điện thoại (báo cáo), điện thoại (Lan), điện thoại (owner). Phần
trong ngoặc chỉ để phân biệt, không có nghĩa cái điện thoại thuộc về Lan hay owner.

Khi hoá ra cả ba nói về cùng một cái điện thoại thì phải nối chúng lại. Cách đơn giản nhất là có một entity
"điện thoại", và quan hệ `equals` nối nó tới ba entity kia. Cách nối này sau đó được thay bằng mục 2 và mục 3.

## 2. Quan hệ Projection

**Chủ dự án đưa ra:** dựng Lan, owner, báo cáo thành entity, và có quan hệ ba ngôi Projection:

$$(x, a, a') \in \text{Projection}$$

nghĩa là $a'$ là projection của $a$ dưới view của $x$. Ở đây $a$ là cái điện thoại, còn $a'$ là cái điện thoại
như $x$ hình dung.

**Chủ dự án đưa ra:** tạm coi Projection là quan hệ, không phải hàm. Lý do chủ dự án nêu: để chứa trường hợp
điện thoại 1 và điện thoại 2 đều là projection của điện thoại thật dưới view của Lan.

## 3. Tạo entity gốc ngay khi được nhắc, nối bằng equals

**Chủ dự án chọn:** khi ai đó nhắc tới một thứ, tạo luôn entity gốc $a$, không cần khái niệm mới. Khi hai entity
gốc hoá ra là một thì dùng `equals` giữa chúng. (Thay cho cách chỉ tạo entity gốc sau khi đã nhận ra các lần
nhắc là một.)

Với ba cái điện thoại, lúc mới nghe thì có:

$$(\text{Lan}, a, a_{Lan}),\ (\text{owner}, b, b_{owner}),\ (\text{báo cáo}, c, c_{bc}) \in \text{Projection}$$

Lúc nhận ra cả ba là một thì thêm: $a$ equals $b$, và $b$ equals $c$.

**Chốt ngày 22/12, trong [ví dụ 2](07-vi-du-mo-hinh-hoa.md):** chỉ các entity gốc equals nhau. $a_{Lan}$,
$b_{owner}$ và $c_{bc}$ vẫn là ba thứ riêng. Nếu cho chúng equals nhau thì lời của ba bên dồn hết lên một
entity, và mất dấu ai nói gì. Nếu nhận nhầm thì rút `equals` ra, lời của từng bên vẫn nguyên.

Áp vào câu hỏi ở mục 0: ba cái "điện thoại" trong lời của ba bên là ba object khác nhau. Còn cái mà chúng cùng
chỉ tới thì là một, khi các entity gốc đã được nối bằng `equals`.

## 4. Biết về điều người khác nghĩ: chiếu chính quan hệ Projection

Tình huống: Lan nghĩ điện thoại màu xanh, thực ra nó màu đen. Hoàng biết nó màu đen, và biết Lan nghĩ nó màu
xanh.

**Chủ dự án đưa ra:** chiếu luôn quan hệ Projection vào Hoàng. Kết quả $P_H$ là hình dung của Hoàng về quan hệ
Projection, không phải chính quan hệ đó.

**Chốt ngày 22/12, trong [ví dụ 3](07-vi-du-mo-hinh-hoa.md):** bên trong $P_H$ là điều Hoàng nghĩ về Lan:

$$(\text{Lan}, a_H, q) \in P_H$$

Đọc là: theo Hoàng, Lan hình dung cái điện thoại này thành $q$. Có ba thứ dễ lẫn với nhau:

| | Là gì | Màu |
|---|---|---|
| $a_L$ | Cái điện thoại như Lan nghĩ | xanh |
| $a_H$ | Cái điện thoại như Hoàng nghĩ | đen |
| $q$ | Cái điện thoại mà Hoàng cho là Lan nghĩ | xanh |

$q$ phải tách khỏi $a_L$, vì Hoàng có thể nhầm về Lan. Nếu Hoàng tưởng Lan nghĩ nó màu đỏ thì $q$ đỏ, còn $a_L$
vẫn xanh.

## 5. Tài liệu như một view

**Chủ dự án đưa ra:**
- Tài liệu D chứa entity công ty A, doanh nghiệp B, công ty TNHH G, với "TNHH" được định nghĩa theo văn bản X.
  Ngoài D cũng có các doanh nghiệp thật và quan hệ giữa chúng.
- Phải mô hình hoá văn bản X ở ngoài D, và projection của X ở trong D. X_D về bản chất không thể bằng X.
- Muốn dùng X trong D để suy ra TNHH nghĩa là gì thì phải giả định D không hiểu sai X.
- Mô hình hoá chuẩn chuyện này rất unobvious và painful.

**Response của Claude** (trả lời ngày 21/12, chép nguyên văn):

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

**Chốt ngày 22/12:** mô hình này là [ví dụ 4](07-vi-du-mo-hinh-hoa.md). Riêng ý "hệ thống tự bung ra các bước" ở
đoạn cuối vẫn là đề xuất, và phải xem lại, vì [Metaform không tự suy ra gì](01-muc-dich.md).

## 6. Tài liệu, lời nói và thực tế là ba thứ riêng

**Chủ dự án đưa ra:**
- Thường thì, và thậm chí nên, mô hình hoá ngây thơ theo tài liệu: có công ty X, Y, và các fact tài liệu ghi.
  Thường vẫn ổn vì LLM track lại được fact lấy từ tài liệu nào.
- Cái sợ nhất là lẫn giữa mô hình doanh nghiệp ở trong tài liệu và mô hình doanh nghiệp mà chính hệ thống
  đang mô hình hoá trong thực tế. Mô hình thế giới lúc đó có: doanh nghiệp, tài liệu, và mô hình doanh
  nghiệp mà tài liệu đang mô hình.
- Hợp đồng bảo 5 tỉ, người ta nói 8 tỉ, và thực tế là một con số nào đó: ba thứ riêng.
- LLM khoẻ làm tốt trên setup này nếu được setup ra cho nó. Không thì bình thường nó không tự nghĩ ra cách mô
  hình hoá chặt như vậy.
- Cách setup này thực sự là những gì xảy ra trong suy nghĩ, dù người ta chạy các suy luận đó phát một.

**Chốt ngày 22/12:** chuyện 5 tỉ và 8 tỉ được viết thành mô hình ở [ví dụ 5](07-vi-du-mo-hinh-hoa.md).

## 7. View không phải là không gian

**Claude suy ra** từ [tài liệu 03](03-khong-gian-va-entity.md): $(x, a, a')$ là một Tuple, mà mọi thành phần của
một Tuple phải cùng một không gian. Vì vậy $a$ và $a'$ ở cùng một không gian. View của Lan không phải là một thế
giới riêng, mà nằm trong cùng thế giới với cái điện thoại.

## 8. Đề xuất của Claude, chưa duyệt

- Thuộc tính được ghi lên projection, không lên entity gốc. Ví dụ màu xanh ghi lên $a_L$, màu đen ghi lên $a_H$.
  Ví dụ 3 và ví dụ 5 đang dùng cách này.
- Quan hệ và giá trị cũng chiếu được, ví dụ $Color_H$, $xanh_H$, để mô tả hai người dùng cùng một chữ mà hiểu
  khác nhau. Mặc định dùng chung, chỉ chiếu khi có dấu hiệu hiểu khác.
- Luật viết cho Projection không tự áp cho $P_H$. Muốn suy luận thay Hoàng thì phải chiếu luật sang. Chưa quyết
  mặc định là tự chiếu mọi luật, hay chỉ chiếu luật có căn cứ là Hoàng biết.
- Với tài liệu: chiếu từng mệnh đề $\varphi$ thành $\varphi_D$. Hai loại giả định: chiều vào
  ($\varphi \Rightarrow \varphi_D$, D hiểu đúng) và chiều ra ($\varphi_D \Rightarrow \varphi$, D nói đúng). Chỉ
  chiếu những mệnh đề mà câu hỏi đang cần.
- Compiler báo lỗi khi có `equals` giữa một entity trong view và một entity ngoài view. Đề xuất này đụng với
  $T_D = T_X$ ở mục 5, là một dấu bằng đúng loại đó. Chưa giải quyết.
- Cú pháp minh hoạ: khối `trong D:` để LLM viết ngây thơ, compiler tự sinh các dòng Projection; dòng
  `tin D về: ...` là giả định chiều ra.
- Mọi thứ đi vào hệ thống đều là "x nói thế". Kết luận về thực tế là một bước riêng có lý do. Chưa đủ căn cứ
  thì giá trị thật để chưa biết.

## 9. Còn mở

- Projection là quan hệ chỉ là tạm.
- Ai tạo ra một projection mới: LLM, người dùng, hay compiler.
- Ai quyết định `equals` giữa hai entity gốc, và rút nó ra thế nào khi nhầm.
- LLM dựa vào đâu để nhận ra $\varphi_D$ là projection của $\varphi$.
- `equals` giữa một thứ trong view và một thứ ngoài view có được phép không (mục 8).

**Nguồn:** [ghi chú 21/12](../notes/2026-12-21-projection-va-goc-nhin.md), và các ví dụ chốt ngày 22/12 ở
[tài liệu 07](07-vi-du-mo-hinh-hoa.md).
