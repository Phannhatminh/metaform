# Ca 57: Đổi luật hoặc xoá luật thì kết luận cũ ra sao

**Thời gian:** 08/10/2026

## Tình huống

Một bộ luật đã sinh ra nhiều chứng minh và kết luận. Giờ có luật bị đổi hoặc xoá.

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Tin 11857**, 08/10/2026 19:38

```text
nhuwng khi đổi luật, hoặc khi xóa luật, thì sao? toàn bộ chỗ luật lại phải được recompiled à
```

**Tin 11858**, 08/10/2026 19:41

```text
thực ra, tao nghĩ là phải versioning cả bản đồ phụ thuộc. và các chứng minh, lập luận trên một bộ luật, thì phải được specified rõ ràng là applied lên bộ nào, versio  nào. thế là được, vì như thế mình biến được động thành tĩnh. sang version mới, thì mình có thể tính lại từ bản đồ phụ thuôcj, rồi tính lại bản đồ phụ thuộc mới, khôi phục lại nhưungx proof vẫn cần giữ
```

**Tin 11859**, 08/10/2026 19:43

```text
chứng minh thì mình ko chia thành phủ định hay ko. mà mình dựa vào cách thức chứng minh. nếu chứng minh thuần V, ở trong V, hiểu ko, thì phủ định hay khẳng định cũng vậy
```

**Tin 11861**, 08/10/2026 19:45

```text
còn nếu luật mới thì engine phải chạy lại thôi. thường thì luật mới thì thường là engine đằng nào cũng phải chạy lại. hiểu ko
```

**Tin 11862**, 08/10/2026 19:45

```text
thì engine chạy xong thì cũng có thể query lại các thứ mà bị depends vào engine ấy
```

**Tin 11863**, 08/10/2026 19:47

```text
nhưng mà luật handle trước các phân tích, lập luận nhé. engine đằng trước, phân tích, lập luận digest sau
```

**Tin 11864**, 08/10/2026 19:48

```text
vì, đúng là thực tế thì nhiều phân tích lập luận là để đưa ra luật. nhưng mà hệ thống vẫn cứ biết luật là thế đẫ, hiểu justification sau
```

## Các điểm thay đổi

- Tin 11857 hỏi có phải biên dịch lại tất cả không. 
- Tin 11858 trả lời: đánh version cho cả bản đồ phụ thuộc, và mỗi chứng minh nói rõ nó áp lên version nào.

## Kết cục

Sang version mới thì tính lại từ bản đồ phụ thuộc, khôi phục những chứng minh còn giữ được. Hệ thống nhận luật trước, hiểu lý do sau, dù ngoài đời lập luận thường có trước để đưa ra luật.

## Nguồn

- Phiên `4ba1fdff-63d9-41ef-8f53-5562a2fb7f89`, thư mục `~/dev/projects`, 08/10/2026. Claude Code, `~/.claude/history.jsonl`, chỉ còn lời bạn gõ, không còn câu trả lời của Claude.
