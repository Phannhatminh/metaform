# Đề xuất của Claude về cách tổ chức hệ thống (2026-12-03)

**Ghi lúc:** 2026-12-03 14:23 CST.

Ghi chú này chép lại một **đề xuất** của Claude, được đưa ra khi chủ dự án hỏi trong phiên ngày 03/12/2026.
Đề xuất này không phải quyết định. Chủ dự án có thể giữ, sửa hoặc bỏ bất kỳ phần nào. Mỗi phần đều ghi
rõ nó dựa trên nền giả định nào.

Ghi chú trước là [2026-12-02-chuyen-sang-self-rebuild.md](2026-12-02-chuyen-sang-self-rebuild.md).

## 1. Bối cảnh đã chốt trong phiên 03/12

Các điểm dưới đây do chủ dự án chốt, không phải đề xuất:

- Tách hai tầng khi tham khảo mudop-core (BMMDL):
  - **Ontological framework**: hệ thống cho rằng có những loại thứ gì tồn tại và phân hoạch chúng ra sao.
    Metaform **không** học theo BMMDL ở tầng này. Ví dụ: trong `BmModel` của BMMDL, mỗi loại khai báo
    (entity, rule, type, …) có một class riêng và một danh sách riêng, và rule không phải entity.
  - **Software design**: gồm kiến trúc, cấu trúc dữ liệu và lưu trữ, và nguyên tắc thiết kế hướng đối
    tượng. Metaform học theo BMMDL ở tầng này.
- Metaform có cùng luồng với BMMDL: file nguồn (đuôi tạm gọi `.mfx` hoặc `.mfs`, chưa chốt), qua Compiler,
  thành một cấu trúc trong bộ nhớ, rồi đưa vào persistence. Mục tiêu thì khác: Metaform là hạ tầng quản lý
  tri thức cho LLM và AI nói chung, không phải rule engine để bảo đảm compliance. LLM có thể dựa vào tri
  thức trong Metaform để dựng ra một rule engine như vậy, rồi mô hình hoá tri thức của nó về rule engine đó
  ngược lại vào Metaform.
- Persistence là một thành phần của hệ thống, nhưng loại database được chọn sau. Chủ dự án đang nghĩ tới
  graph database, hoặc database nói chung. Điểm này chưa chốt.

## 2. Nền giả định của đề xuất

- **G1 (lời chủ dự án):** runtime cần lưu ba loại thông tin: có những entity nào, có những mệnh đề nào
  được phép áp dụng, và log.
- **G2 (lời chủ dự án, ghi chú 02/12):** ontological framework của Metaform là "cái gì cũng là entity";
  mệnh đề cũng là entity.
- **G3 (lời chủ dự án):** software design học theo BMMDL.
- **G4 (trạng thái thư mục):** C++20, CMake, giữ các tên `TBLS.Core`, `TBLS.MetaModel`, `TBLS.Entities`.
- **G5 (Claude tự đặt):** Compiler và persistence nằm ngoài runtime; runtime không phụ thuộc vào chúng.
  Chủ dự án chưa nói gì về điểm này.

Đề xuất này **không** giả định các cấu trúc riêng của `rebuild` như tuple, scope hay bốn loại lý do, vì chủ
dự án đã nói những thứ đó chỉ để tham khảo.

## 3. Các tầng, từ dưới lên

```
TBLS.Core         Diagnostic, mã lỗi, MetaError                    (đã có)
TBLS.MetaModel    Entity là gì: EntityId, các dạng của entity
TBLS.Entities     Kho entity: có những entity nào                 (G1, phần 1)
TBLS.Runtime      Tập được phép áp dụng + log, gói trong một      (G1, phần 2 và 3)
                  aggregate
TBLS.Persistence  Repository interface + cài đặt                  (G5, làm sau)
TBLS.Compiler     Pipeline pass, đưa kết quả vào Runtime          (G5, làm sau)
```

Mỗi tầng là một target build riêng và chỉ phụ thuộc xuống các tầng bên dưới.

Ánh xạ sang BMMDL:

| Metaform | BMMDL |
|---|---|
| `TBLS.MetaModel` | `BMMDL.MetaModel` |
| `TBLS.Entities` | phần "có những gì" của `BmModel`, cộng `MetaModelCache` |
| `TBLS.Runtime` | `PlatformRuntime` |
| `TBLS.Persistence` | `IMetaModelRepository` và `EfCoreMetaModelRepository` |
| `TBLS.Compiler` | `CompilerPipeline` |

## 4. Những gì lấy từ software design của BMMDL

1. **Interface gốc nhỏ, dùng chung.** BMMDL có `IModelElement`, `INamedElement`, `IAnnotatable`. Ở
   Metaform, gốc là entity, có `EntityId` và có thể có vị trí nguồn. Theo G2, Metaform không tách
   `Rule`, `Entity`, `Field` thành các class ngang hàng.
2. **Một aggregate root**, có vai trò như `BmModel` hay `PlatformRuntime`. Khác với BMMDL, nó chứa **một**
   kho entity cộng các chỉ mục, không chia mỗi loại khai báo một danh sách. Chỗ khác này đi theo G2.
3. **Chỉ mục tách khỏi dữ liệu**, giống `MetaModelCache` (ví dụ `GetRulesForEntity`). Ở Metaform, chỉ mục
   có thể có dạng "các mệnh đề nhắc tới entity X". Chỉ mục nào cần thì làm sau.
4. **Repository interface cho persistence**, giống `IMetaModelRepository`. Runtime chỉ biết interface; còn
   backend (graph database hay một loại database khác) thì thay được. Phụ thuộc đi một chiều.
5. **Pipeline pass, context dùng chung và diagnostic có mã**, giống `ICompilerPass`, `CompilationContext`,
   `CompilationDiagnostic`. Metaform đã có `Diagnostic` và `ErrorCode` trong `TBLS.Core`.
6. **Visitor** để đi qua các dạng entity, giống `IExpressionVisitor`.

## 5. Scope Claude tự đặt thêm (gợi ý, chưa phải việc của chủ dự án)

- **S1:** log có thể là một tầng riêng hoặc nằm trong `TBLS.Runtime`. Đề xuất đặt nó trong Runtime vì G1
  xếp log ngang hàng với tập được phép áp dụng. Chủ dự án chưa nói gì về vị trí của log.
- **S2:** tầng giao tiếp với LLM (API, truy vấn tri thức) sẽ nằm trên cùng, tương ứng với `Runtime.Api` của
  BMMDL. Tầng này chưa có trong sơ đồ vì chưa có nền nào cho nó.
