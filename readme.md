# Sistem Data Mahasiswa & Mata Kuliah (Multi Linked List)
 
Tugas Besar MK Struktur Data S1 RPL — Project Based Learning, bahasa C++.
 
Program ini menyimpan data **mahasiswa**, **mata kuliah**, dan **enrollment** (pengambilan matkul) memakai Multi Linked List. README ini menjelaskan struktur data, aturan, dan fungsi-fungsinya supaya semua anggota kelompok paham sebelum mengerjakan bagiannya.
 
---
 
## 1. Gambaran Singkat
 
Hubungan mahasiswa dan matkul itu **many-to-many (M:N)**:
 
- 1 mahasiswa boleh mengambil banyak matkul.
- 1 matkul boleh diambil banyak mahasiswa, tapi **kuotanya terbatas**.
 
Multi Linked List di soal bentuk dasarnya 1:N (parent punya child list). Supaya M:N bisa dimodelkan, kita pakai **Enrollment** sebagai penghubung:
 
| Peran di soal | Di program kita | Struct |
|---|---|---|
| **Parent** | Mahasiswa | `elmMahasiswa` |
| **Child** | Enrollment (1 mahasiswa mengambil 1 matkul) | `elmEnroll` |
| *(pendukung, bukan parent/child)* | Matkul sebagai list master | `elmMatkul` |
 
Satu `elmEnroll` = satu kontrak antara **1 mahasiswa** dan **1 matkul**.
 
---
 
## 2. Diagram Struktur
 
Contoh isi data (3 mahasiswa, 3 matkul, 4 enrollment):
 
```
PARENT (ListMhs)      CHILD (child list tiap mahasiswa)
 
Ani   ──► Enroll(IF101) ──► Enroll(IF102) ──► NULL
Budi  ──► Enroll(IF101) ──► NULL
Cici  ──► Enroll(IF103) ──► NULL
 
MASTER (ListMK)
IF101 ──► IF102 ──► IF103 ──► NULL
```
 
Setiap node `Enroll` **menunjuk** (lewat pointer `matkul`) ke satu node di `ListMK`:
 
```
Enroll(IF101) milik Ani   ─┐
Enroll(IF101) milik Budi  ─┴─► satu node IF101 di ListMK   (terisi = 2)
Enroll(IF102) milik Ani   ────► satu node IF102 di ListMK   (terisi = 1)
Enroll(IF103) milik Cici  ────► satu node IF103 di ListMK   (terisi = 1)
```
 
**Kenapa matkul dibuat list sendiri?** Karena kuota (`terisi`/`kuota`) harus punya **satu sumber kebenaran**. Kalau data matkul disalin ke tiap enrollment, jumlah peserta tidak bisa dihitung konsisten.
 
---
 
## 3. Isi Struct
 
```cpp
struct Mahasiswa { string nim, nama, prodi; int maksSks, minSks, sksDiambil; };
struct Matkul    { string kode, nama; int sks, kuota, terisi; };
```
 
| Struct | Field | Keterangan |
|---|---|---|
| `Mahasiswa` | `nim` | Identitas unik (tidak boleh kembar) |
| | `nama`, `prodi` | Data biasa |
| | `maksSks` | Batas maksimal SKS yang boleh diambil |
| | `minSks` | Batas minimal SKS (hanya untuk penanda di `printAll`) |
| | `sksDiambil` | Total SKS saat ini. **Dihitung otomatis**, nilai awal selalu 0 |
| `Matkul` | `kode` | Identitas unik (tidak boleh kembar) |
| | `nama`, `sks` | Data biasa |
| | `kuota` | Jumlah maksimal peserta |
| | `terisi` | Jumlah peserta saat ini. **Dihitung otomatis**, nilai awal selalu 0 |
 
| Node | Field penting |
|---|---|
| `elmMahasiswa` (parent) | `info` (data mahasiswa), `firstEnroll` (kepala child list), `next` |
| `elmEnroll` (child) | `matkul` (pointer ke node matkul), `semester`, `next` |
| `elmMatkul` (master) | `info` (data matkul), `next` |
 
Dua pembungkus list: `ListMhs { adrMhs first; }` dan `ListMK { adrMK first; }`.
 
> `sksDiambil` dan `terisi` **jangan diubah manual** dari `main`. Keduanya hanya berubah lewat `insertChild`, `deleteChild`, `deleteParent`, dan `hapusMk`.
 
