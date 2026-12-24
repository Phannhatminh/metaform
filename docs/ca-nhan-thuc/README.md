# Tập hồ sơ ca nhận thức

**Mục tiêu:** có đủ các ca trong quá khứ để bạn dựng lại luồng suy luận cho lần build này. Thư mục này chỉ thu thập, chưa rút ra khung nào.

**Ca** gồm một tình huống cụ thể và các bước nhận thức được hệ thống mô tả cho tình huống đó.

## Trong thư mục có gì

- **111 hồ sơ ca**, bảng bên dưới. Ca 01 đến 68 đánh số theo thời gian. Ca 69 đến 111 là lần bổ sung cho giai đoạn từ 01/08/2026, xếp gần theo thời gian.
- [chua-chac.md](chua-chac.md): 86 đoạn chưa chắc có phải ca không.
- [so-phien.md](so-phien.md) và [so-phien.csv](so-phien.csv): sổ 644 phiên, và các ngày thiếu phiên.

## Cách đọc một hồ sơ

- Lời trong khung ở mục "Các bước" là nguyên văn, giữ cả lỗi gõ. "Tin 1163" là số thứ tự tin trong lần thu thập đầu. "Phiên fc846914, tin 0" là cách ghi của lần bổ sung: 8 ký tự đầu của mã phiên, rồi số thứ tự tin trong phiên, đếm từ 0, không tính vài tin rất ngắn.
- `[[PASTE]]` đánh dấu chỗ nối phần bạn dán vào.
- Tình huống, các điểm thay đổi, kết cục là do Claude tóm lại từ các tin đó.
- "Câu Claude ngay trước tin" chỉ có khi máy còn bản ghi đầy đủ. Với phần lớn ca, máy chỉ còn lời bạn gõ.
- Hồ sơ chỉ chép các tin thuộc ca. Các tin xen giữa không liên quan thì không chép.

## Các ca

