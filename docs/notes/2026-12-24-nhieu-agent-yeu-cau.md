# 24/12/2026: Nhiều agent cùng làm việc trên ontology, xác định yêu cầu

**Trạng thái:** chủ dự án đã chốt cách làm dưới đây. Yêu cầu thì chưa viết, và chưa có thiết kế hay code nào.

## Câu hỏi

Làm thế nào để hệ thống hỗ trợ được nhiều agent cùng làm việc trên ontology mà không dẫm vào chân nhau?

## Bước đầu tiên: xác định yêu cầu

Nói rõ vấn đề là gì, trước khi bàn giải pháp. Cần trả lời được ba câu:

1. **Các agent cùng làm những việc gì trên ontology?** Lấy tình huống sử dụng thật, không phải ví dụ Claude tự bịa.
2. **"Dẫm chân nhau" cụ thể là chuyện gì xảy ra?** Trong từng tình huống, kết quả nào bị coi là hỏng.
3. **Khi đó hệ thống phải cho ra kết quả gì?** Có câu này thì về sau mới kiểm được thiết kế đúng hay sai.

## Kết quả của bước này

Một danh sách tình huống. Mỗi tình huống gồm: ai làm gì, chuyện gì xảy ra, kết quả phải có.

Sau đó mới tới thiết kế, rồi code, rồi test theo đúng danh sách đó.
