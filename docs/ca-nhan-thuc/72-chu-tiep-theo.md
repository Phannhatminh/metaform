# Ca 72: Một câu chữ đi qua mô hình ngôn ngữ thành chữ tiếp theo

**Thời gian:** 07/09/2026

## Tình huống

Đưa vào một mớ chữ, nhận ra chữ tiếp theo. Bạn tự dựng lại từng bước tính ở giữa để viết tay chương trình.

## Các bước nhận thức được hệ thống mô tả cho tình huống đó

**Phiên 05f343c3, tin 18**, 07/09/2026 16:41

```text
inference engine, nghĩ một cách ngây thơ thì chính là nó nhận vào input là một mớ chữ nghĩa của con người, xong out ra mớ ngôn ngữ đó tiếp. đầu tiên, nó cần phải tokenize mớ input của con người thành các token. (token chính là cái id để nó sau nhìn vào lookup table để thấy được cái embedding cho cái token đó, đúng chứ). xong nó sẽ phải chạy một mớ tính toán, xử lý dữ liệu trên cái embedding của những token nó nhận vào đó, để rồi out ra một cái phân bố xác suất của the next token. xong theo một cơ chế chọn the next token dựa theo phân bố xác suất đó, thì nó sẽ out ra the next token. chưa hết. nhưng tạm htoiwf thế này đã
```

**Phiên 05f343c3, tin 22**, 07/09/2026 17:48

```text
ờ thôi được rồi. tức là mớ tính toán đó thì nó cần tính attention, ở đây thì sẽ dùng tối ưu là GQA, oke. rồi tính MLP. cái đó thì tao biết. tao hỏi chính xác thao tác tính toán cơ. chưa cần đi vào sâu vào attention là tính thế nào, hay là MLP tính thế nào. nhưng mà, bước đầu tiên của mớ pile of computation đó là gì
```

**Phiên 05f343c3, tin 25**, 07/09/2026 17:53

```text
thôi được rồi. tức là, ban đầu, thì các embedding vectors sau khi được lấy ra từ bảng tra cứu thì sẽ cần phải được RMSNorm?
```

**Phiên 05f343c3, tin 26**, 07/09/2026 17:54

```text
đưa vào dòng resudual là để nó bảo toàn được ngữ nghĩa của cả các layer nông trong quá trình tính toán, đúng ko
```

**Phiên 05f343c3, tin 47**, 07/09/2026 18:42

```text
ừ, như vậy tao hiểu là một token vốn là có một embedding, thì cắt nó ra thành 16 cái head, với mỗi head có dim là 128? thế à? và mỗi head thì là luôn 128 thằng kề nhau, cứ chia vậy là được à
```

**Phiên 05f343c3, tin 50**, 07/09/2026 18:44

```text
cả Q, K, V đều bị tách thành các attention head. nhưng mà tại sao? để làm gì? nó ảnh hưởng thế nào đến tính toán
```

**Phiên 05f343c3, tin 51**, 07/09/2026 18:45

```text
ko phải ảnh hưởngt ehes nào đến tốc dộ tính toán, mà là nó làm cho đồ thị tính toán thay đổi những gì
```

**Phiên 05f343c3, tin 68**, 07/09/2026 19:27

```text
nhưng thế thì khác gì là làm cái rụp một phát cho tất cả các thằng? vẫn thế mà, ở bước này?
```

**Phiên 05f343c3, tin 72**, 07/09/2026 19:34

```text
tưucs là mỗi head tính attention riêng. huh? đã có thằng nào kiểu thí nghiệm để đo việc ít head hơn, nhiều head hơn, thì chuyện gì xảy ra hưa? nếu chỉ có 1 head thì sao
```

**Phiên 05f343c3, tin 74**, 07/09/2026 19:38

```text
oke, và head ko làm giảm độ sâu của việc tính các quan hệ phức tạp giữa các token. nó chỉ là, sao nhỉ? nó làm được gì, nói theo lý thuyết thông tin đi
```

**Phiên 05f343c3, tin 78**, 07/09/2026 19:44

```text
oke. việc hiểu sơ qua toàn bộ như vậy đã. nhw này tức là, hiển nhiên, là, để pile of tính toán này even make sense, mày phải load được các tensor ở trong file .safetensors vào trong các phép tính này, đúng ko? cách ngây thơ nhất là cần thì nhảy vào đọc, xong decode ra, xong rồi tính. đúng ko
```

**Phiên 05f343c3, tin 79**, 07/09/2026 19:45

```text
vậy thì thực ra, load file tensor đó lên, tức là phải giải mã, chứ ko phải in ra cả cái file vào trong memory. chả để làm gì.
```

**Phiên 05f343c3, tin 80**, 07/09/2026 19:46

```text
vậy thì chiến lược là gì? thường thì làm thế nào? giải mã xong dể hết ở trong ram? hay là sao
```

**Phiên 05f343c3, tin 82**, 07/09/2026 19:49

```text
ê, nhưng nãy mày nói là khi cần tính mới giải nén ra thì chậm vãi. thế soa llama.cpp làm được thế
```

## Các điểm thay đổi

- Tin 18: tách từ, tra embedding, tính, ra phân bố xác suất, chọn từ tiếp theo.
- Tin 22: hỏi bước đầu tiên của mớ tính toán.
- Tin 47 đến 74: vì sao phải tách head, tách thì đồ thị tính toán đổi gì.
- Tin 78 đến 82: khi nào nạp và giải mã trọng số.

## Kết cục

Dựng được chuỗi bước tổng quát, rồi đi vào từng bước bằng câu hỏi "để làm gì" và "đổi gì".

## Nguồn

- Phiên `05f343c3-3e4f-497c-9e90-da157562587e`, thư mục `~/dev/active/experiments/llm_play/qwen3-0.6B-baby_inference`. Claude Code, chỉ còn lời bạn gõ.

Ngoài Metaform.