| Ca | Tình huống | Thời gian | Nguyên văn |
|---|---|---|---|
| [01](01-ban-be.md) | Quan hệ bạn bè giữa Minh và Huy, và luật "mọi x của N, nếu x chẵn" | 04/11/2025 | 4 tin |
| [02](02-vu-tru-ba-phan-tu.md) | Vũ trụ U = {x, y, z} và quan hệ x R y | 12/12/2025 | 2 tin |
| [03](03-bat-tay.md) | Bổ đề bắt tay, chứng minh cho mọi đồ thị | 19/12/2025 | 3 tin |
| [04](04-kiem-va-chay.md) | Biến x có tính chất P: kiểm chứng và thực thi có khác nhau không | 03/01/2026 | 2 tin |
| [05](05-hai-ten-mot-entity.md) | Hai tên khác nhau cùng trỏ một entity | 12/01/2026 | 1 tin |
| [06](06-ba-gia-tri.md) | Phần tử thuộc tập, không thuộc tập, hoặc chưa biết | 14/01/2026 đến 14/09/2026 | 5 tin |
| [07](07-kham-pha-voi-moi.md) | Nhân viên đủ chuẩn, và cách một người khám phá ra câu "với mọi" | 23/01/2026 đến 24/01/2026 | 11 tin |
| [08](08-bang-nhau-la-mot.md) | Khi nào hai entity bằng nhau, hai object bằng nhau | 20/03/2026 | 5 tin |
| [09](09-nghia-vu-luoi.md) | Điều kiện A đúng khi B và C đúng | 20/03/2026 | 2 tin |
| [10](10-mien-vo-han.md) | Chứng minh trên miền vô hạn chỉ dựng ra hữu hạn đối tượng | 20/03/2026 | 4 tin |
| [11](11-phep-hoac.md) | Có "A hoặc B" thì ghi cái gì | 20/03/2026 | 2 tin |
| [12](12-khi-nao-tao-doi-tuong.md) | "Tồn tại x của A" thì tạo ra cái gì | 20/03/2026 đến 21/03/2026 | 2 tin |
| [13](13-bac-cau-tap-con.md) | A là tập con của B, B là tập con của C | 21/03/2026 đến 26/05/2026 | 12 tin |
| [14](14-niem-tin-mau-thuan.md) | Một người giữ hai niềm tin mâu thuẫn | 21/03/2026 | 1 tin |
| [15](15-tu-nhan-thuc.md) | "Tôi tự nhận thức", theo định nghĩa của ai | 21/03/2026 | 8 tin |
| [16](16-dao-duc.md) | Có hay không một trật tự đạo đức, trả lời Plato | 06/05/2026 | 14 tin |
| [17](17-ton-tai.md) | "Tôi tồn tại", "cái cốc màu xanh" và "tôi chắc chắn" | 06/05/2026 | 18 tin |
| [18](18-tuple-tong-quat.md) | Tuple cụ thể và tuple độ dài n | 26/05/2026 | 10 tin |
| [19](19-luc-nao-danh-gia.md) | Đánh giá "A và B" xảy ra lúc nào trong một chứng minh | 15/06/2026 | 8 tin |
| [20](20-mo-ta-hay-hoi.md) | x thuộc A, A là tập con của B, nên x thuộc B: mô tả hay hỏi | 15/06/2026 | 8 tin |
| [21](21-giao-hai-tap.md) | Giao của A và B, và nghĩa vụ "x thuộc A thì x thuộc B" | 16/06/2026 | 11 tin |
| [22](22-meo-tren-sach.md) | Con mèo ngồi trên quyển sách | 21/06/2026 | 3 tin |
| [23](23-tu-mo-hinh.md) | Hệ thống tự coi mình là một phần của thế giới nó mô hình hoá | 21/06/2026 | 5 tin |
| [24](24-mat-troi-va-meo.md) | Mặt trời mọc luôn đến trước lúc con mèo xuất hiện | 21/06/2026 | 1 tin |
| [25](25-canh-manh.md) | A gắn mạnh với B, B gắn mạnh với C | 21/06/2026 | 1 tin |
| [26](26-sai-o-dau.md) | Biết mình sai nhưng không biết sai ở đâu | 21/06/2026 | 3 tin |
| [27](27-day-la-con-cho.md) | "Đây là con chó" và "bộ dữ liệu nói đây là con mèo" | 22/06/2026 | 8 tin |
| [28](28-let-x.md) | Let x be an element of S | 14/08/2026 | 2 tin |
| [29](29-entity-va-object.md) | Chưa biết x là một cá thể hay một cấu trúc | 14/08/2026 | 3 tin |
| [30](30-tien-kiem-mot-nam.md) | Số tiền tôi kiếm được trong một năm, và phép tính 6969 − 9821 | 14/08/2026 | 8 tin |
| [31](31-boss.md) | a là sếp của b, b là sếp của c | 14/08/2026 | 9 tin |
| [32](32-mau-thuan-khong-sup.md) | Chạy vào mâu thuẫn mà thế giới không sụp | 14/08/2026 | 4 tin |
| [33](33-dau-bang.md) | Nói a = b nghĩa là gì | 14/08/2026 đến 14/09/2026 | 10 tin |
| [34](34-khong-kiem-duoc.md) | Kiểm một thông tin mà không kiểm được | 15/08/2026 | 1 tin |
| [35](35-doc-lap.md) | Độc lập vì bà hàng xóm bảo thế | 15/08/2026 | 2 tin |
| [36](36-luat-voi-moi.md) | Luật "với mọi x, S, nếu x thuộc S thì x thuộc NonEmptyThings" | 18/08/2026 | 13 tin |
| [37](37-phan-vi-du.md) | Tìm mãi không ra phản ví dụ thì nên cược là đúng | 19/08/2026 | 9 tin |
| [38](38-gia-can-bang.md) | Giá cao hơn mức cân bằng thì lãi kiểu gì khi không bán được | 08/09/2026 đến 09/09/2026 | 13 tin |
| [39](39-p-keo-theo-hoac.md) | P kéo theo Q hoặc R; Q kéo theo S; R kéo theo S; vậy P kéo theo S | 14/09/2026 đến 20/09/2026 | 12 tin |
| [40](40-cap-x-y.md) | (x, y) và (1, y) khi x = 1; và hai lần khai báo (alice, carol) | 14/09/2026 | 5 tin |
| [41](41-tap-set.md) | Runtime chỉ biết object thì tập đến từ đâu | 15/09/2026 đến 20/09/2026 | 6 tin |
| [42](42-tuple-la-tap.md) | Tuple độ dài N và phần tử thứ i | 15/09/2026 đến 22/10/2026 | 17 tin |
| [43](43-ham-f.md) | F(a) khi a là một đối tượng, và F(x) khi x là biến của luật | 15/09/2026 đến 20/10/2026 | 24 tin |
| [44](44-nghi-lam.md) | Nghỉ làm để chuẩn bị đi: phần thu nhập mất đi có tính không | 17/09/2026 | 2 tin |
| [45](45-ghi-vao-ma-tran.md) | Mệnh đề nào ghi thẳng được vào ma trận, và lấy một x bất kỳ để chứng minh A | 20/09/2026 | 5 tin |
| [46](46-gia-dinh-long-nhau.md) | Có P, Q; giả định R; trong R lại giả định U | 20/09/2026 | 13 tin |
| [47](47-menh-de-la-doi-tuong.md) | Đưa "với mọi" và "tồn tại" vào mệnh đề khi mệnh đề là đối tượng | 20/09/2026 đến 17/10/2026 | 20 tin |
| [48](48-mot-tram-cong.md) | 100 + 101, và 2/3 xấp xỉ 0.67 | 20/09/2026 | 7 tin |
| [49](49-may-tinh-650.md) | Máy tính giá 500 đô, tôi sẵn sàng trả tới 650 | 22/09/2026 | 18 tin |
| [50](50-thay-a-co-b.md) | Luôn thấy B mỗi khi có A | 23/09/2026 | 4 tin |
| [51](51-xac-suat-mo.md) | Bệnh nhân ung thư chọn tin ca mổ sẽ thành công | 27/09/2026 | 7 tin |
| [52](52-file-excel.md) | Mớ file excel không có luật đọc | 29/09/2026 đến 02/10/2026 | 3 tin |
| [53](53-chi-ha.md) | Chị Hà: "mọi khoản mua phần mềm phải qua bộ phận bảo mật" | 04/10/2026 | 1 tin |
| [54](54-phong-ban.md) | Khái niệm "phòng ban", phòng ban X, và ô ở cột 5 hàng 7 của một file excel | 05/10/2026 đến 06/10/2026 | 15 tin |
| [55](55-chi-giam-doc.md) | "Chỉ giám đốc mới được duyệt", chị Lan và DM-5 | 06/10/2026 đến 08/10/2026 | 36 tin |
| [56](56-duyet-thong-qua.md) | "Duyệt" và "thông qua" là một khái niệm hay hai | 06/10/2026 | 4 tin |
| [57](57-doi-luat.md) | Đổi luật hoặc xoá luật thì kết luận cũ ra sao | 08/10/2026 | 7 tin |
| [58](58-an-phat.md) | An Phát, công ty con Minh Phát, và thanh toán của Minh Phát | 09/10/2026 đến 10/10/2026 | 5 tin |
| [59](59-khong-y-tuong.md) | "Hiện tại, tao đang không có ý tưởng gì về business" | 14/10/2026 | 7 tin |
| [60](60-projection.md) | Ba cái điện thoại: owner, Lan và báo cáo | 14/10/2026 đến 22/12/2026 | 4 tin và ghi chú |
| [61](61-anthropic.md) | Đoán Anthropic sẽ đánh lên, nên định phản công | 15/10/2026 | 3 tin |
| [62](62-mua-dao.md) | Mua đảo khi chưa biết chi phí, tiền túi có 70 đô | 15/10/2026 | 11 tin |
| [63](63-assume.md) | "Let x be an element of S" và "Assume x to be an element of S" | 22/10/2026 | 8 tin |
| [64](64-hai-nguon-mot-a.md) | Hai nguồn mô hình hoá thực thể A khác nhau | 05/12/2026 | 3 tin |
| [65](65-ly-thuyet-nhom.md) | Thêm một group mới mà không phải dựng lại lý thuyết nhóm | 18/12/2026 | Ghi chú, không có nguyên văn |
| [66](66-hoang-lan.md) | Hoàng biết Lan nghĩ điện thoại màu xanh | 21/12/2026 | Ghi chú, không có nguyên văn |
| [67](67-tai-lieu-d.md) | Tài liệu D nói G là công ty TNHH theo văn bản X | 21/12/2026 | Ghi chú, không có nguyên văn |
| [68](68-hop-dong-5-ti.md) | Hợp đồng ghi 5 tỉ, người ta nói 8 tỉ | 21/12/2026 | Ghi chú, không có nguyên văn |
| [69](69-quyen-sua-tru-mot-thu-muc.md) | Được sửa thư mục Projects, trừ thư mục Salaries nằm trong đó | 03/08/2026 đến 11/08/2026 | 3 tin |
| [70](70-du-lieu-tho-den-mo-hinh.md) | Từ một mớ dữ liệu thô dựng ra mô hình kiến thức | 14/08/2026 đến 17/08/2026 | 24 tin |
| [71](71-duong-viet-lai.md) | Biết L1 = R1, tìm đường viết lại từ L2 tới R2 | 18/08/2026 đến 20/08/2026 | 18 tin |
| [72](72-chu-tiep-theo.md) | Một câu chữ đi qua mô hình ngôn ngữ thành chữ tiếp theo | 07/09/2026 | 14 tin |
| [73](73-fact-nao-dang-sang.md) | Vector "fact nào đang sáng" | 10/09/2026 đến 23/09/2026 | 19 tin |
| [74](74-eeg-parkinson.md) | EEG nhiều năm của bệnh nhân Parkinson: đề bài là gì | 09/09/2026 đến 12/09/2026 | 16 tin |
| [75](75-quan-ly-chien-luoc-dau-tu.md) | Chiến lược đầu tư đang chạy có nên giữ không | 09/09/2026 đến 12/09/2026 | 9 tin |
| [76](76-storage-engine.md) | Extent có biết nó nằm trong file nào không | 21/09/2026 | 4 tin |
| [77](77-y-tuong-khac-luat.md) | Người thạo nghiệp vụ không tự viết được bằng ngôn ngữ của hệ | 24/09/2026 đến 26/09/2026 | 7 tin |
| [78](78-sap-xep-mang.md) | Sắp xếp một mảng: hàng đợi ưu tiên, partition, indexSort | 02/10/2026 đến 08/11/2026 | 7 tin |
| [79](79-cay-do-den.md) | S nối E đỏ, E nối A đỏ, mà S mới là nút có cha | 11/11/2026 | 3 tin |
| [80](80-ngoi-nha-nhieu-phong.md) | Ông chủ kéo thả sơ đồ công ty, rồi đi vào từng phòng | 04/10/2026 đến 05/10/2026 | 12 tin |
| [81](81-quy-trinh-xuong-in.md) | Xưởng in bao bì: từ lúc khách nhắn Zalo tới lúc xuất hoá đơn | 04/10/2026 | 2 tin |
| [82](82-chinh-sach-long-nhau.md) | Chính sách chung, chính sách con, và khách quen cọc 30% | 04/10/2026 | 2 tin |
| [83](83-chinh-sach-tai-chinh.md) | Mọi chính sách nằm dưới Chính sách chi tiêu là chính sách tài chính | 04/10/2026 đến 05/10/2026 | 2 tin |
| [84](84-dh-12-don-lon.md) | DH-12 là đơn lớn nên giám đốc phải duyệt | 05/10/2026 đến 06/10/2026 | 6 tin |
| [85](85-khach-quen-mien-phi-ship.md) | Vì khách quen hay mua nhiều nên luôn được miễn phí vận chuyển | 05/10/2026 | 1 tin |
| [86](86-sep-tong-la-giam-doc.md) | "Sếp tổng" và "giám đốc" là một người hay hai | 06/10/2026 | 8 tin |
| [87](87-sep-tong-la-chi-mai.md) | Đã có giám đốc là anh Hùng, rồi có người nói sếp tổng là chị Mai | 06/10/2026 | 5 tin |
| [88](88-dm-5-dm-9.md) | DM-5 do chị Lan duyệt, và giả sử anh Hùng duyệt DM-9 | 06/10/2026 | 14 tin |
| [89](89-cong-ty-bao-bi-nhua.md) | Một công ty kể dần qua 26 câu, rồi 10 câu hỏi | 06/10/2026 đến 09/10/2026 | 40 tin |
| [90](90-nguong-va-ba-bao-gia.md) | Hai xưởng, một kho, ba ngưỡng duyệt và ba báo giá | 06/10/2026 | 1 tin |
| [91](91-noi-quy-30-dieu.md) | Nội quy xưởng in 30 điều | 06/10/2026 | 1 tin |
| [92](92-doi-nguong.md) | Vừa xác nhận ngưỡng 50 triệu, lại đổi thành 100 triệu | 06/10/2026 | 3 tin |
| [93](93-anh-hung-thoi-giam-doc.md) | Anh Hùng thôi làm giám đốc, kết luận cũ còn đứng không | 06/10/2026 | 5 tin |
| [94](94-ban-lai-giay.md) | Bán lại giày: tìm hàng, tìm nhà cung cấp, lo vốn | 05/10/2026 đến 09/10/2026 | 8 tin |
| [95](95-dau-goi-100-do.md) | Bán dầu gội với 100 đô và chưa có kinh nghiệm | 10/10/2026 | 7 tin |
| [96](96-ban-rdbms.md) | Xây một RDBMS kiểu Oracle để bán | 11/10/2026 | 8 tin |
| [97](97-cay-rank-thue.md) | Mở agency cày rank PUBG Mobile, tự cày một mình trước | 12/10/2026 | 4 tin |
| [98](98-food-truck-va-burger.md) | Đầu bài một câu: food truck Việt Mexico, và bán burger | 14/10/2026 đến 23/10/2026 | 2 tin |
| [99](99-cau-noi-thanh-claim.md) | Câu người dùng nói, thành claim, thành V, rồi dịch ngược để xác nhận | 05/10/2026 đến 08/10/2026 | 16 tin |
| [100](100-tin-llm-hay-tin-tool.md) | Một câu hỏi: tin vào LLM hay tin vào tool | 06/10/2026 đến 08/10/2026 | 11 tin |
| [101](101-nap-mot-tai-lieu.md) | Đưa một tài liệu có cả luật, tình huống và phân tích | 06/10/2026 đến 08/10/2026 | 8 tin |
| [102](102-dung-ngu-canh-cho-tung-viec.md) | Mỗi việc dựng lại ngữ cảnh từ đầu | 05/10/2026 đến 25/10/2026 | 10 tin |
| [103](103-rule-engine-la-doi-tuong.md) | Rule engine chạy ở giữa, lúc truy vết thì ghi gì | 08/10/2026 | 5 tin |
| [104](104-concept-workspace-object.md) | Concept A có quan hệ R với concept B: lưu ở đâu | 09/10/2026 đến 22/10/2026 | 13 tin |
| [105](105-hai-luat-mot-object.md) | Viết lại một luật bằng tên biến khác: một object hay hai | 17/10/2026 đến 20/10/2026 | 7 tin |
| [106](106-tuple-va-database.md) | Tuple ghép từ object lúc đang chạy, lưu vào database thế nào | 21/10/2026 | 7 tin |
| [107](107-import-boc-pham-vi.md) | Import lý thuyết nhóm để bọc phạm vi của đề bài | 22/10/2026 | 4 tin |
| [108](108-xich-markov.md) | Từ một đoạn mô tả dựng xích Markov rồi đọc kết quả | 26/10/2026 | 2 tin |
| [109](109-nen-gia-dinh.md) | Nói về một phạm vi thì phải nói rõ nền giả định | 03/12/2026 | 1 tin |
| [110](110-doc-chuc-ban-ve.md) | Đọc chục bản vẽ của một công trình và dựng dần một mô hình | 05/12/2026 | 5 tin |
| [111](111-ontology-la-vung-dem.md) | Nhiều agent cùng thao tác trên một ontology trong bộ nhớ | 21/12/2026 đến 22/12/2026 | 8 tin |

**Ca nằm ngoài Metaform và các bản trước của nó** (bài học trên lớp, dự án khác): 16, 17, 22, 23, 24, 25, 26, 27, 34, 35, 37, 38, 44, 49, 50, 51, 64, 71, 72, 73, 74, 75, 76, 78, 79, 108, 110. Vẫn được lấy vì phạm vi là mọi dự án.

**Ca lấy từ app Tables** (81 đến 98): lời do bạn gõ (bạn xác nhận ngày 23/12/2026). Nhiều câu lặp y nguyên qua nhiều phiên.
