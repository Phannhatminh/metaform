# Kiến trúc mới: Ontology và Runtime (2026-12-22)

**Ghi lúc:** 2026-12-22 00:28 CST. Chốt trong phiên chat giữa chủ dự án và Claude, đêm 21 sang 22/12.

Ghi chú trước là [2026-12-21-projection-va-goc-nhin.md](2026-12-21-projection-va-goc-nhin.md).

Ghi chú này thay sơ đồ các tầng ở mục 1 và phần không gian lồng nhau ở mục 6 của
[2026-12-17-kien-truc-he-thong.md](2026-12-17-kien-truc-he-thong.md). Các ghi chú cũ được giữ nguyên nội dung, nên
tên `TBLS.Entities` và chữ "Runtime" ở đó dùng theo nghĩa cũ.

## 1. Sơ đồ

```
  file nguồn                  LLM gọi thẳng
       │                            │
       ▼                            ▼
┌──────────────┐             ┌─────────────┐
│   Compiler   │             │     API     │
└──────┬───────┘             └──────┬──────┘
       │                            │
       └─────────────┬──────────────┘
                     ▼
              ┌─────────────┐
              │   Runtime   │   điều phối
              └──────┬──────┘
                     │
       ┌─────────────┴──────────────┐
       ▼                            ▼
┌──────────────┐             ┌─────────────┐
│  Inference   │             │ Persistence │ ◄───► database
└──────┬───────┘             └───┬─────▲───┘
       │                         │     │
       │ kiểm rồi ghi        nạp │     │ lưu
       │                         │     │
┌──────▼─────────────────────────▼─────┴───┐
│                 Ontology                 │
│                                          │
│  Entities     có những entity nào        │
│  Applicable   mệnh đề được phép áp dụng  │
│  Log          đã xảy ra những gì         │
└────────────────────┬─────────────────────┘
                     │ dùng khuôn
                     ▼
              ┌─────────────┐
              │  MetaModel  │   entity là gì
              └──────┬──────┘
                     │
                     ▼
              ┌─────────────┐
              │    Core     │   lỗi là gì
              └─────────────┘
```

Mũi tên `A → B` nghĩa là A dùng B, trừ hai mũi tên trên cùng là đầu vào, và hai mũi tên giữa Persistence và Ontology
là chiều dữ liệu. Về code, Persistence biết Ontology, còn Ontology không biết Persistence.

## 2. Ontology

- **Chủ dự án đưa ra:** cái mà chủ dự án gọi là runtime vốn gồm cả ba thứ: các entity, log, và tập mệnh đề đang được
  phép áp dụng. Đề xuất ngày 03/12 của Claude đã tách entity ra thành tầng `TBLS.Entities` và gọi phần còn lại là
  `TBLS.Runtime`, không đúng ý đó.
- **Claude đề xuất, chủ dự án chốt:** khối gồm ba thứ này tên là `TBLS.Ontology`. Entities là một phần bên trong nó,
  không còn là một tầng riêng.
- **Claude đề xuất, duyệt cùng lúc:** mỗi không gian là một object `Ontology`, tự giữ các entity của mình.

Một mệnh đề có trong Entities không có nghĩa là nó được phép áp dụng. Việc đó do Applicable ghi.

## 3. Runtime

**Chủ dự án chốt:** `TBLS.Runtime` làm công việc giống `PlatformRuntime` của BMMDL: khởi động, nạp từ database, mở
Ontology, và làm cửa vào cho Compiler và API. Nó không giữ tri thức.

## 4. Không gian

**Chủ dự án đưa ra:** mỗi không gian là một thế giới riêng, không dùng được entity của không gian khác. Điều này theo
hướng của [2026-12-18-khong-gian-tam-thoi.md](2026-12-18-khong-gian-tam-thoi.md).

Hệ quả: mọi thành phần của một Tuple phải thuộc cùng một không gian.

## 5. MetaModel

**Chủ dự án chốt:** làm giống bản `rebuild`. Đã có code và test cho `EntityId`, `Entity`, `Declared`, `Tuple`,
`EntityVisitor`, `EntityFactory` và `CreationKey`.

Khác bản `rebuild` ở một điểm, do Claude đề xuất và chủ dự án duyệt: `EntityId` gồm mã không gian (24 bit) và số thứ tự
trong không gian (40 bit), thay cho mã kho và số thứ tự trong kho. Mã không gian giữ nguyên qua các lần chạy.

Điểm này trả lời câu 1 ở giai đoạn 1 của [2026-12-19-ke-hoach-build.md](2026-12-19-ke-hoach-build.md). Câu 4 ở đó cũng
đã có câu trả lời là visitor. Câu 2 và 3 về Value chưa được quyết; bản hiện tại không có Value.

## 6. Tên file

**Chủ dự án chốt:** tên file C++ viết chữ thường hết, ví dụ `entityid.hpp`. Tên class giữ nguyên, ví dụ `EntityId`.

## 7. Claude đề xuất, chưa duyệt

- Kho entity không xoá entity.
- Khi sửa một file, lưu xuống database thành công rồi Ontology mới nhận kết quả mới.
- Runtime cấp mã không gian, và bảo đảm mỗi không gian chỉ được mở một lần.
