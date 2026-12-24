# Ca 30: Số tiền tôi kiếm được trong một năm, và phép tính 6969 − 9821

**Thời gian:** 14/08/2026

## Tình huống

Có một biến là số tiền kiếm được trong một năm. Có lúc chứng minh cần tính 6969 − 9821.

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Tin 8340**, 14/08/2026 10:52

```text
how would this model a reasoning flow like I have like a variable for like, the amount I earn in a year, and yeah, like that. Yeah I know the engine SHOULD be able to support that
```

**Tin 8341**, 14/08/2026 10:55

```text
but, I want this programing language, although mainly support 76832, or any other numbers as abstract ideas, also have a support for fast computations on them, you know?
```

**Tin 8342**, 14/08/2026 10:57

```text
what do you suggest
```

**Tin 8343**, 14/08/2026 10:58

```text
do as Lean does for this
```

**Tin 8344**, 14/08/2026 11:02

```text
so say, if in the proof, you need to compute like 6969-9821, you will not do it through the axioms, you run it through an arithmetic core, and then, have a numeric result, then forge a new object as the result of the whatever evaluation.
```

**Tin 8345**, 14/08/2026 11:03

```text
I agree. that's even better.
```

**Tin 8346**, 14/08/2026 11:07

```text
yeah, present me here several flows of reasoning that include numerical computation, variables for ammount,...
```

**Tin 8347**, 14/08/2026 11:12

```text
document those. also, how would we support computation for irrationals.we have to support both symbolic understanding AND approximation. Well in fact, we can encode the idea of a number and its apporx INTO our framework
```

## Các điểm thay đổi

- Tin 8343 đi theo cách của Lean. 
- Ở tin 8345 bạn nhận một phương án Claude đưa ra; nội dung phương án đó không còn trong dữ liệu.

## Kết cục

Phép tính số không đi qua tiên đề mà chạy qua một lõi số học, rồi tạo một đối tượng mới cho kết quả. Với số vô tỉ thì cần cả cách hiểu ký hiệu lẫn giá trị xấp xỉ, và quan hệ giữa một số với xấp xỉ của nó cũng ghi được vào hệ thống.

## Nguồn

- Phiên `bba586f3-2eb4-4f45-999a-2d55b202578e`, thư mục `~/dev/projects/logic`, 14/08/2026. Claude Code, `~/.claude/history.jsonl`, chỉ còn lời bạn gõ, không còn câu trả lời của Claude.
