# Kiến trúc tổng thể (2026-12-22)

**Ghi lúc:** 2026-12-22 13:24 CST. Claude đề xuất trong phiên chat ngày 22/12, chủ dự án chốt.

Ghi chú trước là [2026-12-22-kien-truc-moi.md](2026-12-22-kien-truc-moi.md).

Các tầng giữ nguyên như ghi chú trước. Ghi chú này thêm cách cả hệ thống chạy: một tiến trình chạy thường trực, nhiều agent
dùng chung, ghi database trước. Sơ đồ ở đây thay sơ đồ ở mục 1 của ghi chú trước.

## 1. Sơ đồ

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

Dưới vạch đôi, mũi tên `A → B` nghĩa là A dùng B. Các mũi tên đi qua vạch đôi là yêu cầu gửi vào. Mọi thứ dưới vạch đôi,
trừ database, nằm trong một tiến trình.

Dữ liệu giữa Persistence và Ontology đi cả hai chiều: nạp lên và lưu xuống. Về code, Persistence biết Ontology, còn
Ontology không biết Persistence.

Runtime cũng đọc thẳng từ Ontology và đưa kết quả đã lưu vào đó (mục 4 và 5). Sơ đồ không vẽ mũi tên này cho gọn.

## 2. Việc của từng phần

| Phần | Việc |
|---|---|
| API | Agent hỏi và thêm tri thức qua đây |
| Compiler | Đọc file thành các mục. Lệnh `mtx` chỉ gửi yêu cầu vào tiến trình |
| Runtime | Mở Ontology, giữ khoá, điều phối từng lần ghi |
| Inference | Kiểm từng bước suy luận |
| Persistence | Lưu và nạp. Là phần duy nhất biết đang dùng database nào |
| Ontology | Giữ tri thức đang dùng của một không gian |
| MetaModel | Định nghĩa entity là gì |
| Core | Định nghĩa lỗi là gì |

### Bên trong Ontology

Claude đề xuất, chủ dự án chốt:

| Phần | Giữ gì |
|---|---|
| `EntityStore` | Có những entity nào. Đây là phần Entities trong ghi chú trước |
| `TupleIndex`, nằm trong `EntityStore` | Tìm Tuple theo thành phần, để cùng thành phần và cùng thứ tự thì không tạo trùng |
| `Applicable` | Mệnh đề nào đang được phép áp dụng |
| `Log` | Đã thêm, đã bỏ những gì |

`Applicable` và `Log` nằm trên `EntityStore`: chúng chỉ giữ `EntityId`, còn entity thật nằm trong `EntityStore`.

## 3. Một tiến trình chạy thường trực

**Chủ dự án đưa ra:** Ontology được nạp lên bộ nhớ để nhiều agent cùng thao tác trên đó đồng thời, trong một chương trình
chạy liên tục.

Database là bản gốc, giữ lâu dài. Ontology là bản làm việc trong bộ nhớ, để đọc và kiểm cho nhanh. Tắt đi thì nạp lại từ
database.

## 4. Đọc

Agent hỏi API, API hỏi Runtime, Runtime đọc Ontology rồi trả lời. Nhiều agent đọc cùng lúc được.

## 5. Ghi

Mọi lần ghi đi cùng một đường, dù đến từ agent hay từ file:

1. Runtime giữ khoá ghi của Ontology đó. Mỗi Ontology có khoá riêng, và mỗi lúc chỉ một lần ghi được chạy.
2. Inference kiểm. Sai thì báo lỗi, dừng.
3. Persistence ghi database trong một transaction. Lỗi thì dừng.
4. Ontology nhận kết quả, rồi Runtime nhả khoá.

Dừng ở bước nào thì Runtime cũng nhả khoá, và những gì đang được phép áp dụng vẫn như cũ.

**Vì sao ghi database trước.** Chủ dự án đã cân nhắc cách ghi vào Ontology trước rồi thỉnh thoảng mới lưu xuống, và chọn
không làm vậy. Ghi database trước thì điều đã báo là xong không bị mất khi chương trình sập, và không agent nào dựa vào một
điều mà database chưa có. Cái giá là mỗi lần ghi phải chờ database. Cái giá đó chấp nhận được, vì LLM nghĩ một bước tính
bằng giây, còn một lần ghi thường tính bằng mili giây. Con số này chưa được đo.

**Vì sao cần khoá.** Từ lúc kiểm tới lúc Ontology nhận kết quả, không được để một agent khác bỏ mất tiền đề vừa kiểm.

## 6. Ba nguyên tắc

- Chỉ Ontology giữ tri thức đang dùng. Các phần khác không giữ bản riêng.
- Không có đường nào vào Applicable mà không qua Inference. Tiên đề và luật được đặt ra thì không cần tiền đề, nhưng vẫn đi
  qua cùng cửa đó.
- Dữ liệu chỉ ghi thêm, không sửa, không xoá, nên lúc nào cũng xem lại được quá khứ.

Hệ quả của nguyên tắc thứ ba: entity đã lưu thì không bị xoá. Bỏ một mệnh đề là đưa nó ra khỏi Applicable, còn entity vẫn
nằm trong `EntityStore`.

## 7. Đã bàn, chưa chốt

- **Database nào.** Claude nghiêng về SQLite: nhúng thẳng vào chương trình, có transaction, và chỉ có một tiến trình ghi.
- **Ghi thành những bảng nào.** Claude đề xuất một phần cho entity và một phần cho các thay đổi đã thêm, đã bỏ. Chủ dự án
  quyết làm Ontology trước, rồi mới tới database.
- **Applicable là một tập chung hay chia theo file.**
