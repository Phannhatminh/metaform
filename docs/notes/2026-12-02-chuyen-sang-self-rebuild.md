# Ghi chú bàn giao công việc 2026-12-02 — chuyển sang self_rebuild

## Note for Claude in the next session

23:45, Dec 2nd

- Dự án được chuyển từ `rebuild` sang `self_rebuild`. Phần đang làm ở `rebuild` là context
  để đọc tiếp, không phải bản phải giữ nguyên.
- Mình sẽ design runtime.
- Điểm giống nhau giữa dự án này và BMMDL (`mudop-core`) nằm ở lõi tư tưởng mô tả kiến thức,
  thành thực thể và quan hệ.
- Điểm khác nằm ở hai chỗ:
  - Tầm nhìn về semantic: của mình linh hoạt hơn, rộng hơn, mạnh hơn.
  - Mục tiêu dự án: BMMDL nhắm đến đảm bảo compliance theo một tập hợp các rules.
    Metaform nhắm đến việc trở thành một hạ tầng để quản lý knowledge cho LLM (knowledge layer).
- Những gì cần học từ BMMDL:
  - Kiến trúc MetaModel, BmModel, Registry.
  - Cách tổ chức code trong việc xây dựng compiler.
  - Tư tưởng về API.
  - Tư tưởng về object oriented principle.
  - Cách tổ chức tài liệu.
- Design pattern thì mình tự dùng theo cách của mình, nhưng principle thì phải học từ BMMDL.

## Trạng thái hiện tại

- Runtime được design thế nào thì sẽ bàn tiếp.
- Hiện tại đi theo hướng: **mệnh đề cũng là entity.**
