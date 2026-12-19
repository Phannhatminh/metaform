# Kiến trúc hệ thống được duyệt (2026-12-17)

**Duyệt lúc:** 2026-12-17 00:04 CST, trong một phiên chat giữa chủ dự án và Claude.

Ghi chú này ghi lại sơ đồ kiến trúc mà chủ dự án đã duyệt. Sơ đồ dựa trên sáu tầng trong
[2026-12-03-de-xuat-to-chuc-he-thong.md](2026-12-03-de-xuat-to-chuc-he-thong.md), và thêm hai phần là
`TBLS.Inference` và API cho LLM. Ghi chú đó vẫn được giữ nguyên.

## 1. Sơ đồ

```
      LLM ──────────── viết ────────────► file nguồn .mfx / .mfs
       │                                   │
   API cho LLM                      TBLS.Compiler        TBLS.Persistence ── database
       └──────────────────┬────────────────┘                    │
                  TBLS.Inference                                │
                          └──────────────┬──────────────────────┘
                                   TBLS.Runtime
                                   TBLS.Entities
                                   TBLS.MetaModel
                                   TBLS.Core
```

Tầng trên được dùng tầng dưới. Tầng dưới không biết gì về tầng trên. Vì vậy Runtime không phụ thuộc vào
Compiler và Persistence.

## 2. Mỗi tầng gồm những gì

| Tầng | Gồm những gì | Tình trạng ngày 17/12 |
|---|---|---|
| `TBLS.Core` | Mã lỗi, nội dung lỗi, vị trí lỗi trong file nguồn | Đã có code và test |
| `TBLS.MetaModel` | Mã định danh entity và các kiểu entity | Mới có khung trống |
| `TBLS.Entities` | Kho tạo, giữ và tra entity, kèm chỉ mục | Mới có khung trống |
| `TBLS.Runtime` | Tập mệnh đề được phép áp dụng, log, và object gốc gói toàn bộ trạng thái | Chưa có |
| `TBLS.Inference` | Đọc mệnh đề, thế biến, kiểm tiền đề, áp luật | Chưa có |
| `TBLS.Persistence` | Interface lưu và tải, phần nối với database cụ thể | Chưa có |
| `TBLS.Compiler` | Đọc file nguồn và đưa kết quả vào hệ thống qua Inference | Chưa có |
| API cho LLM | Thêm, hỏi và kiểm tri thức | Chưa có |

## 3. Mỗi điểm đến từ đâu

- **Chủ dự án đưa ra:** LLM có hai đường vào hệ thống. LLM viết được file nguồn, và LLM cũng kết nối được vào
  API.
- **Claude đề xuất ngày 03/12, được duyệt cùng sơ đồ:** sáu tầng Core, MetaModel, Entities, Runtime,
  Persistence và Compiler.
- **Claude đề xuất ngày 17/12, được duyệt cùng sơ đồ:** tách việc suy luận thành tầng `TBLS.Inference` nằm
  ngay trên Runtime, và đặt API cho LLM ở trên cùng. Runtime chỉ giữ trạng thái. Inference đọc trạng thái,
  kiểm từng bước, rồi ghi kết quả vào. Cả hai đường vào đều đi qua Inference, nên tri thức vào bằng đường nào
  cũng được kiểm như nhau.

## 4. Thứ tự build

MetaModel, rồi Entities, rồi Runtime, rồi Inference. Sau đó mới tới Compiler, Persistence và API. Thứ tự này do
Claude đề xuất.

## 5. Những điểm sơ đồ này chưa quyết

- Ngoài không gian con (mục 6), có cần thêm cơ chế giả định nào khác bên trong một không gian hay không.
- Log ghi những gì.
- Loại database.
- Đuôi file nguồn là `.mfx` hay `.mfs`, và cú pháp của ngôn ngữ.
- Các thao tác cụ thể của API cho LLM.
- Các design pattern như Visitor và Repository. Chủ dự án tự chọn design pattern.

## 6. Không gian (duyệt lúc 00:26 CST ngày 2026-12-17)

Metaform có nhiều không gian, và tất cả đều nằm dưới một không gian gốc. Không gian được lồng nhiều tầng.

```
Không gian gốc
├── nền tảng: And, Or, SET, luật logic
├── entity đại diện cho từng không gian con
│
├── Công ty A
│   ├── bài toán duyệt đơn
│   │   ├── hướng thử 1
│   │   └── hướng thử 2
│   └── bài toán lương
└── Công ty B
```

