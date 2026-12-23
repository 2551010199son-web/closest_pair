# Đề 12 – Cặp điểm gần nhất (Closest Pair of Points)

**Bài toán:** cho n điểm trên mặt phẳng, tìm hai điểm có khoảng cách Euclid nhỏ nhất.

Nhóm: 2 thành viên – Ngôn ngữ: C++ (không dùng ngôn ngữ nào khác).

## 1. Ba giải thuật

| Tham số | Giải thuật | Hệ thức | Độ phức tạp |
|---|---|---|---|
| `brute` | Vét cạn: xét mọi cặp điểm | tổng n(n−1)/2 | Θ(n²) |
| `dc` | Chia để trị, **sắp xếp lại** dải giữa theo y ở mỗi bước | T(n) = 2T(n/2) + n log n | Θ(n log² n) |
| `dcopt` | Chia để trị tối ưu, **trộn (merge)** hai nửa đã sắp theo y | T(n) = 2T(n/2) + n | Θ(n log n) |

Cả ba cho cùng một khoảng cách nhỏ nhất; khác nhau ở tốc độ.

## 2. Cấu trúc thư mục

```
closest_pair/
├── src/                      Bản đầy đủ (dùng cho make): thuật toán, test, đo, vẽ
│   ├── closest.hpp           3 giải thuật + bộ đếm phép toán
│   ├── gen.hpp               bộ sinh dữ liệu có seed cố định (3 loại dữ liệu)
│   ├── main.cpp              chạy 1 giải thuật trên 1 tệp dữ liệu
│   ├── gen_tests.cpp         sinh sẵn các tệp test vào tests/data
│   ├── test_correct.cpp      kiểm thử tính đúng
│   ├── bench.cpp             đo thời gian + số phép toán, ghi CSV thô
│   └── plot.cpp              vẽ đồ thị từ CSV thô (xuất SVG, có đường lý thuyết)
├── standalone/               Các tệp .cpp chạy ĐỘC LẬP (mỗi tệp có main riêng)
│   ├── 1_vet_can.cpp
│   ├── 2_chia_de_tri_nlog2n.cpp
│   ├── 3_chia_de_tri_nlogn.cpp
│   ├── so_sanh_3_thuat_toan.cpp   chạy cả 3 trên cùng dữ liệu, in bảng so sánh
│   └── chay_do_thoi_gian.cpp      đọc thư mục test, chạy 3 giải thuật, ghi CSV thô
├── scripts/
│   ├── ve_do_thi.py              vẽ đồ thị PNG bằng Python từ CSV thô
│   └── ve_bieu_do_cua_nhom.py    script vẽ gốc của nhóm, có bổ sung (đọc raw.csv, đường lý thuyết)
├── practice/                 Bài luyện tập
│   ├── cses_2194.cpp         CSES 2194 – Minimum Euclidean Distance
│   └── spoj_cloppair.cpp     SPOJ CLOPPAIR – Closest Point Pair
├── tests/
│   ├── small/                7 test nhỏ có đáp án đã biết (*.in, *.ans)
│   └── data/                 bộ test sinh sẵn, 135 tệp, n = 100 … 100000
├── results/
│   └── (raw.csv và đồ thị do nhóm tự chạy bench rồi vẽ; xem HUONG_DAN_KET_QUA.txt)
├── Makefile
└── README.md
```

## 3. Cách chạy

### 3.1. Bản đầy đủ bằng make (Linux, macOS, WSL, hoặc MinGW trên Windows)

Yêu cầu: g++ hỗ trợ C++17 và make. Không cần thư viện nào khác.

```
make all               # biên dịch tất cả vào thư mục bin/
make test              # kiểm thử tính đúng (phải ra "3022/3022 bộ kiểm thử đạt")
make tests-data        # sinh lại tests/data (n <= 100000)
make tests-data-large  # sinh thêm n = 200000, 500000, 1000000 (nặng, ~600 MB)
make bench             # đo đạc, ghi results/raw.csv (mất vài phút)
make plot              # vẽ đồ thị (SVG) vào results/plots/
```

Chạy riêng một giải thuật trên một tệp dữ liệu:

```
./bin/closest dcopt tests/data/random_n1000_s1.txt
```
(tham số đầu: `brute`, `dc` hoặc `dcopt`.)

### 3.2. Các tệp độc lập bằng Visual Studio

Mỗi tệp trong `standalone/` và `practice/` **có `main` riêng**, nên:

1. Tạo một project Console mới (hoặc dùng project có sẵn).
2. Thêm **một** tệp `.cpp` vào project (hoặc loại các tệp còn lại khỏi build), vì mỗi project chỉ có một `main`.
3. Bấm **Ctrl + F5** để chạy và giữ cửa sổ kết quả.

