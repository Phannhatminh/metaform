# Chiến lược gom các ca nhận thức về Metaform

Ngày 23/12/2026. "Mình" là Claude, "bạn" là người dùng.

## Mục tiêu

Gom mọi lần bạn cầm một tình huống cụ thể và tự chạy luồng nhận thức qua từng bước, như ca Projection. Gom xong thì hai bên cùng dựng lại luồng lập luận trên đó. Trong lúc gom, mình không phân loại và không rút khung.

## Thế nào là một ca

- Có một thứ cụ thể đang được nghĩ tới, không phải luật chung.
- Có các bước nối nhau: đang có gì, nhìn vào đâu, nhận ra gì, đi tiếp thế nào.
- Bước đi là của bạn. Ví dụ Claude tự viết chỉ tính khi bạn nhận hoặc sửa nó.

Đoạn nào không chắc thì vẫn giữ, để riêng cho bạn quyết.

## Bước 1: Lập sổ mọi cuộc trò chuyện

- Liệt kê mọi phiên trên máy, ở mọi thư mục dự án: Claude Code, app Claude (cả phiên đã lưu trữ), Codex, Gemini.
- Mỗi phiên một dòng: ngày, thư mục, số tin nhắn của bạn, nhãn, đã đọc tới đâu.
- Phiên nối tiếp hoặc tách nhánh thì ghi rõ quan hệ, để không đếm trùng.

## Bước 2: Làm mẫu ca Projection

- Đi từ note ngày 21/12, lần về đoạn chat gốc, rồi ghi thành một mục hoàn chỉnh.
- **Dừng lại cho bạn xem.** Bạn sửa mẫu thì mình chỉnh định nghĩa và cách ghi trước khi quét tiếp.

## Bước 3: Gắn nhãn từng phiên

- Xem lời bạn gõ trong từng phiên rồi gắn **có**, **không** hoặc **chưa chắc**.
- Không loại phiên nào chỉ vì tên thư mục hay thiếu từ khoá, vì Metaform từng mang nhiều tên.
- "Không" phải kèm lý do. "Chưa chắc" thì đọc như "có".

## Bước 4: Đọc và lấy ca

- Đọc toàn bộ tin nhắn của bạn theo thứ tự thời gian. Mở phần Claude trả lời khi cần ngữ cảnh.
- Phiên từng bị nén thì đọc bản ghi gốc, không đọc bản tóm tắt.
- Lấy trọn đoạn, từ lúc nêu tình huống tới lúc chốt hoặc bỏ, kể cả chỗ bạn sửa Claude.

## Bước 5: Ghi từng ca

- **Tình huống** và **các bước**, theo nguyên văn lời bạn.
- **Chỗ rẽ hoặc sửa**, và **kết cục**.
- **Nguồn:** phiên và ngày.
- **Diễn giải của mình:** để riêng, không trộn vào lời bạn.

Ca lặp lại ở nhiều phiên thì gộp một mục và giữ đủ các phiên bản.

## Bước 6: Kiểm xem có sót không

- **Theo số lượng:** số tin nhắn đã đọc phải bằng số trong sổ.
- **Theo thời gian:** ngày nào có note, commit hoặc file Metaform thay đổi mà không có phiên nào thì là lỗ hổng.
- **Theo nội dung:** ca được nhắc lại mà chưa thấy bản gốc thì truy tiếp.
- **Phiên đã mất:** tìm bản khác, không có thì ghi là mất.

## Kết quả

1. Tập các ca, theo thứ tự thời gian.
2. Sổ phiên: tổng số, đã đọc, bỏ qua kèm lý do.
3. Danh sách chỗ thiếu và các đoạn chưa chắc.

## Giới hạn

Cách này chỉ phủ được những gì còn trên máy. Chat ở claude.ai, ChatGPT hay máy khác thì cần bạn chỉ chỗ hoặc xuất ra.
