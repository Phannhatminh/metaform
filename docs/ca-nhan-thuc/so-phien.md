# Sổ phiên

Lập ngày 23/12/2026. Từng phiên nằm trong [so-phien.csv](so-phien.csv), mỗi phiên một dòng.

## Tổng số

| Nguồn | Số phiên | Tin của bạn | Còn gì |
|---|---|---|---|
| App Claude | 91 | 984 | Bản ghi đầy đủ |
| App Claude, phiên đang thu thập này | 1 | không tính | Còn đang chạy |
| Claude Code | 25 | 35 | Bản ghi đầy đủ |
| Claude Code | 370 | 11.143 | Chỉ còn lời bạn gõ, không còn phần Claude trả lời |
| App Tables (rooms) | 60 | 431 | Bản ghi đầy đủ |
| Cursor | 10 | 524 | Có trong `state.vscdb` |
| Cursor, kho workspace | 5 | 15 | Chỉ còn lời bạn gõ |
| Codex | 1 | 10 | Bản ghi đầy đủ |
| Gemini (Antigravity) | 6 | chưa đếm được | File `.pb`, chưa giải mã được |
| App Claude, phiên cloud | 75 | chưa đếm được | Chỉ có mã phiên và thư mục |
| **Tổng** | **644** | **13.142** | |

## Kết quả đọc

| Nhãn | Số phiên |
|---|---|
| Không có ca | 382 |
| Không đọc được | 81 |
| Chưa chắc | 36 |
| Có ca | 108 |
| Không có tin | 36 |
| Phiên đang làm việc này | 1 |

Cột `ly_do` ghi số ca và mã ca của từng phiên. Với phiên không có ca, lý do là câu chung cho mọi phiên, không viết riêng từng phiên.

## Cách đếm

- Chỉ đếm lời bạn gõ. Lệnh `/...`, tin do máy hay agent khác gửi, và phiên chạy bằng script không tính vào số tin.
- Lời gõ của Claude Code lấy từ `~/.claude/history.jsonl`, bắt đầu từ 03/10/2025.
- Dòng lời gõ không có mã phiên được gộp theo thư mục, mã bắt đầu bằng `khong-ma:`. Mỗi dòng như vậy có thể là nhiều phiên.
- Trong các phiên còn bản ghi đầy đủ, có một cặp chung bản ghi: `4b3a56a0` và `cbbcb84b`. Tin chung của cặp này bị đếm ở cả hai.
- 155 đoạn dán không còn nội dung trên máy.
- Tin dài có phần giữa là log hoặc bài luận thì đọc lướt phần đó.
- [lap-so-phien.py](lap-so-phien.py) lập lại được các dòng, trừ 5 phiên Cursor workspace. Chạy lại script sẽ bỏ 5 dòng đó.

## Ngày thiếu phiên

Tìm bằng cách so ngày có commit hoặc ghi chú với ngày có phiên.

| Ngày | Dấu vết còn lại | Phiên | Thay bằng |
|---|---|---|---|
| 17/12/2026 | 1 ghi chú | Không có | Ghi chú. Nói về kiến trúc, không có ca |
| 18/12/2026 | 5 ghi chú | Không có | Ghi chú, lấy được [ca 65](65-ly-thuyet-nhom.md) |
| 19/12/2026 | 2 ghi chú, 18 commit | Không có | Ghi chú. Nói về versioning và kế hoạch, không có ca |
| Đêm 20 sang 21/12/2026 | Ghi chú lúc 15:58 ngày 21/12 | Chỉ còn từ 23:26 ngày 21/12 | Ghi chú, lấy được ca [60](60-projection.md), [66](66-hoang-lan.md), [67](67-tai-lieu-d.md), [68](68-hop-dong-5-ti.md) |
| 01/04/2026 | 1 commit sửa README | Không có | Không có ghi chú |
| 17/06/2026 | 2 commit đổi kiểu ID | Không có | Không có ghi chú |
| Tháng 6 đến 02/10/2025 | Commit của các bản trước trong `~/dev/archive/logic-machines` | Không có | Không có ghi chú |

- Ghi chú 18/12 còn một ví dụ, "ông A được thăng chức do ông B duyệt". Ghi chú chỉ có một câu và không có các bước, nên không lập hồ sơ.
- Các ngày có commit của bản trước từ 03/10/2025 đến 02/01/2026 đều có phiên. Thư mục `universal_logic_machine` có 54 file tài liệu tiếng Anh, sửa vào các ngày đều có phiên. Các file này chưa đọc hết, mới tìm theo tên mục ví dụ; những ví dụ tìm thấy nằm ở cuối [chua-chac.md](chua-chac.md).

## Chỗ không đọc được

Bạn quyết ngày 23/12/2026: không cần lấy các phiên cloud và Gemini, và phần thiếu của ngày 21/12 cũng bỏ qua được.

- **75 phiên cloud.** 10 phiên từng mở thư mục trong `metaform-tables` đã được thử đọc ngày 23/12, phiên nào cũng báo "the requested resource was not found". Mình không biết vì sao. 65 phiên còn lại chưa thử.
- **6 phiên Gemini.** File hội thoại `.pb` chưa giải mã được. Hai phiên còn kế hoạch và walkthrough về việc chuyển engine sang C++, đã đọc, không có ca.
- **Ngoài máy này:** claude.ai, ChatGPT và máy khác không nằm trong sổ.
- Phiên bị xoá mà không để lại commit hay ghi chú thì không phát hiện được.