Các tệp đã có `#define _CRT_SECURE_NO_WARNINGS` nên không còn lỗi `scanf` (C4996), và biên dịch được với chuẩn C++14 mặc định của Visual Studio.

Chạy `1_vet_can.cpp`, `2_…cpp`, `3_…cpp`: chương trình hỏi từng bước.

```
Nhap so diem n (n >= 2): 4
Nhap diem thu 1 (x y): 0 0
Nhap diem thu 2 (x y): 1 1
Nhap diem thu 3 (x y): 2 2
Nhap diem thu 4 (x y): 3 3

Khoang cach nho nhat = 1.414214 (binh phuong = 2)
Cap diem: (0, 0) va (1, 1)
```

`so_sanh_3_thuat_toan.cpp` cho chọn 1 (nhập tay) hoặc 2 (sinh ngẫu nhiên theo n và seed), rồi in bảng khoảng cách, thời gian, số phép toán của cả 3 giải thuật và cho biết kết quả có khớp nhau không.

> Hai tệp trong `practice/` đọc dữ liệu thẳng từ đầu vào theo đúng đề trên CSES/SPOJ, **không in dòng nhắc**, nên dán nguyên văn lên hệ thống chấm được.

## 4. Định dạng tệp test

Dòng 1 là `n`; sau đó `n` dòng, mỗi dòng `x y` (số nguyên).
Tên tệp ghi rõ loại và kích thước: `<loại>_n<kích thước>_s<seed>.txt`, ví dụ `random_n1000_s3.txt`.

**Mức kích thước (9 mức):** 100, 500, 1000, 2000, 5000, 10⁴, 2·10⁴, 5·10⁴, 10⁵
(`make tests-data-large` thêm 2·10⁵, 5·10⁵, 10⁶; vét cạn chỉ chạy đến 10⁵.)

**Mỗi mức:** 3 loại dữ liệu × 5 bộ (seed 1…5) = 15 tệp. Tổng cộng 135 tệp.

| Loại | Mô tả | Ý nghĩa |
|---|---|---|
| `random` | điểm ngẫu nhiên đều trong [0, 10⁷)² | trường hợp trung bình |
| `line` | mọi điểm cùng x, y cách nhau ≥ 7 | **xấu nhất** cho dải giữa: mọi điểm đều nằm trong dải giữa ở mọi mức đệ quy |
| `grid` | lưới vuông đều, bước 10, đã xáo trộn | **tốt nhất** cho dải giữa; nhiều cặp bằng nhau |

**Seed cố định:** dữ liệu sinh bằng `std::mt19937_64` và chỉ dùng phép chia lấy dư (không dùng `uniform_int_distribution`, `uniform_real_distribution` hay `std::shuffle`, vì các hàm này cho kết quả khác nhau giữa các trình biên dịch). Do đó **cùng (loại, n, seed) luôn ra đúng cùng dữ liệu trên mọi máy**.

Chương trình sinh bộ test là `src/gen_tests.cpp` (dùng `src/gen.hpp`): chạy `make tests-data`, hoặc `gen_tests tests/data --max-n 100000`, sẽ ra đúng bộ `tests/data` (seed 1…5 cho mỗi mức).


## 5. Cách đo

- **Thời gian (ms):** trung bình một lần chạy, không tính thời gian sao chép dữ liệu đầu vào; lần chạy dưới 50 ms được chạy lặp để giảm nhiễu. `make bench` ghi mỗi (giải thuật, loại, n, seed) một dòng trong `results/raw.csv`.
- **Số phép toán cơ bản** = số lần tính khoảng cách giữa 2 điểm + số lần so sánh khi sắp xếp hoặc trộn. Đây là định nghĩa của nhóm. Số này không phụ thuộc máy, dùng để kiểm chứng hệ số mũ lý thuyết. Đo ở lần chạy riêng (bộ đếm `DoCount`), còn lần đo thời gian dùng `NoCount` nên bộ đếm không làm chậm.
- `bench` kiểm tra cả 3 giải thuật phải ra **cùng** khoảng cách trên mọi bộ dữ liệu; lệch sẽ báo lỗi.
- Cột `max_neighbors` của CSV: số điểm lân cận nhiều nhất phải xét cho một điểm trong dải giữa của `dcopt`, dùng để kiểm chứng định lý "tối đa 7 điểm".

## 6. Kiểm thử tính đúng (`make test`)

