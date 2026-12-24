# 24/12/2026: Cách xây requirement và xây test, học từ K và Mudop

Chủ dự án muốn học **cách** hai dự án này xây requirement và xây test. Ghi chú này không bàn requirement hay test của Metaform nên là gì.

Mục 1 và 2 là những gì đọc được. Mục 3 là phần Claude rút ra, tất cả là **(đề xuất)**.

**Nguồn đã đọc:**

| Dự án | Bản | Ngày |
|---|---|---|
| K ontology (repo `onto2`) | nhánh `kf-nhanh`, commit `153f98c`, mới nhất trên GitHub. Chứa cả `main` và `z3-full` | 18/12/2026 |
| Mudop (repo `Mudop`, bản đầy đủ) | nhánh mặc định, commit `ccb762f` | 24/03/2026 |
| Mudop, nhánh `consolidate-tests-requirements` | commit `1fc4c14`, có `docs/REQUIREMENTS.md`. File này không có ở nhánh mặc định | 19/01/2026 |

Mình đọc các tài liệu về requirement và test, cùng một số file test tiêu biểu; không đọc từng test, và không chạy bộ test nào. Các con số về kết quả chạy là do tài liệu của chính hai dự án ghi.

## 1. K: đặc tả đi trước, test chứng minh đặc tả

### Cách xây requirement

**Mỗi mục đặc tả có cùng một khuôn:**

| Phần | Nội dung |
|---|---|
| Hiện trạng | Hệ thống đang làm gì, sai ở đâu, tái hiện bằng ví dụ nào |
| Quy định | Các câu đánh số, nói hành vi phải có |
| Giới hạn được công bố | Những gì biết là không làm được, hoặc cố ý không làm |
| Ca kiểm thử | Bảng: mã, kịch bản, kết quả phải có |

Ca kiểm thử nằm ngay trong đặc tả, nên một quy định viết ra mà không kiểm được thì lộ ngay.

**Requirement đến từ bốn nguồn:**

1. Việc muốn làm thêm (C1–C9).
2. Lỗi đã tái hiện được (Q1–Q16). Đoạn mã tái hiện trở thành ca kiểm thử.
3. Chỗ đặc tả chưa nói rõ. Mỗi chỗ phải có phán quyết: thành quy định mới, gộp vào mục khác, hoặc giữ nguyên và công bố.
4. Test phát hiện hành vi mà không văn bản nào nói tới. Khi đó bổ sung đặc tả.

**Bất biến được tách riêng khỏi từng tính năng.** Sáu câu I1–I6 phải đúng sau *mọi* lệnh, ví dụ I2: "lệnh bị từ chối không ghi gì ngoài dòng từ
chối". Một bất biến bao được cả những tình huống không ai nghĩ ra để viết thành ca.

**Đặc tả luôn đúng với code hiện tại, và lịch sử không mất.** Khi làm khác bản đã chốt thì sửa ngay mục liên quan, rồi ghi một dòng ở cuối: bản
chốt nói gì, lõi làm gì, vì sao. Có thêm bảng "trước / sau" cho người dùng lõi, và mục "đã đo và không làm".

### Cách xây test

**Mã đi xuyên suốt.** Mục Q1 có ca Q1-1 trong đặc tả, và hàm test tên `test_Q1_1_...`. Đọc test là biết nó giữ quy định nào.

**Mỗi loại test trả lời một câu hỏi khác nhau:**

| Loại | Câu hỏi | Cách làm |
|---|---|---|
| Ca theo mục | Quy định này có đúng không? | Một hàm cho một dòng trong bảng ca |
| Ca chặn lùi | Bản sửa có chặn quá tay không? | Ca gần giống ca lỗi nhưng phải được nhận |
| Chuỗi lệnh ngẫu nhiên | Bất biến có đứng sau mọi lệnh không? | Sinh lệnh ngẫu nhiên, kiểm I1–I6 sau từng lệnh, hạt giống cố định |
| Văn bản sinh theo ngữ pháp | Đầu vào lạ có làm sập không? | Sinh văn bản hợp lệ, rồi đổi đúng một chỗ |
| Bản tham chiếu | Thuật toán có đúng không? | Viết lại thật ngắn, thật chậm, không chung dòng nào với bản thật, rồi so kết quả |
| Đột biến | **Bộ test có bắt được lỗi không?** | Cố ý làm hỏng code từng chỗ nhỏ, xem có test nào hỏng |
| Ổn định | Kết quả có phụ thuộc may rủi không? | Đổi hash seed, đảo thứ tự file, chạy riêng từng file |
| Rà độc lập | Người viết có tự tin nhầm không? | Người khác đọc đặc tả và code; mỗi phát hiện phải kèm đoạn tái hiện |

