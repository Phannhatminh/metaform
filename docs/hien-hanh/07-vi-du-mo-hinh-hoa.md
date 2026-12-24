# 07. Ví dụ mô hình hoá

Chủ dự án chốt cách trình bày này ngày 22/12/2026. Mỗi mục kể tình huống trước, rồi gộp toàn bộ mô hình vào một khối "Bản hoàn
chỉnh".

**Cách đọc**

- `x ∈ S`: x thuộc S. `(x, a, a') ∈ Projection`: a' là hình dung của x về a. Xem [tài liệu 06](06-goc-nhin.md).
- "`GROUP` là một tập" là fact `GROUP ∈ SET`. Xem [tài liệu 03](03-khong-gian-va-entity.md).
- Dòng bắt đầu bằng `--` là chú thích. Sau "vì" là lý do của một kết luận.
- **(thêm)**: phần Claude điền cho đủ, không có trong ghi chú gốc.
- Cú pháp chỉ để minh hoạ.

| Mục | Cho thấy |
|---|---|
| [1. Lý thuyết nhóm](#1-lý-thuyết-nhóm) | Viết luật một lần, dùng lại cho mọi thứ thoả nó |
| [2. Ba cái điện thoại](#2-ba-cái-điện-thoại) | Nhiều bên nói về một thứ, chưa biết có phải là một không |
| [3. Hoàng biết Lan nghĩ gì](#3-hoàng-biết-lan-nghĩ-gì) | Biết về suy nghĩ của người khác |
| [4. Tài liệu D nói G là công ty TNHH](#4-tài-liệu-d-nói-g-là-công-ty-tnhh) | Suy từ tài liệu ra thực tế cần những giả định nào |
| [5. Hợp đồng 5 tỉ, người ta nói 8 tỉ](#5-hợp-đồng-5-tỉ-người-ta-nói-8-tỉ) | Hai nguồn nói khác nhau |

Ví dụ "ông A được thăng chức do ông B duyệt" đang gác lại, vì chủ dự án chưa duyệt cách viết.

---

## 1. Lý thuyết nhóm

**Muốn gì.** Dựng lý thuyết nhóm một lần. Sau đó có group mới thì dùng được ngay mọi luật và định lý.

**Lý thuyết.** Có một tập `GROUP`. Phần tử của nó là các group, và phải thoả các tiên đề. `Carrier(G)` là tập phần tử của G, `Op(G)` là phép toán của G:
```
với mọi G ∈ GROUP, với mọi a, b, c ∈ Carrier(G):
    Op(G)(Op(G)(a, b), c) = Op(G)(a, Op(G)(b, c))
```
Còn có tiên đề đơn vị, tiên đề nghịch đảo, và các định lý đã chứng minh sẵn, như: phần tử đơn vị là duy nhất.

**Thêm một group.** Import lý thuyết, tạo `Z6`, rồi giả định:
```
Z6 ∈ GROUP
```

**Được gì.** Luật nói về mọi `G ∈ GROUP`, mà Z6 là một G như thế. Thế G bằng Z6 thì luật và định lý áp được ngay, không phải chép hay chứng minh lại.

**Dựa vào đâu.** Các kết luận đó dựa vào `Z6 ∈ GROUP`. Bỏ nó đi thì chúng mất lý do, còn lý thuyết nhóm không bị ảnh hưởng. Đây là giả định: Metaform chưa kiểm Z6 có thật sự thoả các tiên đề không.

**Phát triển tiếp.** Abelian group là một file khác, import lý thuyết nhóm rồi thêm luật giao hoán. Phải nói `ABELIAN ⊆ GROUP` **(thêm)** thì phần tử của nó mới hưởng luật của `GROUP`.

**Bản hoàn chỉnh:**
```
-- ===== group.mtx =====
GROUP là một tập

(assoc)     với mọi G ∈ GROUP, với mọi a, b, c ∈ Carrier(G):
                Op(G)(Op(G)(a, b), c) = Op(G)(a, Op(G)(b, c))

(unit)      với mọi G ∈ GROUP, có e ∈ Carrier(G) sao cho
            với mọi a ∈ Carrier(G):                            -- (thêm)
                Op(G)(e, a) = a  và  Op(G)(a, e) = a

(inverse)   với mọi G ∈ GROUP, với mọi a ∈ Carrier(G),
            có b ∈ Carrier(G) sao cho                          -- (thêm)
                Op(G)(a, b) và Op(G)(b, a) đều là đơn vị của G

(unique identity)  định lý, đã chứng minh sẵn:
            mọi G ∈ GROUP chỉ có một phần tử đơn vị

-- ===== abelian.mtx =====
import group.mtx
ABELIAN là một tập
ABELIAN ⊆ GROUP                                                -- (thêm)

(comm)      với mọi G ∈ ABELIAN, với mọi a, b ∈ Carrier(G):
                Op(G)(a, b) = Op(G)(b, a)

-- ===== z6.mtx =====
import group.mtx
Z6 là một entity
Z6 ∈ GROUP                                                     -- giả định

-- suy ra
với mọi a, b, c ∈ Carrier(Z6):
    Op(Z6)(Op(Z6)(a, b), c) = Op(Z6)(a, Op(Z6)(b, c))
                             -- vì (assoc) và Z6 ∈ GROUP
Z6 chỉ có một phần tử đơn vị
                             -- vì (unique identity) và Z6 ∈ GROUP
```

---

## 2. Ba cái điện thoại

**Tình huống.** Lan nói tới một cái điện thoại, owner nói tới một cái, báo cáo ghi một cái. Không bên nào là source of truth. Chúng có phải cùng một object không?

**Lúc mới nghe.** Mỗi lần nhắc tạo một entity gốc, là cái điện thoại đang được nói tới. Cái mà từng bên hình dung là một entity khác:
```
(Lan, a, a_Lan) ∈ Projection
(owner, b, b_owner) ∈ Projection
(báo cáo, c, c_bc) ∈ Projection
```
Lan kể gì thì đó là điều về `a_Lan`, chưa phải điều về `a`.

**Lúc nhận ra là một:**
```
a equals b
b equals c
```
Ba hình dung giờ là về cùng một cái điện thoại, và đặt cạnh nhau để so được. Nhưng chúng không equals nhau. Nếu cho equals nhau thì lời của ba bên dồn hết lên một entity, và mất dấu ai nói gì.

**Nếu nhận nhầm.** Rút `b equals c` ra, lời của ba bên vẫn nguyên. Ai quyết `equals` và rút thế nào thì còn mở.

**Nếu Lan tưởng một cái là hai.** Một cái thật có hai hình dung dưới view của Lan. Hàm chỉ cho một kết quả, nên chủ dự án tạm coi Projection là quan hệ.

**Bản hoàn chỉnh:**
```
-- người và nguồn
Lan, owner, báo cáo

-- entity gốc, tạo ngay khi được nhắc
a                                   -- cái Lan nói tới
b                                   -- cái owner nói tới
c                                   -- cái báo cáo ghi

-- hình dung của từng bên
(Lan,     a, a_Lan)   ∈ Projection
(owner,   b, b_owner) ∈ Projection
(báo cáo, c, c_bc)    ∈ Projection

-- khi nhận ra cả ba là một
a equals b
b equals c

-- suy ra
a equals c                          -- vì a equals b, b equals c
(Lan,   c, a_Lan)   ∈ Projection    -- vì (Lan, a, a_Lan) và a equals c
(owner, c, b_owner) ∈ Projection    -- vì (owner, b, b_owner) và b equals c

-- KHÔNG có
--   a_Lan equals b_owner
--   b_owner equals c_bc


-- ===== trường hợp khác: Lan tưởng một cái là hai =====
(Lan, a, m1) ∈ Projection
(Lan, a, m2) ∈ Projection           -- m1 và m2 khác nhau
```

---

## 3. Hoàng biết Lan nghĩ gì

**Tình huống.** Lan nghĩ điện thoại màu xanh, thực ra nó màu đen. Hoàng biết nó màu đen, và biết Lan nghĩ nó màu xanh.

**Lan và Hoàng nghĩ gì về cái điện thoại:**
```
(Lan, a, a_L) ∈ Projection
(Hoàng, a, a_H) ∈ Projection
```
`a` màu đen, `a_L` màu xanh, `a_H` màu đen. Không mâu thuẫn, vì là màu của các entity khác nhau. Ghi màu lên hình dung ban đầu là Claude đề xuất ngày 21/12.

**Mới được một nửa.** Chưa có gì nói Hoàng biết Lan nghĩ gì.

**Nửa còn lại.** "Lan hình dung `a` thành `a_L`" là một điều về quan hệ Projection. Nên chiếu chính quan hệ đó vào Hoàng:
```
(Hoàng, Projection, P_H) ∈ Projection
```
`P_H` là quan hệ Projection như Hoàng hình dung. Bên trong nó là điều Hoàng nghĩ về Lan **(thêm)**:
```
(Lan, a_H, q) ∈ P_H
```
Đọc là: theo Hoàng, Lan hình dung cái điện thoại này thành `q`.

**Vì sao cần `q`.** `a_L` là điều Lan nghĩ thật, `q` là điều Hoàng cho là Lan nghĩ. Ở đây cả hai cùng xanh, nên Hoàng hiểu đúng Lan. Nếu Hoàng tưởng Lan nghĩ nó màu đỏ thì `q` đỏ, còn `a_L` vẫn xanh.

**Bản hoàn chỉnh:**
```
-- người
Lan, Hoàng

-- thực tế
a                                        -- cái điện thoại
a màu đen

-- Lan nghĩ gì về cái điện thoại
(Lan, a, a_L) ∈ Projection
a_L màu xanh

-- Hoàng nghĩ gì về cái điện thoại
(Hoàng, a, a_H) ∈ Projection
a_H màu đen

-- Hoàng nghĩ gì về suy nghĩ của Lan
(Hoàng, Projection, P_H) ∈ Projection
(Lan, a_H, q) ∈ P_H                      -- (thêm)
q màu xanh                               -- (thêm)

-- đọc ra
Lan nhầm về cái điện thoại               -- a_L xanh, a đen
Hoàng đúng về cái điện thoại             -- a_H đen, a đen
Hoàng đúng về suy nghĩ của Lan           -- q xanh, a_L xanh
```

---

## 4. Tài liệu D nói G là công ty TNHH

**Tình huống.** D nhắc tới công ty A, doanh nghiệp B, và công ty TNHH G, với "TNHH" định nghĩa theo văn bản X. X quy định thành viên công ty TNHH chỉ chịu trách nhiệm trong phạm vi vốn góp. Từ D, kết luận được gì về G?

**Ngoài đời** có `A`, `B`, `G`, văn bản `X`, và quan hệ `R` giữa A và B. `T_X` là tập các công ty TNHH theo định nghĩa của X.

**Trong D** chỉ có hình dung của D về chúng:
```
(D, A, A_D), (D, B, B_D), (D, G, G_D), (D, X, X_D), (D, R, R_D) ∈ Projection
```

**D nói ba điều,** đều về các hình dung:
```
(A_D, B_D) ∈ R_D
G_D ∈ T_D
T_D được định nghĩa theo X_D
```
`T_D` là chữ "TNHH" như D dùng. D chỉ trỏ sang X chứ không chép định nghĩa, nên tới đây chưa biết `G_D ∈ T_D` kéo theo điều gì.

**Giả định thứ nhất: D không hiểu sai X,** tức `T_D = T_X`. Từ đó có `G_D ∈ T_X`, và quy định của X áp được. Kết luận này mới là **theo D**.

**Giả định thứ hai: D nói đúng về G.** Phải có nó thì mới sang được `G ∈ T_X`, và kết luận mới là về G thật. Đây là giả định rất dễ bị bỏ sót.

**Hai giả định độc lập.** D hiểu đúng X mà ghi nhầm loại hình của G thì mất phần về G thật, còn phần "theo D" vẫn đứng. D hiểu sai X thì mất cả hai.

**Vì sao không viết thẳng `X_D = X`.** Dấu bằng đi hai chiều. D ghi nhầm năm ban hành của X thì cái nhầm truyền sang X thật. Chỉ đặt dấu bằng ở đúng thứ D mượn, là khái niệm TNHH.

**Bẫy phiên bản.** Bản cũ và bản mới của văn bản luật là hai entity. Chọn nhầm bản thì `T_X` khác đi, và mọi kết luận phía sau sai theo.

**Bản hoàn chỉnh:**
```
-- ngoài đời
A, B, G                                  -- các công ty
X                                        -- văn bản, đúng bản mà D dựa vào
R                                        -- quan hệ giữa các công ty
T_X được định nghĩa theo X               -- khái niệm TNHH theo X

(quy định của X)  với mọi g ∈ T_X:
    thành viên của g chỉ chịu trách nhiệm trong phạm vi vốn góp

-- hình dung của D
(D, A, A_D) ∈ Projection
(D, B, B_D) ∈ Projection
(D, G, G_D) ∈ Projection
(D, X, X_D) ∈ Projection
(D, R, R_D) ∈ Projection

-- D nói
(A_D, B_D) ∈ R_D
G_D ∈ T_D
T_D được định nghĩa theo X_D

-- giả định thứ nhất: D không hiểu sai X
T_D = T_X

-- suy ra, theo D
G_D ∈ T_X                                -- vì G_D ∈ T_D và T_D = T_X
thành viên của G_D chỉ chịu trách nhiệm
trong phạm vi vốn góp                    -- vì quy định của X và G_D ∈ T_X

-- giả định thứ hai: D nói đúng về G
nếu G_D ∈ T_X thì G ∈ T_X

-- suy ra, về G thật
G ∈ T_X                                  -- vì giả định thứ hai và G_D ∈ T_X
thành viên của G chỉ chịu trách nhiệm
trong phạm vi vốn góp                    -- vì quy định của X và G ∈ T_X

-- KHÔNG có
--   X_D = X
--   (A, B) ∈ R                          -- cần giả định riêng D nói đúng về R
```

---

## 5. Hợp đồng 5 tỉ, người ta nói 8 tỉ

**Tình huống.** Hợp đồng ghi 5 tỉ, người ta nói 8 tỉ, thực tế là một con số nào đó. Ghi chú 21/12 chốt đây là ba thứ riêng, chưa viết ra thành entity. Cả phần viết ra dưới đây là **(thêm)**, theo cách ở mục 2 và 4.

**Hai lời nói.** Theo mục 2, mỗi lần nhắc tạo một entity gốc:
```
(hợp đồng, v, v_hđ) ∈ Projection          -- v_hđ là 5 tỉ
(người nói, w, w_ng) ∈ Projection         -- w_ng là 8 tỉ
```
`v` và `w` là khoản tiền thật mà mỗi bên nói tới. Chưa có con số nào được ghi lên chúng.

**Nhận ra hai bên nói về cùng một khoản:**
```
v equals w
```
Tới đây vẫn chưa mâu thuẫn. Mới chỉ biết hợp đồng ghi 5 tỉ và người kia nói 8 tỉ. Thực tế để là chưa biết.

**Muốn nói về thực tế thì phải tin một bên,** giống giả định thứ hai ở mục 4. Tin hợp đồng thì ra 5 tỉ, tin người kia thì ra 8 tỉ. Tin cả hai thì mâu thuẫn, và phải bỏ một trong ba: tin hợp đồng, tin người nói, hoặc `v equals w`. Không tin bên nào thì thực tế có thể là con số thứ ba.

**Cái phải tránh** là đọc hợp đồng rồi ghi thẳng 5 tỉ lên `v`. Lúc đó mô hình trong tài liệu đã lẫn vào mô hình về thực tế, đúng điều chủ dự án nói sợ nhất.

**Bản hoàn chỉnh:**
```
-- nguồn
hợp đồng, người nói

-- khoản tiền thật mà mỗi bên nói tới
v, w                                     -- chưa biết là bao nhiêu

-- hợp đồng ghi
(hợp đồng, v, v_hđ) ∈ Projection
v_hđ là 5 tỉ

-- người ta nói
(người nói, w, w_ng) ∈ Projection
w_ng là 8 tỉ

-- nhận ra là cùng một khoản
v equals w

-- một khoản tiền chỉ có một con số


-- ===== nếu tin hợp đồng =====
giả định: hợp đồng ghi đúng về v
suy ra:   v là 5 tỉ                      -- vì v_hđ là 5 tỉ và giả định trên

-- ===== nếu tin người nói =====
giả định: người nói nói đúng về w
suy ra:   w là 8 tỉ                      -- vì w_ng là 8 tỉ và giả định trên
          v là 8 tỉ                      -- vì w là 8 tỉ và v equals w

-- ===== nếu tin cả hai =====
v là 5 tỉ và v là 8 tỉ                   -- mâu thuẫn, phải bỏ một trong:
                                         --   hợp đồng ghi đúng
                                         --   người nói nói đúng
                                         --   v equals w
```

---

**Nguồn:** [18/12, lý thuyết](../notes/2026-12-18-ly-thuyet.md), [18/12, import](../notes/2026-12-18-compile-va-import.md),
[21/12, projection](../notes/2026-12-21-projection-va-goc-nhin.md), và phiên chat ngày 22/12.