1. **7 test nhỏ có đáp án tính tay** trong `tests/small/`: hai điểm, trùng điểm, cùng hàng, cặp gần nhất vắt qua đường chia, lưới 3×3, tọa độ âm.
2. **3000 bộ ngẫu nhiên nhỏ** (n = 2…101, nhiều khoảng tọa độ, có trùng điểm, cùng hàng, đã sắp xếp), đối chiếu với vét cạn.
3. **15 bộ lớn n = 20000** (3 loại × 5 seed), đối chiếu với vét cạn.

Tổng cộng 3022 bộ; mỗi lần kiểm tra cả 3 giải thuật phải cùng ra một bình phương khoảng cách, và cặp điểm trả về phải thực sự có khoảng cách đó.

## 7. Đồ thị

`make plot` chạy `src/plot.cpp`, đọc `results/raw.csv` và xuất vào `results/plots/`:

- `brute.svg`, `dc.svg`, `dcopt.svg`: mỗi giải thuật một đồ thị (thời gian và số phép toán), có **đường lý thuyết đã nhân hằng số** (n², n·log²n, n·log n);
- `compare_time.svg`, `compare_ops.svg`: so sánh chung 3 giải thuật, mỗi loại dữ liệu một ô;
- `summary.csv`: bảng tổng hợp (trung bình, nhỏ nhất, lớn nhất theo n);
- `fit.txt`: hệ số mũ thực nghiệm và hằng số c của đường lý thuyết.

Trục hoành là kích thước n, trục tung là thời gian (ms) hoặc số phép toán, cả hai thang log-log. Đường liền là trung bình 5 bộ, vùng tô là min–max, nét đứt là lý thuyết.

### Vẽ bằng Python (xuất PNG)

`scripts/ve_do_thi.py` đọc cùng tệp CSV thô và xuất PNG (200 dpi) gồm `brute.png`, `dc.png`, `dcopt.png`, `compare_time.png`, `compare_ops.png`, `fit.txt`. Mỗi đồ thị riêng có đường lý thuyết c·f(n).

```
pip install pandas numpy matplotlib
python scripts/ve_do_thi.py results/raw.csv charts
```

CSV có cột `algorithm,type,n,seed,time_ms,ops,d2`. Tệp do `standalone/chay_do_thoi_gian.cpp` ghi ra cũng dùng được.

### Vẽ bằng C++ (xuất SVG)

Đồ thị xuất ở dạng **SVG** (C++ thuần, không cần thư viện). Mở được bằng trình duyệt và chèn trực tiếp vào Word. Cần PDF thì mở SVG bằng trình duyệt rồi in ra PDF (Ctrl + P).

## 8. Kết quả

Kết quả đo trên máy của nhóm (bảng thời gian, hệ số mũ, đồ thị) được ghi trong báo cáo; số liệu thô nằm ở `results/raw.csv` sau khi chạy `bench`.

## 9. Hạn chế

- Số liệu đo trên một máy, có nhiễu của hệ điều hành; các mức n nhỏ (dưới 1000) chịu ảnh hưởng nhiều nhất.
- Vét cạn chỉ đo đến n = 10⁵ vì từ 2·10⁵ trở lên chạy quá lâu.
- Giải thuật ngẫu nhiên dùng lưới băm (kỳ vọng O(n), phần tùy chọn của đề) **chưa được cài đặt**.
- Tọa độ là số nguyên; hiệu tọa độ lên tới 2·10⁹ vẫn không tràn vì dùng `long long` (bình phương tối đa 8·10¹⁸).

## Phụ lục: chạy trong Visual Studio (Open Folder + CMake)

1. Visual Studio Installer → workload **Desktop development with C++** (có sẵn CMake).
2. File → Open → **Folder…** → chọn thư mục `closest_pair` (có `CMakeLists.txt`). Đợi dòng "CMake generation finished".
3. Thanh trên cùng chọn **x64-Release**, ô "Select Startup Item" chọn chương trình (vet_can, so_sanh, bench, ...) → **Ctrl+F5**.
4. Các chương trình cần tham số (test_correct, bench, plot, gen_tests, closest) đã có sẵn cấu hình trong `.vs/launch.vs.json`; chọn tên cấu hình trong ô Startup Item.

### Script vẽ gốc của nhóm

`scripts/ve_bieu_do_cua_nhom.py` giữ nguyên cấu trúc script `ve_bieu_do.py` của nhóm (3 đồ thị theo loại dữ liệu), và bổ sung (có đánh dấu `[BO SUNG]`): đọc được cả `results/raw.csv`, đồ thị riêng từng giải thuật có đường lý thuyết, đồ thị số phép toán. Chạy: `py scripts/ve_bieu_do_cua_nhom.py results/raw.csv` (ảnh ra thư mục `charts/` tại nơi chạy lệnh).