**Chủ dự án đưa ra:** có nhiều không gian, và có một ontology gốc, tức là một không gian gốc.

**Claude đề xuất, được duyệt cùng lúc:**

- Không gian được lồng nhiều tầng. Một hướng thử của LLM là một không gian con.
- Mỗi không gian con có một entity đại diện cho nó, nên không gian không đứng ngoài ontology.
- Một không gian dùng được tri thức của các không gian bao ngoài nó. Nó không thấy các không gian nằm ngang
  hàng. Không gian bao ngoài biết các không gian con tồn tại, nhưng không tự dùng tri thức bên trong chúng.
- Entity ở không gian gốc là một ở mọi nơi. Entity thuộc không gian nào thì tính theo kiểu của nó (mục 9).
- Muốn so sánh hai không gian thì tạo một không gian mới `import` cả hai rồi suy luận trong đó. Hai không gian
  kia không bị ảnh hưởng.
- Mỗi không gian có log và lịch sử phiên bản riêng, và ghi nó đang dùng bản nào của không gian bao ngoài. Khi
  không gian bao ngoài đổi, không gian con không tự đổi theo.

**Hệ quả cho `TBLS.MetaModel`:** mã định danh entity gồm hai phần là không gian và số thứ tự trong không gian
đó. Mã không gian phải giữ nguyên khi lưu xuống database rồi tải lên lại.

## 7. Cách chia module (duyệt lúc 00:35, sửa lúc 02:20 CST ngày 2026-12-17)

Claude đề xuất mục này, chủ dự án duyệt. Việc chia tri thức ra nhiều file theo module là học từ Mudop, theo
hướng chủ dự án nêu ra. Việc xếp module theo không gian là phần Claude thêm vào. Bản duyệt lúc 00:35 viết rằng mỗi
file là một module. Chủ dự án hỏi lại hai điểm đó, và bản dưới đây thay thế: module độc lập với file, và một
module trải được trên nhiều file.

**Module** là một đơn vị tri thức trong hệ thống. Nó có tên, nằm ở một không gian, có danh sách `import`, và chứa
các mệnh đề. **File** chỉ là một cách viết module ra chữ. Hai khái niệm này tách nhau vì tri thức đi vào qua API
thì không có file, nhưng vẫn phải thuộc về một module để module khác `import` được.

Mỗi thư mục ứng với một không gian. Tên file và cú pháp dưới đây chỉ là ví dụ:

```
goc/                          ← không gian gốc
├── logic.mfx                    module logic
├── tap-hop.mfx                  module tap-hop
├── to-chuc.mfx                  module to-chuc: nhân viên, chức vụ, duyệt
│
├── cong-ty-a/                ← không gian con
│   ├── nhan-su.mfx              module nhan-su: ai giữ chức gì
│   ├── mua-hang.mfx             module mua-hang: luật duyệt đơn mua
│   ├── mua-hang-ngoai-le.mfx    module mua-hang: phần LLM thêm sau
│   │
│   └── don-07/               ← một bài toán
│       ├── du-kien.mfx          module du-kien: đơn 07 trị giá 60 triệu
│       ├── huong-thu-1/
│       │   └── suy-luan.mfx
│       └── huong-thu-2/
│           └── suy-luan.mfx
└── cong-ty-b/
    └── nhan-su.mfx
```

Quan hệ giữa module và file:

1. Đầu mỗi file ghi nó thuộc module nào. Một file chỉ thuộc một module.
2. Mọi file trong cùng thư mục không gian mà ghi cùng tên module thì hợp thành module đó.
3. Khi compile một module, compiler luôn quét cả thư mục của không gian và đọc tất cả file của module. Nếu đọc
   thiếu một file, hệ thống sẽ hiểu nhầm là các mệnh đề trong file đó đã bị xóa. Vì vậy xóa một file nghĩa là bỏ
   tri thức trong file đó.
4. Compiler gom hết khai báo của cả module trước, rồi mới đọc các mệnh đề, vì tên khai ở file này có thể được
   dùng ở file kia.
5. Module suy luận thì để trong một file, vì bước sau dựa vào bước trước nên thứ tự phải rõ.
6. Module viết qua API thì không có file. Khi cần thì nó được xuất ra thành file.
7. Mỗi module chỉ có một đường ghi. Module có file thì chỉ sửa bằng file. Module viết qua API thì chỉ sửa qua
   API. Nhờ vậy file và runtime không nói khác nhau.