**Kỷ luật quanh test:**

- Test của một lỗi được viết trước khi sửa, và phải hỏng trên code cũ, hỏng đúng vì lỗi đó. Lần chạy này được ghi lại.
- Test cũ không được đổi, trừ khi có ghi lý do.
- Một đột biến còn sống chỉ có ba lối ra: viết test giết nó, bỏ đoạn code thừa mà nó chỉ ra, hoặc giải thích vì sao nó tương đương.
- Trước mỗi vòng, chốt sẵn một bảng cổng nghiệm thu, mỗi cổng kèm cách đo. Cuối vòng điền kết quả vào đúng bảng đó.

### Vì sao phải nhiều loại

- Đầu vòng R1, bộ test đạt 295/295 mà vẫn không bắt được các lỗi Q1–Q16.
- Ở vòng R2, mỗi cách tìm ra lỗi khác nhau: sinh theo ngữ pháp 3 lỗi, rà độc lập 10, xử lý đột biến 3.
- Mỗi vòng bắt đầu bằng việc hỏi vòng trước để hở chỗ nào. R2 mở đầu bằng ba chỗ hở của R1.

## 2. Mudop: danh mục, truy vết, khuôn mẫu

### Cách xây requirement

**Mỗi requirement có cùng một khuôn:** mã (`REQ-SYM-001`), một câu "hệ thống SHALL…", các tiêu chí nghiệm thu AC1, AC2…, và file test tương ứng.
Requirement gom theo từng phần của hệ thống, có phần riêng cho yêu cầu phi chức năng.

**Ma trận truy vết** nối mã requirement với file test. Đi được từ requirement sang test.

**Danh mục mã lỗi.** Mỗi điều hệ thống phải từ chối có một mã (`TEMP001`), và test mang luôn tên mã đó. Danh mục lỗi thành một danh sách requirement
đếm được.

**Ma trận tính năng × tầng** (`docs/language-feature-gaps.md`). Mỗi tính năng ngôn ngữ là một dòng, các cột là Parse, Compile, DDL, Runtime. Nhìn
vào thấy ngay tính năng nào parse được nhưng bị bỏ rơi ở tầng sau, ví dụ `context`: parse được, ba tầng còn lại không có.

**Kế hoạch sửa lỗi** (`docs/code-review-fix-plan-v2.md`) chia thành luồng việc độc lập. Mỗi luồng có mức độ nặng và một câu nghiệm thu.

### Cách xây test

- **Khuôn viết test** (`TEST_TEMPLATE.md`): vị trí file, tên theo `TínhNăng_TìnhHuống_KếtQuả`, dùng fixture nào, lỗi hay mắc, checklist trước khi commit.
- **Tiêu chí chọn test làm trước** (`FIRST_10_TESTS.md`): cốt lõi, bắt được nhiều lỗi, đại diện nhiều vùng, độc lập, nhanh. Kèm đồ thị test nào
  dựa trên test nào.
- **Môi trường dựng sẵn.** Fixture lo database, đăng nhập, tenant. Test chỉ còn phần nó muốn kiểm.
- **Test có vòng đời.** Test tính năng mới ở một project riêng, ổn định rồi mới chuyển sang bộ chính.
- **Chia theo tầng chạy.** Unit chạy nhanh; test cần database hay cả hệ thống được đánh dấu để lọc.

### Những chỗ cần để ý khi học theo