---
 
## 4. Aturan Enroll
 
`insertChild` menolak enrollment dengan urutan pengecekan berikut. Satu syarat gagal = **ditolak total**: node enrollment tidak dibuat, `terisi` dan `sksDiambil` tidak berubah.
 
| Urutan | Kondisi | Status yang dikembalikan |
|---|---|---|
| 1 | Mahasiswa sudah mengambil matkul yang sama | `ENROLL_DUPLIKAT` |
| 2 | `terisi >= kuota` (kuota matkul penuh) | `ENROLL_KUOTA_PENUH` |
| 3 | `sksDiambil >= maksSks` (SKS mahasiswa sudah penuh) | `ENROLL_SKS_PENUH` |
| 4 | `sksDiambil + sks matkul > maksSks` (SKS jadi melebihi batas) | `ENROLL_SKS_LEBIH` |
| — | Semua lolos | `ENROLL_OK` |
 
Hanya `ENROLL_OK` yang berarti berhasil. Kalau berhasil: node enrollment ditambahkan, `terisi++`, dan `sksDiambil += sks`.
 
Pengecekan 3 dan 4 sengaja dipisah: mahasiswa dengan 22/24 SKS belum "penuh", tapi tetap tidak boleh mengambil matkul 4 SKS (jadi 26/24).
 
---
 
## 5. Aturan Hapus
 
| Operasi | Efek |
|---|---|
| `deleteChild` | Enrollment dihapus, `terisi--` pada matkulnya, `sksDiambil -= sks matkul` |
| `deleteParent` | Semua enrollment mahasiswa itu dihapus dulu (dengan `terisi--` untuk tiap matkulnya), baru node mahasiswanya |
| `hapusMk` | Node matkul dihapus **dan** enrollment ke matkul itu dibersihkan di semua mahasiswa (`sksDiambil` mereka ikut dikurangi). Butuh dua list sekaligus |
 
Urutan ini penting: kalau node mahasiswa dihapus lebih dulu, enrollment-nya jadi "yatim" dan `terisi` matkul tidak pernah dikembalikan.
 
---
 
## 6. Daftar Fungsi
 
### Parent (Mahasiswa)
| Fungsi | Tugas |
|---|---|
| `createParent(ListMhs &L)` | Membuat list mahasiswa kosong |
| `alokasiParent(Mahasiswa mhs)` | Membuat node mahasiswa, `sksDiambil = 0`, child list kosong |
| `insertParent(ListMhs &L, Mahasiswa mhs)` | Menambah mahasiswa; `false` jika NIM sudah ada |
| `deleteParent(ListMhs &L, string nim)` | Menghapus mahasiswa beserta seluruh enrollment-nya |
| `findParent(ListMhs L, string nim)` | Mencari mahasiswa berdasarkan NIM, `NULL` jika tidak ada |
| `editMhs(ListMhs &L, string nim, Mahasiswa dataBaru)` | Mengubah data mahasiswa |
| `printMhs(ListMhs L)` | Mencetak data mahasiswa saja |
 
### Matkul (list master)
| Fungsi | Tugas |
|---|---|
| `createListMK(ListMK &L)` | Membuat list matkul kosong |
| `alokasiMK(Matkul mk)` | Membuat node matkul, `terisi = 0` |
| `tambahMk(ListMK &L, Matkul mkBaru)` | Menambah matkul; `false` jika kode sudah ada |
| `hapusMk(ListMK &LK, ListMhs &LM, string kode)` | Menghapus matkul + membersihkan enrollment-nya di semua mahasiswa |
| `findMk(ListMK L, string kode)` | Mencari matkul berdasarkan kode, `NULL` jika tidak ada |
| `editMk(ListMK &L, string kode, Matkul dataBaru)` | Mengubah data matkul (**`kuota` tidak boleh lebih kecil dari `terisi`**) |
| `printMk(ListMK L)` | Mencetak daftar matkul beserta `terisi/kuota` |
 
### Child (Enrollment)
| Fungsi | Tugas |
|---|---|
| `alokasiChild(adrMK mk, string semester)` | Membuat node enrollment yang menunjuk ke `mk` |
| `insertChild(adrMhs P, adrMK M, string semester)` | Mendaftarkan mahasiswa ke matkul (lihat aturan di bagian 4). Mengembalikan `StatusEnroll` |
| `deleteChild(adrMhs P, string kodeMk)` | Membatalkan enrollment mahasiswa ke matkul |
| `findChild(adrMhs P, string kodeMk)` | Mencari enrollment dalam child list satu mahasiswa |
| `printChild(adrMhs P)` | Mencetak enrollment milik satu mahasiswa |
 
