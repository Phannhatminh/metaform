# Ca 64: Hai nguồn mô hình hoá thực thể A khác nhau

**Thời gian:** 05/12/2026

## Tình huống

Đọc nhiều tài liệu cho một đề bài. Nguồn này mô tả thực thể A thế này, nguồn kia mô tả A thế kia. Có mâu thuẫn không?

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

<details><summary>Câu Claude ngay trước tin 139</summary>

```text
# Kế hoạch dự án PLE (bản để review, ngày 5/12/2026)

Trong bản này, mỗi mục được gắn một trong hai nhãn. **[Đã quyết]** là những gì bạn đã chốt, lấy từ `docs/decisions.md`. **[Đề xuất]** là đề xuất của mình và chưa có hiệu lực cho tới khi bạn duyệt.

---

## 1. Mục tiêu
- **[Đã quyết]** Dùng cuộc thi để đo Metaform/Tables so với các cách tiếp cận khác. Ontology và base knowledge trong harness gần như quyết định kết quả.
- **[Đã quyết]** Nộp bài trước deadline **5/1/2027 23:59 UTC** (17:59 giờ Chicago). Nộp một bản an toàn vào khoảng 1/1, sau đó tiếp tục cải tiến đến deadline.
- **[Đề xuất]** Mục tiêu đo được:
  - Vào top 100 ở Stage 1 (điểm Writeup).
  - Ở Stage 2, nằm trên Pareto frontier điểm–chi phí với điểm trung bình từ 0,138 trở lên.
  - Có số liệu cho thấy task model làm tăng điểm và giảm chi phí so với cùng một model chạy không có task model.

## 2. Ràng buộc nền
- **Bài nộp:** gồm một Writeup tối đa 2.000 chữ kèm 3 hình (sơ đồ kiến trúc, đồ thị điểm theo chi phí, failure breakdown trên 29 đề dev), và một commit GitHub public chứa `submission.yaml`, `serve.py`, `harness.py`, `LICENSE` và `artifacts/` của 29 đề dev.
- **Chấm Stage 1:** failure analysis 25, engineering reasoning 25, cross-model 15, efficiency 20, clarity 15.
- **Chấm Stage 2:** 3 lượt chạy trên 56 đề ẩn. Giải thưởng chỉ xét các hệ thống nằm trên Pareto frontier, nên chi phí trực tiếp là một phần của điểm.
- **Môi trường harness:** 2 CPU, 4 GB RAM, khoảng 2 GB vùng ghi được, chỉ gọi được model đã khai báo.
- **[Đã quyết]** Model mục tiêu là Gemini 4 Neon hoặc Claude Opus 5.5, và harness test với cả hai.
- **[Đã quyết]** Multi-agent chỉ chạy trên một model. Harness quyết định tài nguyên; model chỉ quyết định nội dung.
- **Economics:** bố bạn ước tính khoảng 3 đô một đề, tức khoảng 90 đô một full run. Các harness công khai đang tốn 10 đến 18 đô một đề, tức 300 đến 520 đô một full run. Vì vậy test bằng full run là không thể.

## 3. Nguyên tắc làm việc
- **[Đã quyết, theo bạn và bố bạn]** Làm cho một đề chạy tốt trước rồi mới sang đề tiếp theo. Đi từng bước, mỗi lần chỉ thử một ít trên hạ tầng đang có.
- **[Đề xuất]** Full run chỉ dùng để nộp bài, không bao giờ dùng để test.
- **[Đề xuất]** Mọi việc không cần gọi model của harness đều làm bằng subscription (Claude Code): khảo sát đề, đọc corpus, viết domain knowledge, phân tích lỗi. API chỉ dùng cho những lần harness chạy thật.
- **[Đề xuất]** Không có lần chạy nào tốn tiền mà không được ghi lại. Mỗi lần chạy đều ghi chi phí, điểm và đã thay đổi gì.

## 4. Kiến trúc harness [Đề xuất]
1. **Lõi là task model**, dùng làm nguồn sự thật duy nhất. Task model gồm deliverable, các đại lượng (giá trị, đơn vị, nguồn, độ tin cậy), constraint, objective, conflict và các câu hỏi còn mở. Mỗi tài liệu đọc vào được validate với task model, rồi được edit vào và kiểm tra conflict. Đây là ý "tất cả là edit một model" của bố bạn, và cũng chính là chỗ Metaform được đo.
2. **Đọc input:** chuyển trước các định dạng PDF, XLSX, DOCX, DXF, IFC; crop và zoom bản vẽ; tách mỗi bản vẽ theo khung tên, từng view và legend, như bố bạn mô tả; những giá trị quan trọng thì đọc hai lần độc lập.
3. **Dựng ngược từ đề bài:** tách mỗi mệnh đề trong đề thành requirement. Spec của deliverable quyết định cần những đại lượng nào. Trước khi giải, kiểm tra mọi mệnh đề đều đã được map vào task model.
4. **Giải:** model formulate bài toán, còn solver và code tính toán. Không bắt LLM tự viết những đoạn code phức tạp từ công thức; đây là nguyên nhân bố bạn thấy nhiều đề bị 0 điểm.
5. **Kiểm tra mà không có feedback từ grader:** kiểm tra thứ nguyên, độ lớn, hình học; chạy một lượt đóng vai "người ra đề" để soi các nhóm constraint; đọc lại file deliverable sau khi tạo.
6. **Viết cho judge:** trả lời đủ mọi câu hỏi; các con số quan trọng phải kèm nguồn; đúng định dạng.
7. **Điều khiển tài nguyên (deterministic):** mỗi task có budget token và thời gian; harness tự wrap-up và luôn giao deliverable cùng `done` trước khi chạm trần; giữ prefix ổn định để tận dụng prompt cache (input được cache rẻ hơn 20 lần).
8. **Ổn định:** retry, resume khi kết nối bị ngắt, giữ thinking blocks và thought signatures qua các lượt (kỹ thuật của Hermes mà bạn đánh giá là tốt), không bao giờ gửi tham số gây lỗi HTTP 400.

## 5. Workflow phát triển và economics [Đề xuất]

### Kim tự tháp test
Mỗi thay đổi đi từ tầng rẻ lên tầng đắt.

| Tầng | Nội dung | Chi phí ước lượng |
|---|---|---|
| T0 | Plumbing, chạy với mock model hoặc replay response đã ghi | 0 đô |
| T1 | Từng component, ví dụ đọc một bản vẽ thành task model rồi so với giá trị grader kiểm | Vài cent |
| T2 | Một đề end to end, có trần chi phí cứng | 3 đến 5 đô |
| T3 | Panel 4 đến 6 đề đại diện | 15 đến 30 đô |
| T4 | Full 29 đề, chạy 1 đến 2 lần trong cả dự án | Từ 90 đô trở lên |

### Đòn bẩy chi phí (đã kiểm trong evaluator)
- Test plumbing bằng model rẻ (Gemma 4 26B, gpt-oss) qua `openai-compatible/`.
- `eval/run.py --artifacts` và `--regrade` chấm lại deliverable mà không chạy lại harness. Các thử nghiệm sửa lỗi kiểu counterfactual vì vậy gần như miễn phí.
- Khi phát triển, judge có thể thay bằng một endpoint rẻ hơn qua `JUDGE_BASE_URL`. Kết quả chỉ xấp xỉ judge thật nên chỉ dùng để sàng lọc.

### Sổ cái ngân sách
- Bạn đặt một trần tổng. Mỗi lần chạy từ T2 trở lên được ghi vào `docs/experiments.md`.
- Một lệnh duy nhất in ra số đã tiêu và số còn lại.
- Trước mỗi lần chạy T3 hoặc T4, mình báo ước tính để bạn duyệt.

**Ví dụ phân bổ nếu trần là 300 đô** (con số do bạn quyết):

| Hạng mục | Số tiền |
|---|---|
| Phase 0 | khoảng 10 đô |
| Phase 1 | khoảng 40 đô |
| Phase 2 | khoảng 120 đô |
| Full run để lock | khoảng 100 đô |
| Dự phòng | khoảng 30 đô |

### So sánh với harness khác
- **[Đã quyết]** Có chạy baseline và các harness công khai tốt nhất để so sánh.
- **[Đề xuất]** Vì harness công khai tốn 10 đến 18 đô mỗi đề, mình chỉ chạy chúng trên đề đầu tiên và trên panel T3, không chạy full. Số liệu trên leaderboard công khai dùng làm mốc tham chiếu.

## 6. Đánh giá và phân tích lỗi
- **[Đã quyết]** Mình trình bày bằng chứng một cách trung lập: check nào fail, trạng thái task model, provenance, chỗ một lần chạy rẽ khác với lần chạy tốt hơn, và giá trị counterfactual của mỗi lỗi. Bạn và đồng đội đọc câu chuyện bên dưới rồi quyết cách sửa. Giả thuyết nguyên nhân của mình được đưa riêng, có gắn nhãn, sau khi bạn đã đọc hoặc khi bạn yêu cầu.
- **[Đã quyết]** Bạn sẽ thiết kế workflow để mình mô tả kiến thức kỹ thuật.
- **[Đề xuất]** Sau mỗi vòng lặp có một report ngắn gồm: thay đổi gì, điểm tăng hay giảm bao nhiêu, chi phí, 3 lỗi đáng giá nhất kèm provenance, và một counterfactual.
- **[Đề xuất]** Bộ nhớ chung nằm trong repo: `experiments.md`, `failure-taxonomy.md` (bạn định nghĩa), và `domain/<discipline>.md`.

## 7. Lịch theo phase

### Phase 0, từ 5/12 đến khoảng 8/12: hạ tầng và hiểu bài toán (gần như không tốn tiền API)
- Sửa lỗi platform khi build verifier, để chấm được ở local.
- Đo chi phí judge trên một bài rubric.
- Thêm sổ cái ngân sách và trần chi phí vào client.
- Khảo sát 29 đề offline: loại bài, độ khó, input, cách chấm.
- Viết "câu chuyện bài toán" cho người thường đọc hiểu, như bố bạn yêu cầu. Câu chuyện này dùng luôn cho phần mở đầu của Writeup và để kéo người vào đội.
- **Xong khi:** chấm được một đề ở local, có bảng khảo sát, có câu chuyện bài toán, và bạn đã chọn đề đầu tiên cùng panel.

### Phase 1, từ khoảng 8/12 đến 15/12: skeleton và baseline trên một đề
- Protocol layer, client cho cả Neon và Opus, logging (trajectory, token, thời gian, chi phí), deliverable guard, và một lệnh duy nhất để chạy.
- Plumbing được test ở T0 và bằng model rẻ.
- Baseline T2 trên đề đầu tiên, mỗi model chạy 1 đến 2 lần.
- Dựng thước đo T1 cho task model của đề đó.
- **Xong khi:** có con số thật về điểm và chi phí mỗi đề. Trần ngân sách được điều chỉnh lại theo con số đó.

### Phase 2, từ khoảng 15/12 đến 29/12: làm tốt một đề rồi mở rộng
- Đưa task model (Metaform) vào harness. Mỗi thay đổi đi T0, rồi T1, rồi T2.
- Khi đề đầu tiên đã ổn thì chạy T3 trên panel, rồi mở rộng sang các loại bài khác.
- Chọn Neon hay Opus theo số liệu panel, đem điểm so với chi phí (Opus đắt hơn khoảng 33% mỗi token).
- Ablation: chạy có và không có task model trên cùng một model.
- **Xong khi:** trên panel, cấu hình tốt nhất có điểm và chi phí tốt hơn baseline.

### Lock, từ khoảng 29/12 đến 1/1
- Một full run T4 để tạo `artifacts/`, chạy `kit check` cho tới khi báo `ready to submit`, cắt Writeup xuống dưới 2.000 chữ, rồi nộp.
- Phần cross-model lấy từ panel chạy với cả hai model.

### Sau lock đến 5/1
- Chỉ chạy T1 đến T3. Chỉ chạy lại full khi có bước nhảy rõ ràng và ngân sách còn đủ. Mỗi lần nộp lại thì giữ commit SHA, `artifacts/` và các số trong Writeup khớp với nhau.

## 8. Writeup chạy song song
- **[Đã quyết]** Writeup được viết cùng lúc với việc build harness.
- **[Đề xuất]** Cả ba hình được sinh bằng script đọc log của các lần chạy.
  - Phase 0 và Phase 1: phần bài toán (lấy từ câu chuyện bài toán) và sơ đồ kiến trúc đầu tiên.
  - Phase 2: mỗi thay đổi được ghi thành một dòng ablation, kể cả các ý tưởng thất bại; đồ thị điểm theo chi phí được cập nhật sau mỗi lần chạy; dùng một đề làm ví dụ xuyên suốt cho phần engineering reasoning.
  - Phần efficiency (20 điểm) được kể bằng chính kim tự tháp test và sổ cái chi phí.

## 9. Đội
- **[Đã quyết]** Tạm thời làm một mình, vừa build vừa tuyển người. Cần ít nhất một người đọc output cùng bạn.
- **Tú** đã đồng ý, nhưng cũng lo chuyện tốn tiền giống bố bạn. Sổ cái và kim tự tháp test là câu trả lời trực tiếp cho nỗi lo đó.
- **Tùng:** việc còn lại là vẽ được viễn cảnh để kéo Tùng vào. Câu chuyện bài toán ở Phase 0 phục vụ việc này.
- **Huy:** hào hứng với giải thưởng, rảnh trong kỳ nghỉ đông, giỏi tự setup Linux server và đọc documentation kỹ. Bố bạn gợi ý gửi cho Huy tài liệu về cảm biến. **[Đề xuất]** Nếu Huy vào đội, một vai hợp với Huy là hạ tầng chạy thử (Docker, Colima, server). Vai cụ thể do bạn quyết.
- Một đội có tối đa 5 người. Người vào đội phải đăng ký Kaggle, chấp nhận luật và join team trước khi được xem dữ liệu đề hoặc code private.

## 10. Rủi ro
| Rủi ro | Cách xử lý (đề xuất) |
|---|---|
| Chi phí thật mỗi đề cao hơn nhiều so với 3 đô | Trần cứng trong harness; con số thật có ngay từ Phase 1 và ngân sách được chỉnh theo đó |
| Nhiễu khoảng 15 điểm giữa các lần chạy che mất cải tiến | Đo ở T1 trên task model thay vì nhìn điểm cuối |
| Ý "tạo artifacts bằng model rẻ" (thread 764151 còn mở, Stage 2 chạy lại live một phần) | Chưa dựa vào ý này |
| Máy 16 GB chạy được ít đề cùng lúc, một số đề cần khoảng 16,25 GB | Chạy tuần tự; cân nhắc máy hoặc server khác cho full run |
| Grader của `data-hall-mep-routing` có hai chỗ mâu thuẫn với bản vẽ | Không chọn đề này làm đề đầu tiên, hoặc chọn nhưng biết trước điều đó |
| Thiếu người đọc output | Ưu tiên kéo Tú hoặc Huy vào trước Phase 2 |

## 11. Cần bạn quyết
1. Trần ngân sách tổng.
2. Có duyệt kim tự tháp T0–T4 và nguyên tắc "full run chỉ để nộp bài" hay không.
3. Thứ tự trong Phase 0: sửa hạ tầng trước, hay khảo sát và viết câu chuyện bài toán trước.
4. Đề đầu tiên và panel T3: chọn sau khảo sát hay chọn ngay.
5. Vai của Huy nếu Huy vào đội.

Sau khi bạn review, mình sẽ ghi bản đã chỉnh vào `docs/plan.md`. Các mục bạn duyệt sẽ được thêm vào `docs/decisions.md`.
```

