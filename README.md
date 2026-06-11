# Knowledge Test — Robotics Software Engineer — Widya Robotics

Jawaban lengkap **Knowledge Test Robotics Software Engineer Widya Robotics**.

- **Nama**: Ahmad Zainul Arifin
- **Email**: ahmadzainularifin6@gmail.com
- **Lingkungan**: Ubuntu 20.04 · ROS Noetic · PCL (`ros-noetic-pcl-ros`) · g++ 9.4 · catkin

## Ringkasan Isi Repositori

| Path | Soal | Isi |
|---|---|---|
| `PartA/jawaban_part_a.pdf` | A1, A2 | Jawaban teori dalam PDF |
| `PartB/no1_fibonacci_prima/` | B1 | Program C++ OOP fibonacci–prima + unit test + Makefile |
| `PartB/catkin_ws/src/pcd_processor/` | B2–B4 | Package ROS Noetic: viewer `.pcd` di RViz, rotasi sumbu Y runtime, service penyimpanan + unit test gtest |
| `PartB/hasil_rotasi/cat_rotated_90deg.pcd` | B4 | **Deliverable**: file `.pcd` hasil rotasi 90° sumbu Y, keluaran asli dari service |
| `PartB/README.md` | — | Dokumentasi build, eksekusi, dan pengujian rinci |
| `docs/` | — | Screenshot bukti pengerjaan setiap soal (dirujuk pada bagian ✅ di bawah) |

---

## Part A — Theory (`PartA/jawaban_part_a.pdf`)

1. **Rigid body transformation** — definisi (transformasi yang mempertahankan
   jarak dan orientasi antar titik), komposisi rotasi `R ∈ SO(3)` + translasi
   `t ∈ R³` dalam matriks homogen `T ∈ SE(3)`, matriks rotasi sumbu-z 30°:

   ```
   Rz(30°) = [ √3/2  -1/2   0 ]      [ 0.866  -0.5    0 ]
             [ 1/2    √3/2  0 ]  ≈   [ 0.5     0.866  0 ]
             [ 0      0     1 ]      [ 0       0      1 ]
   ```

   serta strategi menangani transformasi robot multi-link/joint di ROS:
   URDF/Xacro sebagai single source of truth → `robot_state_publisher` +
   TF2 (`lookupTransform`) → konvensi REP-103/REP-105 → debugging dengan
   `view_frames`/`tf_echo`/RViz → KDL/MoveIt untuk kinematika kompleks.

2. **Sudut antara dua vektor 3D** — `θ = arccos((a·b)/(‖a‖‖b‖))` dengan
   langkah perhitungan dot product dan norma, catatan clamp `[-1, 1]`
   terhadap galat floating point, serta alternatif yang lebih stabil:
   `θ = atan2(‖a×b‖, a·b)`.

---

## Part B1 — Bilangan Prima pada Deret Fibonacci (C++ OOP)

Desain berorientasi objek dengan pemisahan tanggung jawab:

| Kelas | Tanggung jawab |
|---|---|
| `FibonacciGenerator` | Membangkitkan n suku pertama deret Fibonacci (validasi n = 1…93, batas `uint64_t`) |
| `PrimeChecker` | Uji keprimaan dengan trial division 6k ± 1 |
| `FibonacciPrimeFinder` | Komposisi keduanya: mencari dan menghitung bilangan prima |

### Cara menjalankan

```bash
cd PartB/no1_fibonacci_prima
make && ./fibonacci_prima 20
make test       # unit test
```

### ✅ Bukti pengerjaan — keluaran nyata program

```
$ ./fibonacci_prima 20
Deret Fibonacci hingga urutan ke-20:
  1 1 2 3 5 8 13 21 34 55 89 144 233 377 610 987 1597 2584 4181 6765
Bilangan prima pada deret tersebut:
  2 3 5 13 89 233 1597
Banyak bilangan prima: 7

$ make test
[PASS] FibonacciGenerator
[PASS] PrimeChecker
[PASS] FibonacciPrimeFinder
Semua unit test LULUS.
```

**Screenshot** — program dijalankan untuk n = 20, 50, 75, dan 93 (batas
maksimum `uint64_t`), termasuk bukti validasi masukan menolak n = 0 dan
n = 94:

![Eksekusi program fibonacci-prima](docs/no1_fibonacci_run.jpeg)

**Screenshot** — build dengan `make` dan seluruh unit test lulus via
`make test`:

![Unit test fibonacci-prima lulus](docs/no1_fibonacci_unit_test.jpeg)

---

## Part B2 — Membuka File `.pcd` dan Menampilkannya di RViz (ROS Noetic)

Node `pcd_processor` memuat file `.pcd` (`pcl::io::loadPCDFile`),
mengonversi ke `sensor_msgs/PointCloud2` (`pcl::toROSMsg`), dan
mem-publish ke topik `/cloud` (2 Hz, latched). Launch file menjalankan
node sekaligus RViz dengan konfigurasi siap pakai (fixed frame `map`,
display PointCloud2 berwarna AxisColor).

```bash
cd PartB/catkin_ws
source /opt/ros/noetic/setup.bash
catkin_make
source devel/setup.bash
roslaunch pcd_processor view_pcd.launch                  # default: cat.pcd
roslaunch pcd_processor view_pcd.launch pcd_file:=$(rospack find pcd_processor)/data/wolf.pcd
```

### ✅ Bukti pengerjaan

```
[ INFO] Berhasil memuat 3400 titik dari .../pcd_processor/data/cat.pcd

$ rostopic info /cloud
Type: sensor_msgs/PointCloud2
Publishers:
 * /pcd_processor
```

