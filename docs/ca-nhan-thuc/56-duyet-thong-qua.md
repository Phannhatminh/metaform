# Ca 56: "Duyệt" và "thông qua" là một khái niệm hay hai

**Thời gian:** 06/10/2026

## Tình huống

Có lúc người ta nói "duyệt", có lúc nói "thông qua". Hệ thống ghi thành hai quan hệ Approve và PassedBy.

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Tin 11593**, 06/10/2026 17:00

```text
ê. nếu thế thì dường như là mình nên để cho LLM có nhiều sự tự do hơn, để sử dụng được việc nó có thể nhận ra là mình đang nói đến cùng 1 thứ, khi dùng các chữ khác nhau. tức là tao muốn hệ thống này của mình càng interactive càng tốt. thậm chí cả về auditability, thì llm cũng có thể giải thích được lại. nghĩa là, mày thử nghĩ là nếu các response để confirm là được built ra từ code, thì mình dường như có thể tạo ra một scope cho các thông tin cần sự chính xác, còn llm thì có thể trao đổi ở ngoài scope đó, đúng ko?
```

**Tin 11603**, 06/10/2026 17:36

```text
ơ, tao đã nói ban nãy là vấn đề về tính khác nghĩa này là mình sẽ giải quyết bằng việc nới lỏng LLM ra. LLM chính là thằng sẽ catch được chuyện này. chả phải thế sao. giờ tao chưa nói là implement how, tao chỉ make sure về behavior là ở trong tình huống như mày mô tả, LLM sẽ trình bày lại luôn cái issue về việc PassedBy và Approve dường như là một concept mà?
```

**Tin 11604**, 06/10/2026 17:38

```text
có chăng thì là llm quên mất là tháng trước cái khái niệm "duyệt" hay "thông qua" nó được ghi vào rồi. thế thôi.
```

**Tin 11605**, 06/10/2026 17:41

```text
yup. duyệt nhé. À, by the way, tao sẽ muốn là hệ này ko chỉ mô tả business, mà còn có thể nhận cả code, cả lời giải toán,... để mô tả
```

## Các điểm thay đổi

Không có trong các tin này.

## Kết cục

LLM phải nhận ra hai chữ dường như chỉ một khái niệm và nêu ra với người dùng. Ca này chọn "duyệt". Lỗi có thể xảy ra là LLM quên rằng tháng trước khái niệm đó đã được ghi.

## Nguồn

- Phiên `4ba1fdff-63d9-41ef-8f53-5562a2fb7f89`, thư mục `~/dev/projects`, 06/10/2026. Claude Code, `~/.claude/history.jsonl`, chỉ còn lời bạn gõ, không còn câu trả lời của Claude.
