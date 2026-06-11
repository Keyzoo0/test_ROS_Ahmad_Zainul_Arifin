# Part B: Programming — Dokumentasi Eksekusi

Jawaban Knowledge Test Robotics Software Engineer — Widya Robotics.

Lingkungan yang digunakan: **Ubuntu 20.04, ROS Noetic, PCL (via `ros-noetic-pcl-ros`), g++ 9.4**.

## Struktur Folder

```
PartB/
├── no1_fibonacci_prima/        # Soal 1: program C++ OOP fibonacci-prima
├── catkin_ws/
│   └── src/pcd_processor/      # Soal 2-4: package ROS Noetic
│       ├── src/                #   node utama + library transformasi
│       ├── include/            #   header library
│       ├── launch/             #   launch file (node + rviz)
│       ├── rviz/               #   konfigurasi RViz
│       ├── cfg/                #   dynamic_reconfigure (sudut rotasi)
│       ├── srv/                #   definisi service SavePcd
│       ├── test/               #   unit test (gtest)
│       └── data/               #   file .pcd contoh (cat, horse, lioness, wolf)
├── hasil_rotasi/               # file .pcd hasil rotasi (deliverable)
└── README.md
```

---

## Soal 1 — Bilangan Prima pada Deret Fibonacci (C++ OOP)

Program mencari banyak bilangan prima pada deret Fibonacci hingga urutan
ke-n. Desain OOP menggunakan tiga kelas:

| Kelas | Tanggung jawab |
|---|---|
| `FibonacciGenerator` | Membangkitkan n suku pertama deret Fibonacci |
| `PrimeChecker` | Mengecek keprimaan (trial division 6k ± 1) |
| `FibonacciPrimeFinder` | Komposisi keduanya: mencari & menghitung prima |

### Build & jalankan

```bash
cd no1_fibonacci_prima
make            # menghasilkan executable: fibonacci_prima
./fibonacci_prima 20        # n lewat argumen, atau:
./fibonacci_prima           # n lewat input interaktif
```

Contoh keluaran untuk `n = 20`:

```
Deret Fibonacci hingga urutan ke-20:
  1 1 2 3 5 8 13 21 34 55 89 144 233 377 610 987 1597 2584 4181 6765
Bilangan prima pada deret tersebut:
  2 3 5 13 89 233 1597
Banyak bilangan prima: 7
```

Catatan: n dibatasi 1–93 karena F(94) melampaui kapasitas `uint64_t`.

### Unit test

```bash
make test
```

---

## Soal 2 — Membuka File .pcd dan Menampilkannya di RViz

### Build workspace

```bash
cd catkin_ws
source /opt/ros/noetic/setup.bash
catkin_make
source devel/setup.bash
```

### Jalankan

```bash
roslaunch pcd_processor view_pcd.launch
```

Launch file otomatis menjalankan node `pcd_processor` **dan** RViz dengan
konfigurasi yang sudah disiapkan (display PointCloud2 pada topik `/cloud`,
fixed frame `map`). Default memuat `data/cat.pcd`; untuk file lain:

```bash
roslaunch pcd_processor view_pcd.launch pcd_file:=$(rospack find pcd_processor)/data/horse.pcd
```

Cara kerja: node memuat file dengan `pcl::io::loadPCDFile`, mengonversinya
ke `sensor_msgs/PointCloud2` (`pcl::toROSMsg`), lalu mem-publish ke topik
`/cloud` secara periodik (2 Hz, latched) sehingga RViz selalu menampilkan
kondisi terkini.

## Soal 3 — Rotasi Sumbu Y dengan Sudut yang Dapat Diubah Tanpa Restart

Sudut rotasi diekspos lewat **dynamic_reconfigure** (parameter
`angle_y_deg`, rentang −360°…360°), sehingga dapat diubah kapan pun saat
node berjalan. Dua cara mengubahnya:

**a. GUI (disarankan untuk demo):**

```bash
rosrun rqt_reconfigure rqt_reconfigure
```

Pilih node `pcd_processor`, geser slider `angle_y_deg` — point cloud di
RViz langsung ikut berputar.

**b. Command line:**

```bash
rosrun dynamic_reconfigure dynparam set /pcd_processor angle_y_deg 90
```

Rotasi diterapkan terhadap cloud asli dengan
`pcl::transformPointCloud` dan `Eigen::AngleAxisf(θ, Vector3f::UnitY())`,
sehingga sudut bersifat absolut (bukan akumulatif) dan tidak ada degradasi
numerik.

## Soal 4 — Service Penyimpanan Hasil Rotasi

Node menyediakan service `~save_pcd` (tipe custom `pcd_processor/SavePcd`):

```
string file_path   # kosongkan untuk default: <input>_rotated.pcd
---
bool success
string message
```

Contoh pemanggilan:

```bash
# path eksplisit
rosservice call /pcd_processor/save_pcd "file_path: '/tmp/cat_rotated.pcd'"

# path default (di samping file masukan)
rosservice call /pcd_processor/save_pcd "file_path: ''"
```

Respons berisi status, sudut yang sedang aktif, dan jumlah titik:

```
success: True
message: "Point cloud (rotasi Y 90.000000 derajat, 3400 titik) tersimpan di ..."
```

File `hasil_rotasi/cat_rotated_90deg.pcd` pada folder ini adalah keluaran
nyata dari service tersebut (cat.pcd dirotasi 90° pada sumbu Y).

### Unit test (gtest)

Library transformasi (`cloud_transformer`) dipisahkan dari kode ROS agar
dapat diuji murni. Test memverifikasi konversi derajat→radian, rotasi 0°,
rotasi 90° ((1,0,0) → (0,0,−1)), invariansi titik pada sumbu rotasi,
terjaganya norma (sifat rigid body), dan rotasi 360°.

```bash
cd catkin_ws
catkin_make run_tests_pcd_processor
```

---

## Alur Demo untuk Video (< 2 menit)

```bash
# Terminal 1 — node + RViz
source catkin_ws/devel/setup.bash
roslaunch pcd_processor view_pcd.launch

# Terminal 2 — ubah sudut secara live (soal 3)
source catkin_ws/devel/setup.bash
rosrun rqt_reconfigure rqt_reconfigure
# geser angle_y_deg, tunjukkan cloud berputar di RViz

# Terminal 3 — simpan hasil rotasi (soal 4)
source catkin_ws/devel/setup.bash
rosservice call /pcd_processor/save_pcd "file_path: ''"
# tunjukkan file *_rotated.pcd yang dihasilkan
```
