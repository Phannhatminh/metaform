# 02. Kiến trúc

`Log`, Inference và đường ghi chưa được thiết kế lại theo `FactStore`. Danh sách ở [tài liệu 08](08-ke-hoach-build.md#những-phần-bị-factstore-ảnh-hưởng).

## Sơ đồ

```
    agent    agent    agent            file .mtx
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
        │  ┌───────────────┐                      │
        │  │ Graph         │                      │
        │  └───────┬───────┘                      │
        │          ▼                              │
        │  ┌───────────────┐   ┌───────────────┐  │
        │  │ FactStore     │   │ Log           │  │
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

| Phần | Giữ gì | Ví dụ |
|---|---|---|
| `EntityStore` | Có những entity nào, gồm cả statement và chính `Applicable` | `A`, `GiámĐốc`, `ĐượcKý`, `Applicable`, luật `s` |
| `TupleIndex`, nằm trong `EntityStore` | Tìm Tuple theo thành phần, để cùng thành phần và cùng thứ tự thì không tạo trùng | |
| `FactStore` | Có những fact nào, dạng `x ∈ S`. Là interface, cách lưu nằm ở bản cài đặt | `A ∈ GiámĐốc`, `s ∈ Applicable` |
| `Graph` | Không giữ gì. Đọc `EntityStore` và `FactStore` như một graph | `Alice ──∈──▶ Human` |
| `Log` | Các thao tác ghi, kèm lý do | ghi `A ∈ ĐượcKý`, vì luật `s` và `A ∈ GiámĐốc` |

`FactStore` và `Log` nằm trên `EntityStore`: chúng chỉ giữ `EntityId`, còn entity thật nằm trong `EntityStore`. `Graph` đọc cả `FactStore` lẫn
`EntityStore`.

**`Applicable` không phải một phần của Ontology.** Nó là một tập hợp trong thế giới, như `People` hay `GROUP`, chứa những statement
đang được phép áp dụng. Cả Ontology có một tập `Applicable` chung, không chia theo file. Xem
[tài liệu 03](03-khong-gian-va-entity.md).

## Graph trong bộ nhớ

Tri thức trong Ontology là một graph. Mọi entity là đỉnh, kể cả quan hệ và Tuple. Có hai loại cạnh:

```
Alice ──∈──▶ Human ──∈──▶ SET

(Lan, DM-5) ──∈──▶ Duyệt ──∈──▶ REL
     ├──thành phần 1──▶ Lan
     └──thành phần 2──▶ DM-5
```

| Cạnh | Ai giữ | Chiều xuôi | Chiều ngược |
|---|---|---|---|
| `∈` | `FactStore` | `Alice` thuộc những tập nào | `Human` có những ai |
| Thành phần | `EntityStore` | Tuple gồm những gì | `Lan` nằm trong những Tuple nào |

**Hai kho, một graph** (chủ dự án đồng ý 24/12). `EntityStore` giữ những gì được nhắc tới, và không bao giờ xoá. `FactStore` giữ những gì được
khẳng định, và xoá được. Vì khác nhau như vậy nên hai kho không gộp làm một. `Graph` là lớp mỏng chỉ để đọc, nằm trên cả hai.

Nhờ có đủ hai chiều mà đi được từ bất kỳ đỉnh nào. "Lan đã duyệt những gì" được tìm như sau:

```
Lan → các Tuple có Lan ở vị trí 1 → giữ những cái ∈ Duyệt → lấy vị trí 2
```

Quan hệ không phải là nhãn của cạnh, như `Lan ──Duyệt──▶ DM-5`. Vẽ như vậy thì không nói được `Duyệt ∈ REL`, và quan hệ ba bên không vẽ
thẳng được.

## Một tiến trình chạy thường trực

Ontology được nạp lên bộ nhớ để nhiều agent cùng thao tác trên đó đồng thời, trong một chương trình chạy liên tục.

Database là bản gốc, giữ lâu dài. Ontology là bản làm việc trong bộ nhớ, để đọc và kiểm cho nhanh. Tắt đi thì nạp lại từ
database.

## Đọc

Agent hỏi API, API hỏi Runtime, Runtime đọc Ontology rồi trả lời. Nhiều agent đọc cùng lúc được.

## Ghi

Mọi lần ghi đi cùng một đường, dù đến từ agent hay từ file:

1. Runtime giữ khoá ghi của Ontology đó. Mỗi Ontology có khoá riêng, và mỗi lúc chỉ một lần ghi được chạy.
2. Inference kiểm. Sai thì báo lỗi, dừng. Điều kiện `S ∈ SET` ở [tài liệu 03](03-khong-gian-va-entity.md#entity-dựng-sẵn) đã
   chốt. Kiểm nó ở bước này, trước khi ghi database, là **(đề xuất)**.
3. Persistence ghi database trong một transaction. Lỗi thì dừng.
4. Ontology nhận kết quả, rồi Runtime nhả khoá. Fact vào `FactStore`, thao tác kèm lý do vào `Log` **(đề xuất)**.

Dừng ở bước nào thì Runtime cũng nhả khoá, và `FactStore` vẫn như cũ.

**Vì sao ghi database trước.** Điều đã báo là xong không bị mất khi chương trình sập, và không agent nào dựa vào một điều mà
database chưa có. Cái giá là mỗi lần ghi phải chờ database. Cái giá đó chấp nhận được, vì LLM nghĩ một bước tính bằng giây, còn
một lần ghi thường tính bằng mili giây. Con số này chưa được đo.

**Vì sao cần khoá.** Từ lúc kiểm tới lúc Ontology nhận kết quả, không được để một agent khác bỏ mất tiền đề vừa kiểm.

**Tạo entity cũng qua khoá của Runtime**, kể cả khi agent đang làm nháp (chủ dự án chốt 24/12). `EntityStore` không tự khoá, nên hai agent tạo
entity cùng lúc mà không có khoá thì có thể nhận trùng `EntityId`.

## Ba nguyên tắc

- Chỉ Ontology giữ tri thức đang dùng. Các phần khác không giữ bản riêng.
- Không có fact nào vào `FactStore` mà không qua Inference, kể cả `s ∈ Applicable`. Tiên đề và luật được đặt ra thì không cần tiền
  đề, nhưng vẫn đi qua cùng cửa đó. Nói theo `FactStore` như vậy là **(đề xuất)**; bản chốt 22/12 nói về `Applicable`.
  Ngoại lệ là các fact đi kèm [entity dựng sẵn](03-khong-gian-va-entity.md#entity-dựng-sẵn).
- Entity chỉ thêm, không sửa, không xoá. Fact thì mất khi lý do ghi nó bị xoá.

## Database

Database lưu các entity và các fact (chủ dự án nói 23/12). `s ∈ Applicable` là một fact nên cũng được lưu như mọi fact khác. File
nguồn không nằm trong database.

**Dùng graph database** (chủ dự án chốt 24/12), làm sau Ontology.

Persistence nói chuyện với database qua một interface. Mỗi database có một adapter, nên có thể có cả bản graph lẫn bản SQLite:

```
Persistence ──▶ DatabaseAdapter  (interface)
                       ▲
            ┌──────────┴──────────┐
  LadybugDatabaseAdapter   SQLiteDatabaseAdapter
            │                     │
            ▼                     ▼
        LadybugDB               SQLite
```

Database nào được dùng thì chọn bằng cấu hình lúc khởi động. Thêm một database là viết thêm một adapter rồi build lại.

**Graph database là LadybugDB** (chủ dự án chốt 24/12). Nó nhúng thẳng vào chương trình, có API C++, nhiều bên đọc và một bên ghi. Chưa tới
1.0 nên phải ghim phiên bản. Chưa chạy thử.

Những đề xuất chưa duyệt:

- **Làm adapter của LadybugDB trước, bản SQLite sau (đề xuất).**
- **Interface có hai việc (đề xuất).** `load` đọc hết lên lúc khởi động, `commit` ghi trọn một lần ghi hoặc không ghi gì. Lúc chạy, mọi
  câu hỏi được trả lời từ bộ nhớ.
- **Mỗi không gian một database (đề xuất).**
- **Lưu cả `Log` (đề xuất).** Không có nó thì sau khi khởi động lại, xoá một lý do sẽ không biết fact nào phải mất theo.
- **Nạp lại entity (đề xuất).** Đọc entity theo số thứ tự thì thành phần luôn có trước Tuple dùng nó, và ra đúng `EntityId` cũ.
- **Entity còn lại sau một lần ghi hỏng (đề xuất).** Lần ghi sau lưu luôn chúng, để số thứ tự trong database không bị hụt.

Code của interface và phác thảo cách lưu ở [ghi chú 24/12](../notes/2026-12-24-factstore-graph-database.md#7-database).

**Nguồn:** [24/12, FactStore và database](../notes/2026-12-24-factstore-graph-database.md),
[23/12, FactStore](../notes/2026-12-23-factstore.md),
[22/12, kiến trúc tổng thể](../notes/2026-12-22-kien-truc-tong-the.md),
[22/12, kiến trúc mới](../notes/2026-12-22-kien-truc-moi.md), [17/12](../notes/2026-12-17-kien-truc-he-thong.md),
phiên chat ngày 22/12 cho phần database.
