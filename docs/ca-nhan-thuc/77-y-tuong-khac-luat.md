# Ca 77: Người thạo nghiệp vụ không tự viết được bằng ngôn ngữ của hệ

**Thời gian:** 24/09/2026 đến 26/09/2026

## Tình huống

Khách hàng thạo nghiệp vụ nhưng không viết được nghiệp vụ dưới ngôn ngữ hình thức. Thư viện dựng sẵn thì không phủ hết các trường hợp cụ thể.

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Phiên 74bd1c1b, tin 0**, 24/09/2026 16:01

```text
ê, cái hệ thống này tao mới nhận ra là, đúng, nó aim đến việc là xây dựng cho khách hàng (mà phần lớn là khách hàng doanh nghiệp) một bộ ngôn ngữ đặc tả hệ thóng tri thức nghiệp vụ và quản lý tri thức nghiệp vụ. đúng ko? vấn đề là nếu mà là như vậy, sẽ rất khó cho khách khi bảo những người vốn đang thạo nghiệp vụ lại phải "mô tả" lại dưới ngôn ngữ của mình. Mình có thể tạo ra nhưunxg bộ thư viện, nhưng như thế sẽ ko thể mô tả hết các tri thức nghiệp vụ trong vận hành và ở các trường hợp cụ thể. Nếu là thế, thì nó PHẢI là AI thôi. AI phải có khả năng nắm bắt thông tin và yêu cầu, và viết lại bằng ngôn ngữ. ngôn ngữ này cho phép mình đảm bảo những gì AI làm trên một chuẩn, thì đúng hơn, vì trước giờ AI thì nó vẫn sẽ xây dựng ra được một hệ thống agentic để quản lý và query tri thức đấy thôi? thế thì là hệ này chỉ là support cho những tri thức ở chiều cao hơn, và nhất quán hóa một interface để có thể systematically decode cái hành động của AI tức là gì về mặt nghiệp vụ.
```

**Phiên 74bd1c1b, tin 1**, 24/09/2026 16:02

```text
đúng. vấn đề AI dịch từ input vào V thì là vấn đề nằm ngoài V. nó lại là eval, post training,...
```

**Phiên 74bd1c1b, tin 9**, 24/09/2026 20:29

```text
Phải chứng minh được V hơn trace dạng văn bản. Đối thủ thật không phải một ngôn ngữ khác, mà là "log mọi thứ rồi cho LLM đọc lại". V cần thắng ở những việc text không làm được: query chính xác, phát hiện mâu thuẫn giữa các version, và chỉ ra kết luận nào cũ bị ảnh hưởng khi thực tế đổi.
- Tri thức nghiệp vụ đầy ngoại lệ và vùng xám. Nếu V chỉ biểu diễn được luật cứng, phần lớn tri thức vận hành sẽ không vào được. Khả năng biểu diễn ngoại lệ, mức độ chắc chắn, và việc "luật này đúng trừ khi..." sẽ quyết định V phủ được bao nhiêu.
 - tất cả mớ này, đều là vớ vẩn. project này đang build V. sản phẩm LÀ chuêynj khác. đây chỉ là cung cấp context để mày hiểu là V ultimately là sẽ serve cho cái point gì, chứ đéo phải bind theo
```

**Phiên 74bd1c1b, tin 41**, 26/09/2026 11:12

```text
cái mà tao hình dung là, giờ cái demand nó hình thù hơi khác. giờ mày cần một ngôn ngữ mô tả "ý tưởng". hồi trước là ngôn ngữ mô tả luật. luật, thì đơn giản hơn ý tưởng, và dễ vận hành hơn ý tưởng. vận hành một hệ thống luật cũng scalable hơn, cho đến cái nút thắt cổ chai của việc là số người nhớ cái ý tưởng form lên bộ luật giảm dần do tuổi tác, và cũng bất khả transfer.
```

**Phiên 74bd1c1b, tin 56**, 26/09/2026 11:50

```text
"điều này đúng vì điều kia", "luật này đứng trên luật kia", hay "ý tưởng này nói về chính ý tưởng khác". - được thì được, nhưng họ ko formalize được, vì thiếu ngôn ngữ chuẩn để formalize nó. thực ra là có, nhưng họ lại ko rót vốn vào những người biết ngôn ngữ đó, vì chính vision của họ về ngôn ngữ đó cũng đang chưa mạnh
```

**Phiên 74bd1c1b, tin 73**, 26/09/2026 12:20

```text
à, và quản lý được "trạng thái của hệ thống". tức là tao đâu chỉ ghi luật, tao còn ghi là điều gì đang xảy ra.
```

**Phiên 74bd1c1b, tin 81**, 26/09/2026 12:35

```text
tao nghĩ là để thực sự gọi là startup thì mình phải tìm ra cách để làm sao cho LLM formalize bài toán từ ngôn ngữ người vào thành V một cách thật đáng tin. có thể là phải dựng ra được bộ eval tốt. và post-training. tao nghĩ việc này có thể làm và optimize được chi phí
```

## Các điểm thay đổi

- Tin 0: thư viện không phủ hết, nên phải là AI nghe yêu cầu rồi viết lại bằng ngôn ngữ.
- Tin 1: dịch đúng hay không là việc ngoài V.
- Tin 41: trước đây cần ngôn ngữ tả luật, giờ cần ngôn ngữ tả ý tưởng.
- Tin 73: không chỉ ghi luật mà còn ghi điều đang xảy ra.
- Tin 81: phải tìm cách để LLM dịch đáng tin.

## Kết cục

Chuỗi là: lời người, AI dịch, V. Hệ giữ cả luật, ý tưởng và trạng thái. Liên quan đoạn 58, 60, 61 trong chua-chac.md.

## Nguồn

- Phiên `74bd1c1b-3a8a-4033-b6ce-852e430bf9b1`, thư mục `~/dev/projects/logic/vproof`. Claude Code, chỉ còn lời bạn gõ.
