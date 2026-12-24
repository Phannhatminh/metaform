# FactStore, `thuộc_về`, graph và database (2026-12-24)

**Ghi lúc:** 2026-12-24 CST, từ phiên chat giữa chủ dự án và Claude đêm 23/12 sang 24/12.

Mỗi điểm ghi rõ ai đưa ra. **(đề xuất)** là ý của Claude mà chủ dự án chưa nói rõ là đồng ý. Ghi chú này nối tiếp
[ghi chú 23/12](2026-12-23-factstore.md).

## 1. Hai fact khác nhau

**Chủ dự án chốt:** `alice ∈ People` là một fact trong `FactStore`. Gọi `s` là statement "alice ∈ People", thì `s ∈ Applicable` là một
fact khác, cũng trong `FactStore`.

**Claude viết theo đó:** ghi fact này không tự sinh ra fact kia.

## 2. `thuộc_về` là một quan hệ bình thường

Ở bản `logic_execution_engine`, chủ dự án coi "thuộc" là quan hệ gốc, không biểu diễn thành một tập (20/03/2026):

> The "include" relation, or you can say "is a member of" relation, is a primitive relation, so we will not express that relation as a
> set [...] then the system will just record that information into a sparse binary incidence matrix.

**Chủ dự án đổi lại lần này:** coi nó là một quan hệ ở mức bình thường, như một `REL`. Một `REL` là một `SET`, nên nó thuộc cả hai, và
`(thuộc_về, REL)` thuộc về `thuộc_về`.

```
thuộc_về ∈ REL
thuộc_về ∈ SET
(thuộc_về, REL) ∈ thuộc_về
```

**Claude từng lo** mỗi fact kéo theo một fact nữa, mãi không dừng, và định cho `FactStore` xử lý riêng `thuộc_về`. **Chủ dự án bác:** nó chỉ
đẻ ra mãi khi cứ suy luận theo nó mãi. Fact chỉ được ghi khi có lập luận dẫn tới nó, nên không cần cơ chế riêng.

Dòng cuối ở trên được lưu bằng một Tuple và một fact:

```
EntityStore     #7  (#3, #2)        Tuple (thuộc_về, REL)
FactStore       (#7, #3)            Tuple đó ∈ thuộc_về
```

**Claude viết theo đó:** `x ∈ S` và `(x, S) ∈ thuộc_về` là hai fact riêng. Đi từ cái này sang cái kia là một bước suy luận, theo luật
"`x ∈ S` khi và chỉ khi `(x, S) ∈ thuộc_về`".

## 3. Alice is a Human

```
Human ∈ SET
Alice ∈ Human
```

`Human` là một tập vì có fact `Human ∈ SET`, không phải vì có class riêng. Câu "Humans are Mammals" thì khác, nó là một luật: với mọi x, nếu
`x ∈ Human` thì `x ∈ Mammal`.

## 4. Entity dựng sẵn

**Chủ dự án nhắc:** một bản cũ có bước setup các System Entity ngay trong `World`. Claude tìm thấy nó ở
`~/dev/projects/logic/logic_execution_engine`, file `src/engine/logic_engine.cpp`, hàm `World::bootstrap()`. Hàm này chạy ngay khi `World`
được tạo: tạo 5 tập `SET`, `REL`, `MAP`, `ENTITY`, `TUPLE`, và giữ id của chúng trong `World`.

**Claude đề xuất, chủ dự án duyệt:** `Ontology` của mỗi không gian tạo sẵn bốn entity, luôn mang số 1 đến 4:

```
#1 SET     #2 REL     #3 thuộc_về     #4 Applicable

SET ∈ SET            REL ∈ SET
thuộc_về ∈ REL       thuộc_về ∈ SET
Applicable ∈ SET
```

**(đề xuất)** Muốn ghi `x ∈ S` thì phải có `S ∈ SET` trước, để ghi nhầm như `People ∈ alice` bị chặn. Căn cứ là lời chủ dự án ngày 20/09/2026:
một object chỉ được làm cột của ma trận nếu nó là phần tử của tập `SET`, và `SET` cũng thuộc `SET`. Phép kiểm này phải chạy trước khi ghi
database. `FactStore` chỉ lưu, không kiểm.