### Pengecekan dan print
| Fungsi | Tugas |
|---|---|
| `isEmpty(ListMhs)`, `isEmpty(ListMK)`, `isEmpty(adrMhs)` | Satu nama untuk tiga tipe (overload): list kosong, atau child list satu mahasiswa kosong |
| `isMkPenuh(adrMK mk)` | `true` jika `terisi >= kuota` |
| `isSksPenuh(adrMhs P)` | `true` jika `sksDiambil >= maksSks` |
| `printAll(ListMhs L)` | Mencetak semua mahasiswa beserta matkul yang diambil. Mahasiswa dengan `sksDiambil < minSks` diberi penanda |
 
---
 
## 7. Pemetaan ke Operasi Wajib di Soal
 
| Di soal | Di program kita |
|---|---|
| `createParent()` | `createParent` |
| `insertParent()` | `insertParent` |
| `deleteParent()` | `deleteParent` |
| `findParent()` | `findParent` |
| `createChild()` | `alokasiChild` (child list otomatis kosong sejak `alokasiParent`) |
| `insertChild(parent)` | `insertChild` |
| `deleteChild(parent)` | `deleteChild` |
| `findChild()` | `findChild` |
| Print Child berdasarkan Parent | `printChild` |
| `printAll()` | `printAll` |
 
Fungsi di luar daftar (`editMhs`, `editMk`, `hapusMk`, `isMkPenuh`, `isSksPenuh`, aturan kuota dan SKS) adalah **fitur tambahan** untuk nilai kreatif.
 
---
 
## 8. Hal yang Perlu Diingat Saat Menulis Kode
 
- **Pakai pointer/referensi, jangan salinan.** Fungsi yang mengubah data (`insertChild`, `deleteChild`, dst.) menerima `adrMhs` dan `adrMK`, bukan `Mahasiswa` atau `Matkul`. Kalau memakai salinan, perubahan hilang begitu fungsi selesai.
- **Cari dulu, baru panggil.** `insertChild` mengharapkan `P` dan `M` valid. Di `main`, dapatkan keduanya lewat `findParent` dan `findMk`, lalu cek tidak `NULL` sebelum memanggilnya.
- **Selalu cek hasil `insertChild`.** Kalau hasilnya `!= ENROLL_OK`, cetak alasan penolakannya, supaya output ujian jelas.
- **Parameter list memakai `&`** pada fungsi yang bisa mengubah `first` (create, insert, delete).
- Untuk kompatibilitas Code::Blocks, pakai `NULL` (bukan `nullptr`) dan `#include <string>`.
 
---
 
## 9. Struktur File
 
| File | Isi |
|---|---|
| `ADT.h` | Struct, enum `StatusEnroll`, dan prototype semua fungsi |
| `ADT.cpp` | Implementasi semua fungsi |
| `main.cpp` | Data contoh dan pengujian semua fungsi |
 
Kompilasi:
 
```bash
g++ main.cpp ADT.cpp -o app
./app
```
 
Di Code::Blocks, tambahkan ketiga file ke satu project.
 
---
 
## 10. Skenario Uji yang Disarankan
 
Syarat soal: minimal **3 parent** dan **5 child**. Selain itu, tampilkan kasus penolakan supaya terlihat di output:
 
| Skenario | Hasil yang diharapkan |
|---|---|
| Matkul berkuota 2, mahasiswa ke-3 mendaftar | `ENROLL_KUOTA_PENUH`, `terisi` tetap 2 |
| Mahasiswa mendaftar matkul yang sama dua kali | `ENROLL_DUPLIKAT` |
| Mahasiswa dengan SKS sudah penuh mendaftar lagi | `ENROLL_SKS_PENUH` |
| Mahasiswa dengan SKS hampir penuh mengambil matkul yang SKS-nya terlalu besar | `ENROLL_SKS_LEBIH` |
| `deleteChild` pada satu enrollment | `terisi` dan `sksDiambil` berkurang |
| `deleteParent` pada mahasiswa yang punya enrollment | Semua `terisi` matkul terkait kembali |
| Mahasiswa dengan `sksDiambil < minSks` | Muncul penanda di `printAll` |
 