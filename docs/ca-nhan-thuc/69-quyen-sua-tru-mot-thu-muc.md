# Ca 69: Được sửa thư mục Projects, trừ thư mục Salaries nằm trong đó

**Thời gian:** 03/08/2026 đến 11/08/2026

## Tình huống

Một người được quyền sửa cả thư mục Projects. Bên trong có thư mục Salaries mà người đó không được sửa. Mô hình phân quyền có diễn đạt được ngoại lệ này không?

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Phiên c4dae784, tin 9**, 03/08/2026 02:49

```text
because I cannot understand your retarded way of expressing any of the options, so for the question: "The question is whether the model can also express exceptions — "editor of Projects, except the Salaries folder inside it."", I will say yes, it should be able to do
```

**Phiên c4dae784, tin 10**, 03/08/2026 02:51

```text
that law is okay, but it should be configurable
```

**Phiên c4dae784, tin 98**, 11/08/2026 11:14

```text
You mean attributes must be first-class and central, and the build fell short by shipping only the relationship half. That's fully aligned with the design record — the fix is to actually build the attribute/contextual layer the engine was always supposed to have. - the authorization engine is still a distinctive system, like we are intending to let the admin to configure the authorization logic. But we support the ABAC the most, that is more of our understanding
```

## Các điểm thay đổi

- Tin 9: phải diễn đạt được ngoại lệ.
- Tin 10: luật đó ổn nhưng phải cấu hình được.
- Tin 98: người quản trị tự cấu hình logic phân quyền; ưu tiên phân quyền theo thuộc tính.

## Kết cục

Ngoại lệ là thứ mô hình phải biểu diễn được. Tin không nói các bước tính quyền.

## Nguồn

- Phiên `c4dae784-414f-4adc-b645-f1649f4c23a3`, thư mục `~/dev/active/drive/hodion_drive`. Claude Code, chỉ còn lời bạn gõ.
