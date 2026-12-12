# Sistem Pemantauan dan Pemetaan Insiden Keamanan Siber (Threat Intelligence Mapping)

Tugas Besar Mata Kuliah **Struktur Data**, Program Studi S1 Teknologi Informasi, TA 2025/2026 Semester Ganjil.

Program ini menerapkan **Multi Linked List (MLL) Tipe B** dalam bahasa C++ untuk memetakan hubungan *many-to-many* antara ancaman siber dan aset server, lengkap dengan catatan insidennya.

## Anggota Kelompok

| Nama | | Peran |
|---| |---|
| [Ardhana Prasetya] | Anggota Kelompok |
| [Rakha Aly Panca] | Anggota Kelompok|

## Latar Belakang Singkat

Satu jenis ancaman siber (misalnya SQL Injection atau ransomware) dapat menyerang banyak aset server, dan satu aset server dapat terdampak banyak ancaman. Hubungan banyak ke banyak ini dicatat dengan MLL Tipe B, sehingga data ancaman dan data aset cukup disimpan satu kali, sedangkan hubungan di antara keduanya disimpan terpisah pada list relasi.

## Struktur Data

MLL Tipe B memiliki tiga list yang semuanya berupa *Single Linked List*:

| List | Peran | Data (info element) |
|---|---|---|
| `ListAncaman` | Parent | ID/CVE (string), nama ancaman (string), tingkat risiko 1-10 (int) |
| `ListAset` | Child | ID aset (string), nama layanan (string), jumlah pengguna (int) |
| `ListInsiden` | Relasi | status mitigasi (string), waktu penanganan dalam jam (float) |

Setiap element `ListInsiden` menyimpan dua pointer: `ancaman` (ke parent) dan `aset` (ke child). Pasangan dua pointer inilah yang membentuk hubungan M ke N.

```
ListAncaman (parent):  [CVE-2024-01] -> [CVE-2025-14] -> [THR-2026-03] -> NULL
                              ^               ^                ^
                              |               |                |
ListInsiden (relasi):  [Insiden 1] --> [Insiden 2] --> [Insiden 3] --> NULL
                              |               |                |
                              v               v                v
ListAset (child):      [SRV-01] -----> [SRV-02] -----> [SRV-03] -----> NULL
```

*(Pasangan pointer pada contoh data: Insiden 1 = CVE-2024-01 dan SRV-01, Insiden 2 = CVE-2025-14 dan SRV-03, Insiden 3 = THR-2026-03 dan SRV-03.)*

## Struktur File

| File | Isi |
|---|---|
| `tipeB.h` | Tipe data (struct, typedef) dan deklarasi fungsi |
| `tipeB.cpp` | Implementasi fungsi list (insert, find, delete, show, count) |
| `main.cpp` | Menu interaktif dan alur program |

## Cara Compile dan Menjalankan

Letakkan ketiga file dalam satu folder, lalu jalankan:

```bash
g++ main.cpp tipeB.cpp -o mll
./mll
```

Di Windows, jalankan `mll.exe`. Untuk mencoba cepat, pilih menu **18** (isi data contoh) setelah program berjalan. *(Catatan: nomor menu data contoh bisa berbeda jika menu diubah, lihat tampilan menu di program.)*

## Daftar Fitur

| Menu | Fitur | Spesifikasi | Status |
|---|---|---|---|
| 1 | Tambah ancaman (insert last) | a | Selesai |
| 2 | Tambah aset (insert last) | b | Selesai |
| 3 | Tambah insiden / relasi | c | Selesai |
| 4 | Hapus ancaman (insiden terkait ikut terhapus) | d | Selesai |
| 5 | Hapus aset (insiden terkait ikut terhapus) | e | Selesai |
| 6 | Hapus insiden / relasi | f | Selesai |
| 7 | Cari ancaman berdasarkan ID | g | Selesai |
| 8 | Cari aset berdasarkan ID | h | Selesai |
| 9 | Cari relasi ancaman dan aset | i | Selesai |
| 10 | Tampilkan semua ancaman | j | Selesai |
| 11 | Tampilkan semua aset | k | Selesai |
| 12 | Tampilkan aset dari ancaman tertentu | l | Selesai |
| 15 | Tampilkan ancaman dari aset tertentu | m | Selesai |
| 16 | Tampilkan setiap ancaman beserta aset dan info insiden | n | Selesai |
| 17 | Tampilkan setiap aset beserta ancaman dan info insiden | o | Selesai |
| 18 | Hitung jumlah aset terdampak dari ancaman tertentu | p | Selesai |
| - | Count jumlah ancaman pada aset tertentu | q | Belum |
| - | Count aset tanpa ancaman | r | Belum |
| - | Count ancaman tanpa aset terdampak | s | Belum |
| - | Edit relasi (ganti aset atau ganti ancaman) | t | Belum |

Menu pendukung: **13** (tampilkan semua insiden), **14** (isi data contoh), dan **0** (keluar).

> Sesuaikan kolom **Menu** dengan nomor yang tampil di program kamu jika ada perbedaan.

## Aturan dan Validasi

- ID ancaman dan ID aset tidak boleh duplikat.
- Tingkat risiko harus 1 sampai 10.
- Insiden hanya bisa dibuat jika ancaman dan aset ditemukan, dan pasangan itu belum memiliki insiden.
- Menghapus ancaman atau aset ikut menghapus insiden yang menunjuknya, sehingga tidak ada pointer yang menggantung.
- Menghapus insiden tidak menghapus data ancaman maupun aset.

## Catatan Penggunaan

- Ketik input **tanpa spasi**. Gunakan garis bawah, contoh: `SQL_Injection`, `Portal_Akademik`.
- Status mitigasi yang disarankan: `Open`, `InProgress`, atau `Mitigated`.
- Waktu penanganan diisi dalam jam, boleh desimal (contoh: `2.5`).

## Contoh Penggunaan

Setelah memilih menu 18 pada program (hitung aset terdampak) untuk `CVE-2024-01`, program menampilkan:

```
ID ancaman: CVE-2024-01
Jumlah aset terdampak: 1
```

Contoh tampilan menu 16 (ancaman beserta aset dan info insiden):

```
CVE-2024-01 | SQL_Injection | risiko 9
    -> SRV-01 | Portal_Akademik | Mitigated | 3.5 jam
CVE-2025-14 | LockBit_Ransom | risiko 10
    -> SRV-03 | Gateway_API | InProgress | 1.5 jam
THR-2026-03 | SYN_Flood_DDoS | risiko 7
    -> SRV-03 | Gateway_API | Open | 0.5 jam
```

## Pembagian Tugas

| Peran | Spesifikasi |
|---|---|
| X (List Ancaman) | a, c, d, g, i, j, m, n, p, s |
| Y (List Aset) | b, e, f, h, k, l, o, q, r, t |

## Progress

| Tahap | Target | Status |
|---|---|---|
| Progress 1 | Spesifikasi a-l | Selesai |
| Progress 2 | Spesifikasi a-p | Selesai |
| Progress 3 | Spesifikasi a-t (100%) | Dalam pengerjaan |

## Lisensi

Proyek ini dibuat untuk keperluan akademik.
