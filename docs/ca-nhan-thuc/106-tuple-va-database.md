# Ca 106: Tuple ghép từ object lúc đang chạy, lưu vào database thế nào

**Thời gian:** 21/10/2026

## Tình huống

Trong hệ có kiểu chặt, tuple có kiểu nên dễ đưa vào bảng. Ở hệ này, tuple được tạo lúc đang chạy bằng cách ghép các object. Vậy lưu lại kiểu gì?

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Phiên cbbcb84b, tin 69**, 21/10/2026 20:57

```text
trong một hệ thống strong typed, thì một tuple sẽ có type của nó. như vậy thì cũng dễ để persist được tuple đó vào RDBMS như là dùng Postgre của BMMDL hơn
```

**Phiên cbbcb84b, tin 70**, 21/10/2026 20:58

```text
nhưng hệ thống của tao thì intentions vốn là xây dựng được cả những tuple đơn giản là bởi cứ ghép các objects lại thành một tuple. hiểu ko? kiểu, object được dynamically instantiated.
```

**Phiên cbbcb84b, tin 74**, 21/10/2026 21:03

```text
ko. mình sẽ dùng Database nào đó để làm persistance layer cho runtime của V. thử nghĩ kiểu, có cách nào dùng RDBMS làm persistance layer một cách hợp lý ko
```

**Phiên cbbcb84b, tin 75**, 21/10/2026 21:04

```text
không. not quite my ideal
```

**Phiên cbbcb84b, tin 76**, 21/10/2026 21:07

```text
ý tao là, nếu V mà strongly typed thì RDBMS là cực oke. cái chính là, tao đang hình dung là sẽ cần persistance layer để lưu ít nhất là cấc object được tạo ra trong runtime. Về rules, hay là gì khác, tạm thời chưa bàn đến.
```

**Phiên cbbcb84b, tin 77**, 21/10/2026 21:08

```text
ko nhưng lưu kiểu này thì để được cái quái gì
```

**Phiên cbbcb84b, tin 81**, 21/10/2026 21:11

```text
và tuple là loại tuple đơn giản, đúng ko?
```

## Các điểm thay đổi

- Tin 69, 70: so hệ có kiểu chặt với hệ tạo object động.
- Tin 76: trước mắt chỉ cần lưu các object được tạo ra; luật chưa bàn.

## Kết cục

Chưa chốt cách lưu. Liên quan ca 42.

## Nguồn

- Phiên `cbbcb84b-c938-4026-bc92-76b1037eafd9`, thư mục `~/dev/projects/contour-v`. app Claude, bản ghi đầy đủ.