</details>

**Tin 139**, 05/12/2026 02:12

```text
1. Lõi là task model, dùng làm nguồn sự thật duy nhất. Task model gồm deliverable, các đại lượng (giá trị, đơn vị, nguồn, độ tin cậy), constraint, objective, conflict và các câu hỏi còn mở. Mỗi tài liệu đọc vào được validate với task model, rồi được edit vào và kiểm tra conflict. Đây là ý "tất cả là edit một model" của bố bạn, và cũng chính là chỗ Metaform được đo. - tao nghĩ sẽ cần phải để LLM dựng mô hình kiến thức đồng thời luôn trong lúc process kiến thức từ nguồn tỏng đề bài luôn. kiểu nó như là vừa đọc tài liệu vùa xây dựng ra mô hình kiến thức. - yeah, à, kiến trúc bố tao đề xuất thì là tham khảo thôi, đừng bị ảnh hưởng bởi bởi nó lên đến quyết định cho ontology design của mình.
```

<details><summary>Câu Claude ngay trước tin 141</summary>

```text
Mình so sánh dựa trên hai nguồn. Về Metaform/Tables, mình đọc `metaform/main/architecture.md` (vlg, ghi ngày 20/9) và Phần I của `tables-rooms/docs/DESIGN.md` cùng `PRODUCT.md`. Về ý của bố bạn, mình chỉ dùng `docs/father-notes-2026-12-04.md`. Mình chưa đọc mudop-core, nên nếu ý của bố bạn bắt nguồn từ đó thì phần so sánh dưới đây chưa bao quát hết.

## Ý của bố bạn (theo ghi chú)
1. **Một schema theo domain cho bản vẽ.** Mỗi bản vẽ là một composite gồm khung tên, tỷ lệ, kích thước, hướng Bắc, nhiều view, annotation, callout và legend. Cấu kiện có tọa độ và có quan hệ với nhau.
2. **Một quy trình.** Đọc lần lượt từng bản vẽ và xây dần một model của công trình. Ở mỗi bước, validate thông tin mới với model, edit vào model và phát hiện conflict. Bố bạn tóm lại là "tất cả là chuyện edit một model".

## Ý của Metaform/Tables
1. **Một ngôn ngữ (V) và một runtime (vlg), không gắn với domain nào.** Runtime là một kho có trạng thái gồm: các đối tượng; ma trận membership với hai cờ ∈ và ∉ độc lập, cờ chỉ bật mà không tắt, mỗi cờ mang lý do và dấu bước; kho mệnh đề; và nhật ký cho phép quay về một mốc cũ.
2. **Ontology không có sẵn.** Ngay cả set, hàm hay tuple cũng là lý thuyết viết bằng V và nạp vào. Ontology của một domain, ví dụ bản vẽ, là nội dung người dùng viết, không phải cơ chế.
3. **Cơ chế không nghĩ thay.** Runtime không tự suy ra, không đoán, không phán xét và không chặn một suy nghĩ chỉ vì nó sai. Runtime cung cấp dữ kiện, còn lý thuyết giữ quyền phán xét.
4. **Giá trị cốt lõi là audit.** Mọi kết luận truy được về rule, về claim và về đúng câu nguồn. Hệ biết được điều gì phụ thuộc vào điều gì, điều gì đã bị gạt ra, và suy luận nào đang đứng trên một điều đã bị gạt ra.
5. **Đưa nguồn vào hệ.** Pipeline đọc rule và fact từ tài liệu ra V, đối chiếu từng điểm với đoạn nguồn, rồi người dùng xác nhận câu được dịch ngược từ V.
6. **Khai thác hết sức của LLM.** Khi LLM sai, việc đầu tiên là hỏi nó thiếu gì để mở rộng hệ. Hệ chỉ siết lại ở những chỗ mà cái sai có thể lọt vào vùng chính xác mà không ai thấy.

## Khác nhau ở đâu
| Khía cạnh | Bố bạn | Metaform/Tables |
|---|---|---|
| Tầng | Domain: bản vẽ và cấu kiện công trình | Ngôn ngữ và runtime chung; domain là nội dung viết trên đó |
| "Model" là gì | Model của công trình (nội dung) | Kho đối tượng, fact kèm lý do, mệnh đề và nhật ký (nơi chứa nội dung và vết suy luận) |
| Ontology | Đề xuất sẵn một cấu trúc cụ thể | Không có sẵn; do mình thiết kế và viết bằng V |
| Validate và conflict | Là việc của hệ thống | Runtime không phán xét. Conflict biểu diễn được, ví dụ cả hai cờ ∈ và ∉ cùng bật ở một ô. Việc phát hiện conflict là luật trong lý thuyết |
| Suy luận | Ghi chú không nói tới | Mỗi bước suy luận được viết ra rõ ràng: áp luật, lấy nhân chứng, mỗi kết luận có lý do |
| Provenance, version, quay lại | Ghi chú không nói tới | Là trung tâm: lý do của từng cờ, nhật ký, "vì sao", cái gì bị gạt ra và kéo theo những gì |

## Giống nhau ở đâu
- Cả hai đều xây dần một model trong lúc đọc tài liệu và đối chiếu thông tin mới với những gì đã có. Ý bạn vừa nói, để LLM vừa đọc vừa dựng mô hình kiến thức, cũng nằm đúng trên đường này. Pipeline của Contour vốn đã là "đọc tài liệu ra V, đối chiếu với nguồn".

## Hệ quả cho PLE
Ý của bố bạn thực chất là một ứng viên cho **một lý thuyết domain**, tức là một ontology bản vẽ, mà trong Metaform sẽ được viết bằng V. Đây đúng là tầng bạn đã quyết là tự thiết kế và không để ý của bố bạn chi phối. Còn phần "edit model, validate, phát hiện conflict" thì Metaform đã có sẵn ở tầng cơ chế, và còn có thêm những thứ ý của bố bạn không có: lý do cho từng fact, nhật ký, quay lại trạng thái cũ, và truy vết về nguồn.

Có một chỗ mình chưa chắc. `DESIGN.md` ghi rằng các phần về backend và runtime trong đó chỉ là brainstorm, chưa phải quyết định (ghi chú ngày 20/10). Vì vậy mô tả runtime ở trên dựa trên `architecture.md` của vlg, và có thể không còn đúng với bản Metaform mà bạn định đưa vào harness.
```