## 5. Graph trong bộ nhớ

**Chủ dự án chốt:** dùng graph trong bộ nhớ, theo cách mà quan hệ cũng là đỉnh. Có hai loại cạnh:

```
Alice ──∈──▶ Human ──∈──▶ SET

(Lan, DM-5) ──∈──▶ Duyệt ──∈──▶ REL
     ├──thành phần 1──▶ Lan
     └──thành phần 2──▶ DM-5
```

Cách bị loại là để quan hệ làm nhãn của cạnh, như `Lan ──Duyệt──▶ DM-5`. Với cách đó thì không nói được `Duyệt ∈ REL`, quan hệ ba bên không vẽ
thẳng được, và không nói tiếp được về chính một cạnh.

| Cạnh | Ai giữ | Chiều xuôi | Chiều ngược |
|---|---|---|---|
| `∈` | `FactStore` | `sets`: `Alice` thuộc những tập nào | `members`: `Human` có những ai |
| Thành phần | `EntityStore` | Tuple gồm những gì | Entity nằm trong những Tuple nào |

Chiều ngược của thành phần để trả lời nhanh những câu như "Lan đã duyệt những gì".

**Claude đề xuất, chủ dự án đồng ý:** giữ hai kho riêng, vì `EntityStore` là "được nhắc tới" và không bao giờ xoá, còn `FactStore` là "được khẳng
định" và xoá được. Thêm lớp mỏng `Graph` ở trên, chỉ để đọc và không giữ dữ liệu riêng.

## 6. `FactStore`

**Chủ dự án chốt** dùng bản thiết kế đầu tiên: fact là một cặp hai `EntityId`, giữ trong hai bảng băm tra theo hai chiều.

```cpp
struct Fact {
  EntityId element;
  EntityId set;
};

class FactStore {
 public:
  explicit FactStore(const EntityStore& entities);

  bool add(Fact fact);                 // true nếu fact mới, false nếu đã có
  bool remove(Fact fact);              // true nếu đã xoá, false nếu vốn không có
  bool contains(Fact fact) const;

  std::vector<EntityId> members(EntityId set) const;
  std::vector<EntityId> sets(EntityId element) const;

 private:
  const EntityStore& entities_;
  std::unordered_map<EntityId, std::unordered_set<EntityId>> members_;
  std::unordered_map<EntityId, std::unordered_set<EntityId>> sets_;
};
```

1. Một fact chỉ có một bản. Thêm lần nữa thì kho không đổi.
2. `add` gặp id không có trong `EntityStore` thì báo `ENT002`, và kho giữ nguyên.
3. Hai bảng luôn khớp nhau. `add` hỏng giữa chừng thì hoàn lại cả hai.
4. Kho không tự suy ra gì, và không coi `thuộc_về` hay `Applicable` là đặc biệt.
5. Danh sách trả về xếp theo `EntityId`.
6. Không có fact nghĩa là chưa biết, không phải "không thuộc".

Lý do ghi fact, và việc lần theo lý do để xoá, là của `Log`. Kiểm bước suy luận là của Inference. Khoá là của Runtime.

## 7. Database

**Chủ dự án chốt:** dùng graph database, thay cho đề xuất SQLite của Claude. Database được trừu tượng hoá, để có thể có cả bản graph lẫn bản
SQLite.

Cách làm là **adapter**. Chủ dự án chỉnh tên class: `LadybugDatabaseAdapter`, vì LadybugDB mới là database thật.

```
Persistence ──▶ DatabaseAdapter  (interface)
                       ▲
            ┌──────────┴──────────┐
  LadybugDatabaseAdapter   SQLiteDatabaseAdapter
            │                     │
            ▼                     ▼
        LadybugDB               SQLite
```

Khác plugin ở chỗ thêm một database thì phải viết thêm adapter và build lại.

### Interface (đề xuất)

Lúc chạy, mọi câu hỏi được trả lời từ bộ nhớ, nên database chỉ có hai việc:

