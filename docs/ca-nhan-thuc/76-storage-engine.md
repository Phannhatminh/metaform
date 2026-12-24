# Ca 76: Extent có biết nó nằm trong file nào không

**Thời gian:** 21/09/2026

## Tình huống

Một storage engine theo kiến trúc Oracle có tablespace, datafile, extent, datablock. Object nào biết object nào, và object nào còn lại sau khi chương trình tắt?

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Phiên 37427e1b, tin 2**, 21/09/2026 11:15

```text
à. ờ, mày mô tả giúp tao quan hệ của các object trong storage engine được ko?
```

**Phiên 37427e1b, tin 3**, 21/09/2026 11:16

```text
tức là cái tablespace sẽ phải có một container của các datafile object, handle việc đọc, và ghi vào data-file? thế một extent có biết là nó nằm trong file nào ko?
```

**Phiên 37427e1b, tin 6**, 21/09/2026 11:48

```text
datablock thì biết những gì nhỉ
```

**Phiên 37427e1b, tin 7**, 21/09/2026 11:49

```text
nghĩa là mình thấy là datablock nó chỉ là một object trong runtime được triệu hồi lên để ghi vào trong một file? Nó ko persist
```

## Các điểm thay đổi

- Tin 3: tablespace giữ các datafile; hỏi extent có biết file của nó không.
- Tin 7: datablock chỉ là object trong runtime được gọi lên để ghi vào file, không tự tồn tại lâu.

## Kết cục

Tách object trong runtime khỏi thứ nằm trong file. Liên quan đoạn 59 trong chua-chac.md.

## Nguồn

- Phiên `37427e1b-5cfc-4bef-8100-bc17e6cdfe76`, thư mục `~/dev/projects/databases/mydb/MyDatabase`. Claude Code, chỉ còn lời bạn gõ.

Ngoài Metaform.