Các luật chia module:

1. Mỗi module nằm ở đúng một không gian. Module chỉ `import` được từ không gian của nó hoặc từ các không gian
   bao ngoài. Ngoại lệ duy nhất là không gian được lập ra để so sánh các không gian khác (mục 6).
2. Tri thức dùng chung thì đặt ở không gian bao ngoài. Ví dụ, khái niệm "chức vụ" nằm ở gốc để công ty A và công
   ty B dùng cùng một khái niệm, còn ai giữ chức gì thì nằm ở không gian của từng công ty.
3. Những gì hay đổi cùng nhau thì để chung một module.
4. Không được `import` vòng. Nếu hai module cần lẫn nhau thì gộp chúng lại, hoặc tách phần chung ra module thứ ba.

Số phiên bản không ghi tay trong file. Log của từng không gian giữ nó. Khi LLM rút ra một luật đáng dùng lại,
luật đó được chuyển từ module suy luận sang module tri thức phù hợp.

## 8. Dependency (duyệt lúc 00:35 CST ngày 2026-12-17)

Claude đề xuất mục này, chủ dự án duyệt. Dependency có ba mức.

**Giữa các module: cần đọc module nào.** Danh sách `import` của module quyết định mức này. Muốn compile một module thì
lần theo các dòng `import` tới hết, rồi đọc từ module không phụ thuộc gì trở lên.

- Không gian quy định một module được phép `import` gì. Dòng `import` nói module thực sự dùng gì. Dùng một tên của
  module khác mà chưa `import` module đó thì compiler báo lỗi.
- Module cần gì thì `import` thẳng cái đó, kể cả khi một module khác mà nó dùng đã `import` rồi.

**Giữa các mệnh đề: kết luận dựa vào đâu.** Runtime tự ghi mức này mỗi khi áp luật. Mỗi mệnh đề trong tập được
phép áp dụng được ghi kèm **mọi** lý do khiến nó có mặt ở đó. Quyết định này đã có ở bản `rebuild`, và chủ dự án
giữ lại cho `self_rebuild`. Khi một mệnh đề đổi hoặc bị bỏ, các lý do dựa vào nó mất hiệu lực. Một kết luận không
còn lý do nào thì không được áp dụng nữa. Một kết luận còn ít nhất một lý do thì vẫn đứng.

**Giữa các không gian: đang dựa vào bản nào.** Mỗi không gian ghi nó đang dùng bản nào của không gian bao ngoài.
Chỉ khi không gian chuyển sang bản mới thì runtime mới kiểm lại những kết luận có dùng mệnh đề đã đổi.

Khi một file được sửa, mức thứ nhất cho biết những file nào có thể bị ảnh hưởng, mức thứ hai chỉ ra đúng những
kết luận bị ảnh hưởng, và mức thứ ba giữ cho thay đổi ở không gian bao ngoài không tự lan xuống.

## 9. Các kiểu entity (duyệt lúc 02:21 CST ngày 2026-12-17)

Claude đề xuất mục này, chủ dự án duyệt. Có ba kiểu entity:

| Kiểu | Là gì | Khi nào hai entity là một | Thuộc không gian nào |
|---|---|---|---|
| **Declared** | Thứ được khai báo, như `alice` | Mỗi lần khai báo là một entity mới | Nơi nó được khai báo |
| **Value** | Số, chuỗi, đúng hoặc sai | Giá trị bằng nhau | Luôn ở không gian gốc |
| **Tuple** | Dãy có thứ tự các entity, gồm cả mệnh đề và luật | Cùng thành phần, cùng thứ tự | Không gian sâu nhất trong số các thành phần của nó |

Tuple không tính theo nơi nó được tạo ra. Nếu tính như vậy thì hai công ty cùng viết một mệnh đề về những khái niệm
ở gốc sẽ tạo ra hai entity khác nhau, trái với luật cùng cấu trúc là cùng một entity.

Trường hợp đặc biệt là không gian được lập ra để so sánh hai không gian khác. Một Tuple ghép entity của hai không
gian đó thì thuộc về chính không gian so sánh.

Một mệnh đề thuộc về một không gian không có nghĩa là không gian đó khẳng định nó. Mỗi không gian có tập được phép
áp dụng riêng.