</details>

**Tin 141**, 05/12/2026 02:16

```text
V là tên cũ. Metaform là viêt sbanwgf Metaform. V chính là Metaform, tên cũ thôi. còn "đồng thời kiểm tra xem thông tin mới có khớp với những gì đã có không, và ghi lại conflict" thì giải thích là đoạn này làm gì
```

<details><summary>Câu Claude ngay trước tin 142</summary>

```text
Mình đã ghi nhớ rằng V là tên cũ của Metaform. Từ giờ khi trích các tài liệu đó, mình sẽ gọi là Metaform.

## Đoạn "kiểm tra xem thông tin mới có khớp không, và ghi lại conflict" làm gì

Mỗi lần LLM đọc được một thông tin mới và định ghi nó vào mô hình, hệ làm hai việc.

**1. Đối chiếu.** Hệ xem thông tin mới có mâu thuẫn với những gì mô hình đã có hay không. Trong bài PLE có ba kiểu mâu thuẫn hay gặp:
- **Cùng một đại lượng nhưng hai nguồn cho hai giá trị.** Ví dụ một tờ bản vẽ ghi cao độ đáy máng cáp là 3000 mm, còn một tờ khác hoặc một bảng ghi 3200 mm.
- **Giá trị mới vi phạm một constraint đã có.** Ví dụ thật trong `data-hall-mep-routing`: 16 đầu sprinkler trên bản vẽ nằm ở cao độ +1890, trong khi quy định khoảng thông thủy là 2600 mm.
- **Không nhất quán với những gì đã suy ra được.** Ví dụ sai đơn vị (project dùng mm nhưng placement dùng mét), hoặc hình học không khớp (tổng các đoạn khác với kích thước tổng).

**2. Ghi conflict, chứ không ghi đè.** Khi có mâu thuẫn, hệ không xóa giá trị cũ để thay bằng giá trị mới, cũng không lặng lẽ chọn một bên. Cả hai claim được giữ lại, mỗi claim kèm nguồn của nó (tờ nào, chỗ nào), và một fact "conflict" được ghi vào mô hình, có lý do trỏ về cả hai nguồn.

## Ghi lại conflict để làm gì
- **Để giải quyết có căn cứ.** Harness hoặc LLM xử lý conflict theo luật: tài liệu nào là governing, bản revision nào mới hơn, hay cần đọc lại và zoom lại vào tờ bản vẽ. Nếu chưa giải quyết được thì conflict thành một câu hỏi còn mở, và câu hỏi đó được nói rõ trong deliverable.
- **Để biết cái gì bị ảnh hưởng.** Khi một bên của conflict bị gạt ra, hệ biết những kết luận hay con số nào đang dựa trên bên đó và cần tính lại.
- **Để phân tích lỗi sau mỗi lần chạy.** Bạn nhìn được hệ đã thấy mâu thuẫn nào, đã chọn bên nào, và vì sao. Lý do này quan trọng vì đề PLE cố tình cài các revision đã bị thay, các tài liệu gây nhiễu, và các chỗ lệch giữa các tờ. Cách làm "LLM đọc rồi nhớ trong context" bỏ qua những chỗ này mà không ai biết.

## Trong Metaform, đoạn này nằm ở đâu
- Runtime của Metaform không tự phán xét. Theo `architecture.md`, việc "kiểm tra" là **luật trong lý thuyết**, nghĩa là do mình viết. Ví dụ một luật kiểu: nếu một đại lượng có hai giá trị khác nhau thì suy ra một conflict.
- Khi luật đó được áp, runtime ghi kết luận kèm lý do trỏ về các fact đã dùng. Từ đó truy ngược được về hai đoạn nguồn.
- Runtime biểu diễn được mâu thuẫn ngay ở mức cơ chế: ở cùng một ô, cờ ∈ và cờ ∉ có thể cùng bật, và mỗi cờ giữ lý do riêng.
- Vì vậy, **thế nào thì tính là mâu thuẫn**, gồm cả ba kiểu ở trên hoặc thêm kiểu khác, do ontology và lý thuyết mình thiết kế quyết định. Đây không phải một cơ chế có sẵn. Ba kiểu mình liệt kê chỉ là đề xuất.
```

