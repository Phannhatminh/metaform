# Ca 52: Mớ file excel không có luật đọc

**Thời gian:** 29/09/2026 đến 02/10/2026

## Tình huống

Có một mớ file excel của doanh nghiệp. Không ai biết ô nào có nghĩa gì, vì luật đọc nằm trong ghi chú cá nhân của một người, hoặc chỉ có người nhớ.

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Tin 11235**, 29/09/2026 14:28

```text
ừ. tao mới nghĩ về việc là mình cần phải direct sản phẩm này như nào. tao có một ý tưởng là actually đây sẽ là phần mềm thư ký. tại vì, thằng thư ký trong phòng họp là thằng phải keep track of shits nhiều nhất. nếu mày CHỈ dựa vào tài liêuj công việc, mày sẽ có thể kiểu face với một mớ excel mà xong sẽ bị dumbfounded bởi những gì mày nhìn, vì mày đéo hiểu mớ file excel đó nghĩa là sao? thì nhiều khi là nguyên tác đọc của mớ file đó, nguyên tắc ghi, nguyên tắc làm việc được ghi trên note cá nhân của một con mẹ nào ấy, hay là được nhớ ở đâu đấy. À, thực ra có một cái khác nữa. đó là hệ thống này vì có thể mô tả và quản lý được shape của ý tưởng, mày có thể dùng nó để spot ra các điểm còn thiếu của thông tin. túc là nhìn một mớ excel mà chưa rõ luật đọc, thì vì luật đọc chưa được ghi vào, nên là ô nào có ý nghĩa gì mày cũng chưa hiểu được, nhưng do V (ngôn ngữ lõi) có khả năng mô tả những ý tưởng kiểu như "ô nào có ý nghĩa gì" một cách formally, thì mày có thể từ đó nhận ra là "chưa có điều gì khẳng định là ô nào có ý nghĩa gì". hiểu ko
```

**Tin 11236**, 29/09/2026 14:31

```text
formally speaking, "ô nào có ý nghĩa gì" chính là một cái hàm interpret. hệ thống có thể nhận ra sự thiếu của thông tin trong tài liệu để specify cái hàm interpretation đó. nếu mà mặc định một mô hình đòi hỏi phải có interpretation là mô hình của hệ thống mà mình sẽ áp cho doanh nghiệp, thì hệ thống có thể query là oke, hàm interpretation đâu trong mớ V (formalized), và dựa vào đoạn nào của tài liệu để mà mày dựng cái interpretation này (cái này lại là chuyện LLM)
```

**Tin 11270**, 02/10/2026 21:38

```text
một llm thì có thể được trained để nhận ra khi nào một cột thiếu diễn giải. một ngôn ngữ lập trình thì sẽ được built in khả năng nhận ra sự thiếu diễn giải. đương nhiên, mình vẫn cần llm anchor từ cột xuống tầng ngôn ngữ lập trình. đương nhiên, mình có thể post training cho một mô hình hiểu việc là nó phải làm gì. tuy nhiên, chẳng hạn mọi thứ sẽ go rather tricky khi mà ko phải là ko có luật diễn giải, mà là luật diễn giải nằm ở nhiều chỗ khác nhau, mâu thuẫn. mâu thuẫn còn được, nhưng mà lam fsao để đảm bảo là toàn bộ những gì trong tài liệu là sẽ được llm cover? nhỡ llm cover thiếu thông tin thì sao?
```

## Các điểm thay đổi

- Tin 11236 gọi "ô nào có nghĩa gì" là một hàm diễn giải. 
- Tin 11270 thêm trường hợp khó hơn: luật diễn giải có, nhưng nằm ở nhiều chỗ và mâu thuẫn nhau.

## Kết cục

Hệ thống nói được ý "ô nào có nghĩa gì", nên nhận ra được "chưa có gì khẳng định ô nào có nghĩa gì". Còn mở: làm sao bảo đảm LLM đọc đủ mọi thứ trong tài liệu.

## Nguồn

- Phiên `74bd1c1b-3a8a-4033-b6ce-852e430bf9b1`, thư mục `~/dev/projects/logic/vproof`, 29/09/2026 đến 02/10/2026. Claude Code, `~/.claude/history.jsonl`, chỉ còn lời bạn gõ, không còn câu trả lời của Claude.
