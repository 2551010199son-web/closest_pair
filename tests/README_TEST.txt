BO TEST - DE 12: CAP DIEM GAN NHAT NHAT

Dinh dang moi tep: dong 1 la n; n dong tiep theo, moi dong "x y" (so nguyen).
Ten tep: <loai>_n<kich_thuoc>_s<seed>.txt   (vi du: random_n1000_s3.txt)

tests/small/  : 7 test nho co dap an da biet (*.in la du lieu, *.ans la binh phuong
                khoang cach nho nhat) de kiem tra tinh dung.
tests/data/   : 135 tep = 9 muc kich thuoc x 3 loai du lieu x 5 seed (1..5)

  Muc kich thuoc n: 100, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000
  Loai du lieu:
    random : diem ngau nhien deu trong [0, 10^7)^2          (truong hop trung binh)
    line   : moi diem cung x, y cach nhau >= 7               (xau nhat cho dai giua)
    grid   : luoi vuong deu, buoc 10, da xao tron            (tot nhat cho dai giua)

Seed co ddinh (1..5) nen sinh lai bang src/gen_tests.cpp se ra dung cac tep nay:
  make tests-data           # sinh lai den n = 100000
  make tests-data-large     # them n = 200000, 500000, 1000000 (nang, khoang 600 MB)