</details>

**Tin 142**, 05/12/2026 02:18

```text
tao nghĩ là cứ thế mô hình vào metaform bình thường thôi. Theo nguồn này thì đây là mô hình của thực thể A, theo nguồn này thì thực thể A được mô hình thế này, ơ có mâu thuẫn à? Nhưng ở đây là ko bị trực tiếp mâu thuẫn, mà mình tổ chức cái knowledge về cả cái công việc, thì hơn là cứ ghi xong kiểm.
```

## Các điểm thay đổi

- Tin 142 không theo cách "ghi xong rồi kiểm xung đột" mà bố bạn gợi ý và Claude trình bày.

## Kết cục

Không bị mâu thuẫn trực tiếp. Theo nguồn này thì A được mô hình thế này, theo nguồn kia thì thế kia, và tổ chức tri thức về cả công việc.

## Nguồn

- Phiên `f1d3ae43-4b8a-4a1a-8467-da1a5bcc9605`, thư mục `~/dev/active/ple-competition/ple`, 05/12/2026. App Claude hoặc Claude Code, còn bản ghi đầy đủ.
- Phiên `f1d3ae43-4b8a-4a1a-8467-da1a5bcc9605`, thư mục `~/dev/active/ple-competition`, 05/12/2026. App Claude hoặc Claude Code, còn bản ghi đầy đủ.

## Nhận xét của Claude

Thuộc cuộc thi PLE, có nói tới Metaform.