```cpp
struct WriteBatch {
  std::vector<EntityRecord> entities;     // entity mới
  std::vector<Fact> added;
  std::vector<Fact> removed;
  // các dòng Log, thêm khi thiết kế Log
};

class DatabaseAdapter {
 public:
  virtual ~DatabaseAdapter() = default;
  virtual void load(DatabaseReader& reader) = 0;       // đọc hết lên lúc khởi động
  virtual void commit(const WriteBatch& batch) = 0;    // ghi hết, hoặc không ghi gì
};
```

Một bộ test chạy chung cho mọi adapter. Truy vấn Cypher không đi qua interface này.

### LadybugDB (đề xuất)

Làm adapter này trước, bản SQLite sau. Những gì Claude tra được ngày 23/12/2026, từ tài liệu và repo của họ, chưa chạy thử:

- Nhúng thẳng vào chương trình, có API C++, giấy phép MIT.
- Có transaction. Nhiều transaction đọc cùng lúc, mỗi lúc một transaction ghi.
- Tách ra từ Kuzu năm 2025, sau khi Kuzu ngừng. Bản mới nhất là v0.24.1. Chưa tới 1.0, nên phải ghim phiên bản.

Neo4j và Memgraph thì chạy thành server riêng.

Phác thảo, chưa chạy thử. Statement dạng AST chưa có chỗ trong này, vì chưa thiết kế:

```cypher
CREATE NODE TABLE Entity(id INT64 PRIMARY KEY, kind STRING, label STRING,
                         source STRING, line INT64);
CREATE REL TABLE MemberOf(FROM Entity TO Entity);
CREATE REL TABLE Component(FROM Entity TO Entity, position INT64);
```

### Cách lưu (đề xuất)

- Mỗi không gian một database riêng. `id` chỉ là số thứ tự, còn mã không gian ghi một lần.
- Nạp entity theo số thứ tự, nên thành phần luôn có trước Tuple dùng nó. Sau đó nạp fact.
- `Log` cũng phải được lưu. Thiếu nó thì sau khi khởi động lại không biết xoá lan những fact nào.
- Một lần ghi hỏng có thể để lại entity trong bộ nhớ mà database chưa có. Lần ghi sau lưu luôn các entity đó, để số thứ tự không bị hụt.

## 8. Còn mở

`F` đã được ghi hai lần, vì `R1` và vì `R2`, thì xoá `R1` có mất `F` không? Claude nghiêng về không mất, vì luồng từ `R2` đến `F` đã có thật
trong `Log`. Để tới lúc làm `Log`.

## 9. Chủ dự án chốt thêm, cùng ngày

Ba điểm này thay cho chỗ ghi (đề xuất) hoặc còn mở ở các mục trên. Thiết kế cụ thể và cách làm thì **chưa bàn**.

- Muốn ghi `x ∈ S` thì bắt buộc phải có `S ∈ SET` trước (mục 4).
- Graph database là LadybugDB (mục 7).
- `F` đã được ghi vì cả `R1` lẫn `R2`, thì xoá `R1` chưa làm mất `F` (mục 8).

**`FactStore` là interface.** Chủ dự án nói `FactStore` chỉ là nơi lưu các fact, còn lưu bằng graph hay ma trận là chuyện implementation, và
code phải thể hiện đúng tinh thần đó. Vì vậy class ở mục 6 được tách thành interface `FactStore` và bản cài đặt `AdjacencyFactStore`.

## Nguồn tra cứu

- LadybugDB: [transaction](https://docs.ladybugdb.com/cypher/transaction), [concurrency](https://docs.ladybugdb.com/concurrency/),
  [API C++](https://docs.ladybugdb.com/client-apis/cpp), [repo](https://github.com/LadybugDB/ladybug)
- Kuzu ngừng: [The Register, 14/10/2025](https://www.theregister.com/2025/10/14/kuzudb_abandoned/)
- Lời chủ dự án ngày 20/03/2026 và 20/09/2026: [ca 08](../ca-nhan-thuc/08-bang-nhau-la-mot.md), [ca 41](../ca-nhan-thuc/41-tap-set.md)
