# Ca 11: Có "A hoặc B" thì ghi cái gì

**Thời gian:** 20/03/2026

## Tình huống

Hệ thống nhận được "A hoặc B". Tính giá trị của phép hoặc thì dễ. Câu hỏi là ghi sự thật "A hoặc B" xuống thế nào khi chưa biết cái nào đúng.

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Tin 2367**, 20/03/2026 23:07

```text
or, I thought it should be a piece of cake? So I think of it like, an AST, a node OR that has 2 subtrees. OR is just like you evaluate the fact of those 2 subtrees and put an OR to it, right, so that for evaluation. OHHH, I see what you mean. The evaluation of OR is easy, but you are asking about how to materialize the OR fact, right?
```

**Tin 2368**, 20/03/2026 23:23

```text
so the output of materialization of OR, is simply the obligation. It make sure either one must be true. That means it is another -> obligation right: A or B means (not A) -> B. or even simpler: not ((not A) and (not B)), essentially, it creates an obligation, so that if the engine evaluate to some state that has notA and notB, then by firing the obligation, the system goes to the contradiction, so it must be the case that the pre-condition is false. Of course, the system only write down the fact that the precondition is false, if the proof order it to write so (if the proof is parsed to that command), not that the system will automatically rewire the precondition, you understand?
```

## Các điểm thay đổi

- Trong tin 2367 bạn coi đây là việc tính giá trị, rồi nhận ra câu hỏi là cách ghi sự thật đó xuống.

## Kết cục

"A hoặc B" là một nghĩa vụ: không thể vừa không A vừa không B. Gặp trạng thái có cả hai thì ra mâu thuẫn, vậy tiền đề sai. Hệ thống chỉ ghi tiền đề sai khi chứng minh ra lệnh ghi.

## Nguồn

- Phiên `251f0ef6-9b3e-4d18-aa34-99b0c0bb0454`, thư mục `~/dev/active/logic/logic_execution_engine`, 20/03/2026. Claude Code, `~/.claude/history.jsonl`, chỉ còn lời bạn gõ, không còn câu trả lời của Claude.
