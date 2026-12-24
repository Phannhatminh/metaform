# Ca 110: Đọc chục bản vẽ của một công trình và dựng dần một mô hình

**Thời gian:** 05/12/2026

## Tình huống

Một công trình nhỏ có khoảng chục bản vẽ: mặt bằng, mặt đứng, mặt cắt. Đọc từng bản, mỗi bản thêm thông tin và có thể mâu thuẫn với bản trước.

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Phiên f1d3ae43, tin 2**, 05/12/2026 01:43 (trích)

```text
3. Một công trình nhỏ có khoảng chục bản vẽ, gồm ba mặt bằng, vài mặt đứng, mặt nghiêng và vài mặt cắt.
4. Bố bạn đề xuất coi mỗi bản vẽ là một composite. Khung tên xung quanh cho ra một nhóm thông tin. Bản vẽ cho phép xác định tỷ lệ, kích thước và hướng Bắc Nam.
5. Một bản vẽ thường có nhiều view, chẳng hạn một mặt bằng, một mặt đứng và một mặt cắt, và mỗi view là một cụm thông tin riêng.
6. Bản vẽ luôn có annotation, callout và legend để diễn giải ký hiệu. Những thứ quá phổ biến thì người ta không ghi chú, còn những thứ cần nhấn mạnh như loại ổ cắm hay loại dây cáp thì được diễn giải.
7. Các cấu kiện có hệ thống tọa độ và có relation với các cấu kiện khác. Khi bố bạn yêu cầu model sinh ra toàn bộ những thứ này, model sinh ra sai và thiếu.

Ý cốt lõi: tất cả là chuyện edit một model

8. Khi đọc từ bản vẽ thứ nhất sang bản vẽ thứ hai, thứ ba, thứ tư, hệ thống phải xây dần một model chứa toàn bộ kiến thức đã đọc được.
9. Ở mỗi bước, hệ thống phải validate thông tin mới với model đó, edit thêm vào model và detect conflict. Bố bạn tóm lại rằng tất cả là chuyện edit một cái model.

Cách làm ngây thơ và cái giá của nó

10. Cách làm ngây thơ là đẩy đề lên rồi loop về để phân tích, loop kiểu gì cũng được. Cách này đạt khoảng 12 điểm cho bài quantity takeoff.
11. Nhiều bài bị 0 điểm vì model sinh ra thứ quá phức tạp rồi không chạy được, ví dụ bắt LLM viết code từ công thức để tính, sau đó phải chạy, validate và kiểm tra lại code đó.
12. Có bài chạy mất 5 đô mà vẫn 0 điểm vì vượt budget quota. Có bài hit hàng trăm lần vẫn không ra.
```

**Phiên f1d3ae43, tin 3**, 05/12/2026 01:54

```text
Model mục tiêu là Gemini 4 Neon - hoặc Opus 5.5, chỉnh lại. Đúng, bố tao vừa đưa thêm insight. tức là cái economics của việc tham gia cuộc thi này là ko make sense. một lần chạy full run bố tao ước lượng là 90 đô. thế cứ mỗi cú test harness là 90 đô thì vãi cả cứt. Mình phải thiết kế cách thức tổ chức công việc để cân đối cái economics này nữa. thì đề xuất cho tao workflow incorporate với yếu tố này nữa. trình bày cho tao cái plan
```

**Phiên f1d3ae43, tin 5**, 05/12/2026 02:12

```text
1. Lõi là task model, dùng làm nguồn sự thật duy nhất. Task model gồm deliverable, các đại lượng (giá trị, đơn vị, nguồn, độ tin cậy), constraint, objective, conflict và các câu hỏi còn mở. Mỗi tài liệu đọc vào được validate với task model, rồi được edit vào và kiểm tra conflict. Đây là ý "tất cả là edit một model" của bố bạn, và cũng chính là chỗ Metaform được đo. - tao nghĩ sẽ cần phải để LLM dựng mô hình kiến thức đồng thời luôn trong lúc process kiến thức từ nguồn tỏng đề bài luôn. kiểu nó như là vừa đọc tài liệu vùa xây dựng ra mô hình kiến thức. - yeah, à, kiến trúc bố tao đề xuất thì là tham khảo thôi, đừng bị ảnh hưởng bởi bởi nó lên đến quyết định cho ontology design của mình.
```

**Phiên f1d3ae43, tin 8**, 05/12/2026 02:18

```text
tao nghĩ là cứ thế mô hình vào metaform bình thường thôi. Theo nguồn này thì đây là mô hình của thực thể A, theo nguồn này thì thực thể A được mô hình thế này, ơ có mâu thuẫn à? Nhưng ở đây là ko bị trực tiếp mâu thuẫn, mà mình tổ chức cái knowledge về cả cái công việc, thì hơn là cứ ghi xong kiểm.
```

**Phiên f1d3ae43, tin 11**, 05/12/2026 02:32

```text
Ontology do mình thiết kế cố định từ đầu, hay LLM được tự mở rộng khi gặp khái niệm chưa có. - mình thiết kế khung ontology. fundamental concepts, và có thể là triển khai các engineering concepts đến một mức độ căn bản.Người đọc output cùng bạn. Đã quyết là cần một người, nhưng chưa chốt ai. Các ứng viên là Tú (đã đồng ý), Tùng (cần vẽ viễn cảnh để kéo vào) và Huy (chưa ngỏ lời). Vai của từng người cũng chưa có.- Huy oke. câu 6 tự tìm đi,và tạm thời duyệt các đề xuất của mày. Chốt vào tài liệu đi
```

## Các điểm thay đổi

- Tin 2: mỗi bản vẽ thêm vào một mô hình chung; kiểm, sửa, phát hiện mâu thuẫn. Đây là ý của bố bạn, do Claude chốt lại và bạn dán vào.
- Tin 5: bạn chọn vừa đọc vừa dựng mô hình kiến thức; ý của bố là để tham khảo.
- Tin 8: ghi theo từng nguồn, thay vì ghi xong mới kiểm.
- Tin 11: khung khái niệm do mình thiết kế.

## Kết cục

Tin 5 và 8 thuộc phần đã có ở ca 64; chép lại để đủ mạch.

## Nguồn

- Phiên `f1d3ae43-4b8a-4a1a-8467-da1a5bcc9605`, thư mục `~/dev/active/ple-competition`. app Claude, bản ghi đầy đủ.

Tin 2 chỉ trích các ý 3 đến 12. Phần còn lại là chuyện riêng, không chép.