**Screenshot** — keempat file `.pcd` berhasil dimuat dan ditampilkan di
RViz (warna AxisColor berdasarkan sumbu Z; terminal di sisi kanan
menunjukkan `roslaunch` beserta log node yang sedang berjalan):

| `cat.pcd` | `horse.pcd` |
|---|---|
| ![cat.pcd di RViz](docs/no2_rviz_cat.png) | ![horse.pcd di RViz](docs/no2_rviz_horse.png) |

| `lioness.pcd` | `wolf.pcd` |
|---|---|
| ![lioness.pcd di RViz](docs/no2_rviz_lioness.png) | ![wolf.pcd di RViz](docs/no2_rviz_wolf.png) |

---

## Part B3 — Rotasi Sumbu Y, Sudut Dapat Diubah Tanpa Restart

Sudut dieskpos melalui **dynamic_reconfigure** (`angle_y_deg`,
−360°…360°) sehingga dapat diubah kapan pun selama node berjalan:

```bash
# GUI — slider, cloud di RViz langsung ikut berputar
rosrun rqt_reconfigure rqt_reconfigure

# atau via command line
rosrun dynamic_reconfigure dynparam set /pcd_processor angle_y_deg 90
```

Rotasi dihitung dari cloud **asli** dengan
`Eigen::AngleAxisf(θ, Vector3f::UnitY())` + `pcl::transformPointCloud`,
sehingga sudut bersifat absolut (tidak akumulatif) dan bebas degradasi numerik.

### ✅ Bukti pengerjaan — sudut diubah saat node berjalan

```
[ INFO] Sudut rotasi sumbu Y diubah menjadi 0.00 derajat     <- saat start
[ INFO] Sudut rotasi sumbu Y diubah menjadi 90.00 derajat    <- via dynparam, tanpa restart
```

**Screenshot** — tiga sudut berbeda diatur lewat slider `angle_y_deg` di
**rqt_reconfigure** (jendela kanan bawah) pada **satu sesi node yang sama,
tanpa restart**. Point cloud di RViz langsung ikut berputar, dan setiap
perubahan tercatat di log terminal (`Sudut rotasi sumbu Y diubah
menjadi ...`):

| Sudut 1 | Sudut 2 | Sudut 3 |
|---|---|---|
| ![Rotasi sudut pertama](docs/no3_rotasi_sudut_1.png) | ![Rotasi sudut kedua](docs/no3_rotasi_sudut_2.png) | ![Rotasi sudut ketiga](docs/no3_rotasi_sudut_3.png) |

---

## Part B4 — Service Penyimpanan Hasil Rotasi

Service custom `pcd_processor/SavePcd`:

```
string file_path   # kosongkan untuk default: <input>_rotated.pcd
---
bool success
string message
```

```bash
rosservice call /pcd_processor/save_pcd "file_path: ''"
```

### ✅ Bukti pengerjaan — respons service asli + verifikasi matematis

```
$ rosservice call /pcd_processor/save_pcd "file_path: '.../cat_rotated_90deg.pcd'"
success: True
message: "Point cloud (rotasi Y 90.000000 derajat, 3400 titik) tersimpan di
          .../hasil_rotasi/cat_rotated_90deg.pcd"
```

Rotasi 90° pada sumbu Y (aturan tangan kanan) harus memetakan
`(x, y, z) → (z, y, −x)`. Perbandingan titik pertama:

| | x | y | z |
|---|---|---|---|
| `cat.pcd` (asli) | −16.77668190 | 21.28823853 | 30.91943932 |
| `cat_rotated_90deg.pcd` | **30.919439** | **21.288237** | **16.77668** |

Hasil sesuai teori ✔ — file lengkapnya ada di
[`PartB/hasil_rotasi/cat_rotated_90deg.pcd`](PartB/hasil_rotasi/cat_rotated_90deg.pcd) (3400 titik).

**Screenshot** — service `save_pcd` dipanggil dari terminal terpisah saat
cloud sedang dalam keadaan terotasi; respons `success: True` dengan pesan
berisi sudut aktif dan jumlah titik, file `cat_rotated.pcd` tersimpan:

![Pemanggilan service save_pcd](docs/no4_service_save_pcd.png)

---

## Unit Test (poin tambahan)

Logika transformasi dipisah menjadi library murni tanpa ROS
(`cloud_transformer`) agar dapat diuji terisolasi dengan **gtest**:

```bash
cd PartB/catkin_ws && catkin_make run_tests_pcd_processor
```

### ✅ Bukti pengerjaan — 6/6 test lulus

```
[==========] 6 tests from 1 test suite ran. (1 ms total)
[  PASSED  ] 6 tests.
```

Cakupan: konversi derajat→radian · rotasi 0° (identitas) · rotasi 90°
((1,0,0) → (0,0,−1)) · invariansi titik pada sumbu rotasi · terjaganya
norma (sifat rigid body) · rotasi 360° kembali ke posisi awal.
Ditambah unit test assert-based untuk program fibonacci–prima (B1).

---

## Video Demo (B2–B4)

Alur demo tiga terminal tersedia di bagian akhir
[`PartB/README.md`](PartB/README.md).

> 📹 **Link video demo (Google Drive):**
> https://drive.google.com/drive/folders/1EJsXdkL-HHiYLU_VzebYYxPjnl01smfA?usp=sharing
>
> Video menunjukkan soal B2–B4 secara berurutan: memuat file `.pcd` dan
> menampilkannya di RViz, mengubah sudut rotasi sumbu Y secara live lewat
> `rqt_reconfigure` tanpa me-restart node, lalu menyimpan hasil rotasi ke
> file `.pcd` baru melalui service `save_pcd`.
