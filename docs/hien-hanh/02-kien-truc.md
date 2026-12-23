# 02. Kiến trúc

## Sơ đồ

```
    agent    agent    agent            file nguồn
      │        │        │                  │ mtx
══════╪════════╪════════╪══════════════════╪═════════
      ▼        ▼        ▼                  ▼
   ┌───────────────────────┐       ┌───────────────┐
   │          API          │       │   Compiler    │
   └───────────┬───────────┘       └───────┬───────┘
               └─────────────┬─────────────┘
                             ▼
              ┌─────────────────────────────┐
              │           Runtime           │
              └──────┬───────────────┬──────┘
                     ▼               ▼
              ┌───────────┐   ┌─────────────┐    ┌──────────┐
              │ Inference │   │ Persistence │◄──►│ database │
              └──────┬────┘   └──────┬──────┘    └──────────┘
                     ▼               ▼
        ┌─────────────────────────────────────────┐
        │ Ontology (mỗi không gian 1)             │
        │                                         │
        │  ┌───────────────┐   ┌───────────────┐  │
        │  │ Applicable    │   │ Log           │  │
        │  └───────┬───────┘   └───────┬───────┘  │
        │          ▼                   ▼          │
        │  ┌───────────────────────────────────┐  │
        │  │ EntityStore                       │  │
        │  │  └ TupleIndex                     │  │
        │  └───────────────────────────────────┘  │
        └────────────────────┬────────────────────┘
                             ▼
                         MetaModel
                             ▼
                           Core
```

- Dưới vạch đôi, mũi tên `A → B` nghĩa là A dùng B. Các mũi tên đi qua vạch đôi là yêu cầu gửi vào.
- Mọi thứ dưới vạch đôi, trừ database, nằm trong một tiến trình.
- Dữ liệu giữa Persistence và Ontology đi cả hai chiều: nạp lên và lưu xuống. Về code, Persistence biết Ontology, còn Ontology
  không biết Persistence.
- Runtime cũng đọc thẳng từ Ontology và đưa kết quả đã lưu vào đó. Sơ đồ không vẽ mũi tên này cho gọn.
- Tầng trên dùng tầng dưới. Tầng dưới không biết gì về tầng trên. Mỗi tầng là một target build riêng.

## Việc của từng phần

| Phần | Làm gì | Không làm gì |
|---|---|---|
| API | Agent hỏi và thêm tri thức qua đây, không cần file | |
| Compiler | Đọc file thành các mục. Lệnh `mtx` chỉ gửi yêu cầu vào tiến trình | Không tự đưa gì vào Ontology |
| Runtime | Khởi động, nạp từ database, mở Ontology, giữ khoá, điều phối từng lần ghi | Không giữ tri thức |
| Inference | Kiểm từng bước suy luận | Không tự tìm luật hay tiền đề |
| Persistence | Lưu và nạp. Là phần duy nhất biết đang dùng database nào | Không quyết khi nào lưu |
| Ontology | Giữ tri thức đang dùng của một không gian | Không tự lưu, không kiểm suy luận |
| MetaModel | Định nghĩa entity là gì | Không giữ entity nào |
| Core | Định nghĩa lỗi là gì: mã lỗi, nội dung, vị trí trong file nguồn | |

LLM có hai đường vào: viết file nguồn, hoặc gọi API. Cả hai đều đi qua Inference, nên tri thức vào bằng đường nào cũng được
kiểm như nhau.

Runtime làm công việc giống `PlatformRuntime` của BMMDL.

## Bên trong Ontology

| Phần | Giữ gì |
|---|---|
| `EntityStore` | Có những entity nào |
| `TupleIndex`, nằm trong `EntityStore` | Tìm Tuple theo thành phần, để cùng thành phần và cùng thứ tự thì không tạo trùng |
| `Applicable` | Mệnh đề nào đang được phép áp dụng |
| `Log` | Đã thêm, đã bỏ những gì |

`Applicable` và `Log` nằm trên `EntityStore`: chúng chỉ giữ `EntityId`, còn entity thật nằm trong `EntityStore`.

## Một tiến trình chạy thường trực

Ontology được nạp lên bộ nhớ để nhiều agent cùng thao tác trên đó đồng thời, trong một chương trình chạy liên tục.

Database là bản gốc, giữ lâu dài. Ontology là bản làm việc trong bộ nhớ, để đọc và kiểm cho nhanh. Tắt đi thì nạp lại từ
database.

## Đọc

Agent hỏi API, API hỏi Runtime, Runtime đọc Ontology rồi trả lời. Nhiều agent đọc cùng lúc được.

## Ghi

Mọi lần ghi đi cùng một đường, dù đến từ agent hay từ file:

1. Runtime giữ khoá ghi của Ontology đó. Mỗi Ontology có khoá riêng, và mỗi lúc chỉ một lần ghi được chạy.
2. Inference kiểm. Sai thì báo lỗi, dừng.
3. Persistence ghi database trong một transaction. Lỗi thì dừng.
4. Ontology nhận kết quả, rồi Runtime nhả khoá.

Dừng ở bước nào thì Runtime cũng nhả khoá, và những gì đang được phép áp dụng vẫn như cũ.

**Vì sao ghi database trước.** Điều đã báo là xong không bị mất khi chương trình sập, và không agent nào dựa vào một điều mà
database chưa có. Cái giá là mỗi lần ghi phải chờ database. Cái giá đó chấp nhận được, vì LLM nghĩ một bước tính bằng giây, còn
một lần ghi thường tính bằng mili giây. Con số này chưa được đo.

**Vì sao cần khoá.** Từ lúc kiểm tới lúc Ontology nhận kết quả, không được để một agent khác bỏ mất tiền đề vừa kiểm.

## Ba nguyên tắc

- Chỉ Ontology giữ tri thức đang dùng. Các phần khác không giữ bản riêng.
- Không có đường nào vào Applicable mà không qua Inference. Tiên đề và luật được đặt ra thì không cần tiền đề, nhưng vẫn đi qua
  cùng cửa đó.
- Dữ liệu chỉ ghi thêm, không sửa, không xoá, nên lúc nào cũng xem lại được quá khứ.

## Database

Chủ dự án quyết làm Ontology trước, rồi mới tới database. Dùng loại nào thì **(mở)**. Ngày
03/12 chủ dự án từng nghĩ tới graph database, hoặc database nói chung. Những đề xuất đã có:

- **SQLite (đề xuất).** Nhúng thẳng vào chương trình, có transaction, và chỉ có một tiến trình ghi nên không vướng giới hạn một
  bên ghi của nó. Mỗi không gian có thể là một file.
- **Hai phần dữ liệu (đề xuất).** Một phần ghi các entity theo số thứ tự: Declared kèm nhãn và nơi khai báo, Tuple chỉ ghi số của
  các thành phần. Một phần ghi các thay đổi: ở version nào, file nào, mục nào được thêm hay bị bỏ. Kèm theo là thông tin từng
  version, text hiện tại và diff của file.
- **Nạp lại (đề xuất).** Đọc entity theo số thứ tự thì thành phần luôn có trước Tuple dùng nó, và ra đúng `EntityId` cũ.
  Applicable không cần lưu, vì dựng lại được từ các thay đổi.

**Nguồn:** [22/12, kiến trúc tổng thể](../notes/2026-12-22-kien-truc-tong-the.md),
[22/12, kiến trúc mới](../notes/2026-12-22-kien-truc-moi.md), [17/12](../notes/2026-12-17-kien-truc-he-thong.md),
phiên chat ngày 22/12 cho phần database.
