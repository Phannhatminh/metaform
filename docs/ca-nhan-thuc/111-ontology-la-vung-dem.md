# Ca 111: Nhiều agent cùng thao tác trên một ontology trong bộ nhớ

**Thời gian:** 21/12/2026 đến 22/12/2026

## Tình huống

Ontology được nạp lên bộ nhớ. Nhiều agent cùng thao tác. Ghi xuống database ngay, hay lâu lâu mới ghi? Chương trình sập thì sao?

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Phiên 8531a990, tin 13**, 21/12/2026 23:56

```text
trong 1 không gian nó như là một thế giới riêng ấy, dùng thế quái nào được entity ở không gian kahcs
```

**Phiên 8531a990, tin 48**, 22/12/2026 00:44

```text
và tao nghĩ là mình sẽ ghi vào ontology trước và lâu lâu mới flush một lần. lúc nãy mày issue ra là cái vấn đề là gì ấy nhỉ
```

**Phiên 8531a990, tin 49**, 22/12/2026 00:44

```text
vấn đề chưng trình sập là vấn đề muôn thuở rồi, còn gì nữa
```

**Phiên 8531a990, tin 53**, 22/12/2026 00:50

```text
bản chất là tao hình dung là LLM thao tác với chương trình chạy liên tục, xong thỉnh thoảng flush vào, còn "chỉ một chương trình được giữ một không gian á"? tao nghĩ mày hiểu nhầm, bản chất là load ontology lên trên bộ nhớ là để một lũ agent nó thao tác lên trên đó đồng thời. ầy mà thôi kệ, xem BMMDL xử lý thế nào
```

**Phiên 8531a990, tin 54**, 22/12/2026 00:51

```text
hoặc biết gì ko. có khi là làm theo cách còn lại đi. nãy mày đề xuất hai cách mà, và mày thiên hơn về 1 cách và tao chọn cách còn lại. thế nếu thử cách àm mày thiên hơn về ngay từ đầu thì sao
```

**Phiên 8531a990, tin 55**, 22/12/2026 00:53

```text
hợp lý. hiểu. có thể tao lo tốc độ, nhưng lập luận là LLM nghĩ bằng giây, còn database ghi vào là ms, thì tao oke rồi. bản chất tính toán ở ontology là vùng đệm, đúng ko
```

**Phiên 8531a990, tin 57**, 22/12/2026 00:55

```text
quan trọng là mình phải ghi những thứ kiểu thế nào?
```

**Phiên 6ae12494, tin 9**, 22/12/2026 02:17

```text
hiểu. nếu entity mà phải dùng chính object đó thì troublesome về mặt hệ thống phết, vì object đó nó có phải là tồn tại trong toàn bộ vòng đời của entity đâu
```

## Các điểm thay đổi

- Phiên 8531a990, tin 13: một không gian như một thế giới riêng, không dùng entity của không gian khác.
- Tin 48: định ghi vào ontology trước, lâu lâu mới xuống database.
- Tin 53: sửa lại cách hiểu, nạp lên là để nhiều agent dùng chung.
- Tin 55: LLM nghĩ tính bằng giây, database ghi tính bằng mili giây, nên không lo tốc độ.
- Phiên 6ae12494, tin 9: entity cần id vì object không sống suốt vòng đời của entity.

## Kết cục

Ontology là vùng đệm. Phần thiết kế đã chốt nằm ở docs/hien-hanh.

## Nguồn

- Phiên `8531a990-37af-4a75-a125-c24cdb54fdb5`, thư mục `~/dev/projects/metaform-tables/metaform`. app Claude, bản ghi đầy đủ.
- Phiên `6ae12494-f820-408b-a35b-95ef112eb5bd`, thư mục `~/dev/projects/metaform-tables/metaform/metaform`. app Claude, bản ghi đầy đủ.
