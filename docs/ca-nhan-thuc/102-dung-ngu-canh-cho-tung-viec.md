# Ca 102: Mỗi việc dựng lại ngữ cảnh từ đầu

**Thời gian:** 05/10/2026 đến 25/10/2026

## Tình huống

LLM mất ngữ cảnh khi làm lâu. Trước mỗi việc, phải lấy đúng những gì cần và không mang theo thứ thừa.

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Phiên 4ba1fdff, tin 77**, 05/10/2026 22:18

```text
oke. nhưng nếu mà bảo mày tìm một đoạn ý tưởng trừu tượng hơn, có cấu trúc suy luận kiểu gì đó, thì chắc là khó, đúng ko
```

**Phiên 4ba1fdff, tin 243**, 06/10/2026 18:03

```text
claude và gpt có thể có sự chính xác ở tầm ngắn hạn và trung hạn. nhưng đến dài hạn là gãy. context rot? nếu đưa knowledge vào file và document, thì đúng là cách rồi, nhưng format để viết các knowledge đó là gì? nếu viết bằng tiếng người thì có index được ko? có link được các tài liệu sang nhau ko? ko phải chỉ là AI làm có đúng ko, mà là con người tin AI thế nào trong lúc đến người còn quên?
```

**Phiên 4ba1fdff, tin 297**, 08/10/2026 14:45

```text
rồi thì mình cũng phải xây dựng một hệ thống retrieval hoàn chỉnh thôi. điều này tao đã ghi vào rồi
```

**Phiên 4ba1fdff, tin 435**, 08/10/2026 17:51

```text
tức là thực ra database hay gì ko biết, nhưng lúc đó mình sẽ là xây một RAG system hoàn chỉnh. mình thực sự sẽ cần pohair nghĩ là store cấc knowledge thế nào, store cái gì, vào đâu. kiểu thế? database kiểu như nào? thật là database ko? vì file V của mình cũng đã là một lưu trữ rồi? chỉ có runtime object được tao ra bởi file V mới chưa chắc đẫ persist, thì như thường thì chạy lại là khôi phục lại. còn nếu persist các object đó, thì mình cần database của V luôn. hiểu ý tao ko? thì thậm chí là có thể mình cần phải thực sự xây một bản V riêng cho mình luôn. các thư viện xung quanh,..., nói chung là phase 8 và 6 là đoạn cần triển khai thực sự. hệ thống phần mềm phải có lớp có lang, chuyên nghiệp, như là cách mudop BMMDL được làm. có thể là mình ko cần phải bắt chước BMMDL, nhưng mức độ về standard of engineering thì phải thực sự reach được tầm cỡ đó. nên là thực tế là mình sẽ ở đó tương đối là lâu
```

**Phiên 4ba1fdff, tin 509**, 08/10/2026 20:23

```text
vấn đề là cần load vào ngữ cảnh trước khi làm đúng ko? có cách nào để kiểm soát ngữ cảnh ko? ideally, đó là ở từng task thì retrieve lại ngữ cảnh từ đầu, xong set lại ngữ cảnh
```

**Phiên 4ba1fdff, tin 516**, 08/10/2026 20:30

```text
thứ nhất, đó là nếu các object trong V có thể được stored và queried một cách hiệu quả, thì phải có một cách storing nào đó cho chúng nó để mà có thể semantic search được này. (semantic search như bình thường thôi, kiểu approvedBy thì search chắc cũng pahir ra Approves, và should be là ở tầm đó thì LLM sẽ thấy được là đó là hai quan hệ ngược nhau)
```

**Phiên 4ba1fdff, tin 519**, 08/10/2026 20:33

```text
vậy là câu chuyện là mỗi task là dựng mọt khung ngữ cảnh. toàn bộ hệ thống thì có những kiểu task nào cho LLM
```

**Phiên 4ba1fdff, tin 727**, 17/10/2026 11:24

```text
sản phẩm này thì hơn gì tống một mớ document vào vector database rồi RAG? Lập luận thì cũng vứt vào được vector db mà nhỉ
```

**Phiên 4ba1fdff, tin 730**, 17/10/2026 11:49

```text
thực ra thì cũng vẫn là đồ thị ca thôi. bản chất hạ tầng này cũng là cái đồ thị. nhưng mà đồ thị không tự biết ai đứng sau cạnh trong đồ thị. phải được designed cho việc đó thì mói có. đồ thị ko tự boết cái gì hết hiệu lực, nhưng nếu có cơ chế manage chuyện đó thì cũng có. cái của tao là một hệ thống ngữ nghĩa xung quanh đồ thị đó được xây dựng chỉn chu hơn. honestly, fuck the business. the whole point của việc tao làm cái này, đó là tao làm vì Fine, I'll do it myself. tao cần nó grow thành business để nó scale. It's never about money for this. tao còn vui nếu simply có thằng làm.
```

**Phiên d93c2ffc, tin 7**, 25/10/2026 21:16

```text
hmm, nếu là graph của các file ghi rõ lập luận cũng có thể là mạnh. hmm, hiện tại phản hồi của ngta về obsidian là như nào? nó giải quyết được những vấn đề gì và ở những vấn đề gì thì nó ko giải quyết được
```

## Các điểm thay đổi

- Phiên 4ba1fdff, tin 509: ở từng việc thì lấy lại ngữ cảnh từ đầu rồi đặt lại.
- Tin 516: tìm approvedBy thì cũng phải ra Approves, và thấy hai quan hệ ngược nhau.
- Tin 727, 730: so với bỏ hết vào vector database; đồ thị không tự biết cái gì hết hiệu lực, phải thiết kế cho việc đó.
- Phiên d93c2ffc, tin 7: đồ thị các file ghi rõ lập luận cũng có thể mạnh.

## Kết cục

Mỗi việc là một lần dựng khung ngữ cảnh. Phải lấy lại được cả lập luận, không chỉ văn bản giống nhau.

## Nguồn

- Phiên `4ba1fdff-63d9-41ef-8f53-5562a2fb7f89`, thư mục `~/dev/projects`. Claude Code, chỉ còn lời bạn gõ.
- Phiên `d93c2ffc-fad4-48f3-b780-1f1ec384debc`, thư mục `~/dev/projects/contour-v`. app Claude, bản ghi đầy đủ.
