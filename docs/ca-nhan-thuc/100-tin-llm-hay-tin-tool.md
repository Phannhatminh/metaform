# Ca 100: Một câu hỏi: tin vào LLM hay tin vào tool

**Thời gian:** 06/10/2026 đến 08/10/2026

## Tình huống

LLM tự nó trả lời đúng khá tốt, còn hệ thống đôi khi chưa theo kịp nó. Khi hai bên lệch nhau thì theo bên nào, và sửa thế nào?

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Phiên 4ba1fdff, tin 271**, 06/10/2026 21:09

```text
tức là đúng là thực ra như thế là hệ thống chưa theo kịp LLM. thì đúng là khi sai thì mình cần phải cho hệ thống khả năng nắm bắt những điểm mà so với LLM nó ko tự nắm được luôn, đúng ko? như là bỏ đi một luật, hay là kiểu thế. nghĩa là để ý thì cấc giới hạn kỹ thuật ảnh hưởng vào cũng nhiều
```

**Phiên 4ba1fdff, tin 272**, 06/10/2026 21:10

```text
nên là nới LLM ra là oke, để ít nhất phải ngang LLM without hệ thống. sau đó, mình mới tối ưu cho việc làm được những thứ thường mà LLM ko làm được. hiểu ý?
```

**Phiên 4ba1fdff, tin 273**, 06/10/2026 21:11

```text
tức là, mình sẽ phải làm thế nào để tận dụng 100% power của mô hình. điểm số lúc nãy chính là bằng chứng cho việc là LLM ko được khai thác 100%. tao tin là với LLM mà được khai thác 100% thì hệ thống này sẽ cực kỳ tuyệt vời
```

**Phiên 4ba1fdff, tin 274**, 06/10/2026 21:14

```text
vì là gì, base-line là LLM hoàn toàn đã keep track và nắm đúng thông tin rất tốt rồi, đúng chứ. nếu thế thì mình hoàn toàn có cơ sở để tin là hệ thống sẽ được LLM viết vào nói chung là chuẩn. nó chỉ không chuẩn khi mà hệ thống ko support cho những thao tác đó của LLM. và một khi ghi vào đã chuẩn, thì hệ thống sẽ là memory layer luôn. về sau LLm có thể query back, retrieve lại context. điều này sẽ oke để tránh được việc LLM bị context-rot, giúp scale. tức là mình tập trung vào expressibility và retrieval, hiểu ý ko? ừ và nâng giới hạn lên đi
```

**Phiên 4ba1fdff, tin 275**, 06/10/2026 21:17

```text
mày hiểu ko? expressibility của LLM cũng mạnh. retrieval cũng ko phải vấn đề. nhưng retrieval cho những cấu trúc phức tạp, như reasoning, thì basically là chưa ma nào làm. đó là điểm mà tao fill into
```

**Phiên 4ba1fdff, tin 276**, 06/10/2026 21:27

```text
và nên nhớ là hệ này thì ko chỉ là memory layer. nó provide memory layer, nhưng tự nó cũng chính là knowledge base của toàn bộ tổ chức, về những thực thể trong business knowledge. tất cả, từ nhân viên, hay là scenario, hay là phòng ban, hay là một cái giày, hay là các bài toán, database, hạ tầng, source code,... thì từ chính knowledge base này, lúc đó, hệ thống có thể ra các quyết định thực thi, tác động lên các đối tượng thật được linked với các object của hệ thống, và keep track state của cả một lũ object trong hệ thống. thì lúc đó, đây sẽ là một hệ điều hành. à, 3 trục, đó là expressibility, retrieval, và auditability. nghĩa là retrieval ở đây mình support specifically cho expressibility ở mức này là để audit được luôn cả reasoning flow. hơn nữa, người dùng có thể hỏi LLM, và để nó giải thích hệ thống. LLM có thể sử dụng tool để trace và audit, và từ đó parse ra lời giải thích cho người dùng hiểu. tốt nhất là qua LLM. đương nhiên, để đảm bảo, thì người dùng có thể click vào một cái 3 chấm dọc bên cạnh response của contour, click 3 chấm rồi nó sẽ hiện ra các options, thì ở đó có mọt option là audit. lúc đó, shell sẽ được bật lên ở phía dưới màn hình (như VSCode) và kết quả audit sẽ được print out. nên như thế, chứ đừng để V và ngôn ngữ audit lẫn lộn trong không gian chat informally. hệ thống nên đủ rộng để sự thông minh của LLM có thể được tận dụng 100%, hiểu ko, basically point của tao là vậy.
```

**Phiên 4ba1fdff, tin 279**, 06/10/2026 21:49

```text
ý tao là với một câu hỏi, thì mày tin vào llm hay tin vào tool? và nếu tin vào tool, thì mày ép LLM làm theo tool đến mức nào? kiểu kiểm kỹ? vì LLM tự nó cũng có capability tốt, đó là điều mình học được ra đúng ko?
```

**Phiên 4ba1fdff, tin 280**, 06/10/2026 21:50

```text
đồng ý. và khi sửa, thì việc sửa cũng sẽ lại được ghi lại. vì thế, sau này, lại auditable.
```

**Phiên 4ba1fdff, tin 281**, 06/10/2026 21:51

```text
có. LLM khi sửa thì sẽ tranh thủ ngay thời điểm sửa với đầy đủ context, phải mô tả toàn bộ lý do sửa, để về sau đoạn đó có thể audit được.
```

**Phiên 4ba1fdff, tin 523**, 08/10/2026 20:48

```text
thực ra lowkey nhé. nếu mày để ý đi, LLM nó ko nói sai. hiểu ko? thực ra thế là đủ tốt. hãy nghĩ là toàn cái hệ này cũng chỉ là để support cho retrieval của LLM, để nó có khả năng retrieval được lập luận nữa. vậy thôi. tổ chức ý tưởng, retrieval được lập luận. 3 cái trục qua tao nói la fgif
```

**Phiên 4ba1fdff, tin 524**, 08/10/2026 20:50

```text
thực ra rồi LLM sẽ còn tự do hơn. quy chuẩn áp đặt LLM là phải nói đúng như những gì hệ nói là ko hợp lý. LLM generally là đủ thông minh, chỉ là bị vấn đề mất context, và ko store được luồng lập luận. thế thôi.
```

## Các điểm thay đổi

- Tin 271, 272: khi hệ kém hơn LLM thì mở khả năng của hệ ra trước, ít nhất phải ngang LLM chạy một mình.
- Tin 274: LLM ghi vào đã chuẩn thì hệ thành bộ nhớ để LLM lấy lại ngữ cảnh.
- Tin 280, 281: khi sửa thì ghi lại việc sửa và lý do, ngay lúc còn đủ ngữ cảnh.
- Tin 524: không ép LLM nói đúng như hệ; LLM chỉ thiếu ngữ cảnh và chỗ lưu luồng lập luận.

## Kết cục

Hệ thống phục vụ việc lấy lại lập luận. Mọi lần sửa đều để lại dấu vết.

## Nguồn

- Phiên `4ba1fdff-63d9-41ef-8f53-5562a2fb7f89`, thư mục `~/dev/projects`. Claude Code, chỉ còn lời bạn gõ.