- **Requirement được rút ngược từ test.** `REQUIREMENTS.md` ghi rõ nó được lập từ 917 test có sẵn. Làm vậy thì có danh mục rất nhanh, nhưng requirement nào
  chưa có test thì không hiện ra, và mọi dòng đương nhiên là PASS.
- **Truy vết dừng ở mức file.** Mã `REQ-…` không xuất hiện trong code test, và có dòng ghi độ phủ bằng "445 lines". Nhìn ma trận không biết từng AC đã có test
  chưa.
- **Có chỗ test kiểm bản giả thay vì bản thật.** `PluginManagerStateMachineTests` kiểm thứ tự hook và ghi trạng thái, nhưng trên
  `InMemoryPluginManager` và `TrackingPluginManager` viết riêng cho test. Chú thích trong test nói bản thật gọi hook theo thứ tự khác bản giả. Mình không
  thấy test nào tạo trực tiếp `PluginManager` thật.

## 3. Framework rút ra (đề xuất)

Lấy từ K vòng lặp và cách kiểm chính bộ test. Lấy từ Mudop danh mục, ma trận và khuôn mẫu.

### Xây requirement

1. **Tìm nguồn.** Việc muốn làm, lỗi tái hiện được, chỗ đặc tả im lặng, hành vi mà test phát hiện.
2. **Phân loại câu.** Hành vi của một thao tác, bất biến đúng sau mọi thao tác, điều phải từ chối (có mã lỗi), hay giới hạn công bố. Mỗi loại dẫn tới
   một cách test khác nhau.
3. **Viết theo khuôn.** Mã, hiện trạng, quy định đánh số, giới hạn, bảng ca. Quy định nào không viết được ca thì viết lại quy định.
4. **Phán quyết chỗ mơ hồ.** Không để người viết code tự chọn mà không ghi lại.
5. **Tìm ô trống.** Dùng ma trận tính năng × tầng để thấy điều chưa ai viết ra.
6. **Giữ đặc tả sống.** Sửa tại chỗ, ghi bản chốt nói gì, đã làm gì, vì sao.

### Xây test

1. **Đi từ loại câu tới loại test:**

   | Loại câu | Loại test |
   |---|---|
   | Hành vi của một thao tác | Ca theo mục, kèm ca chặn lùi |
   | Bất biến | Chuỗi thao tác ngẫu nhiên, kiểm sau từng bước |
   | Điều phải từ chối | Một ca cho mỗi mã lỗi, kèm kiểm "không đổi gì" |
   | Hợp đồng của một interface | Một bộ test chạy trên mọi bản cài đặt thật |
   | Thuật toán khó | So với bản tham chiếu chậm mà dễ đọc |

2. **Truy vết tới từng ca.** Mã nằm trong tên test, để máy tìm được quy định nào chưa có test và test nào không giữ quy định nào.
3. **Thấy test hỏng trước.** Test chưa từng hỏng thì chưa chứng minh được gì.
4. **Kiểm chính bộ test.** Đột biến cho biết test có bắt được lỗi không; độ phủ chỉ cho biết dòng code có được chạy qua không.
5. **Tách người viết và người rà.** Người rà nhận đặc tả và code, không nhận kết luận của người viết.
6. **Chốt cổng nghiệm thu trước khi làm.** Mỗi cổng có cách đo.

### Vòng lặp nối hai bên

```text
đặc tả ──► ca kiểm thử ──► code ──► kiểm chính bộ test ──► rà độc lập
   ▲                                                          │
   └────────── lỗi mới, chỗ im lặng mới, chỗ hở mới ◄──────────┘
```

Requirement và test cùng lớn lên qua từng vòng. Không bên nào được viết xong một lần rồi thôi.

## 4. Còn mở

- Có nhận framework ở mục 3 không, và bỏ hay thêm phần nào.
- Khuôn đặc tả nằm trong `docs/hien-hanh` hay thành một bộ riêng.
- Đột biến cho C++ dùng công cụ có sẵn hay tự viết như K. Chưa tìm hiểu.
- Mỗi vòng làm tới mức nào. Lần chạy đột biến cuối của K mất 3 giờ 35 phút.
