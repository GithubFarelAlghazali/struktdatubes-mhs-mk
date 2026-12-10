#include <iostream>
#include <string>
#include "adt.h"

using namespace std;

// Helper untuk menerjemahkan StatusEnroll menjadi pesan yang jelas
string getPesanStatus(StatusEnroll status) {
    switch (status) {
        case ENROLL_OK:
            return "[BERHASIL] Enrollment berhasil ditambahkan.";
        case ENROLL_DUPLIKAT:
            return "[DITOLAK] Mahasiswa sudah mengambil mata kuliah ini (Duplikat).";
        case ENROLL_KUOTA_PENUH:
            return "[DITOLAK] Kuota kelas mata kuliah sudah penuh.";
        case ENROLL_SKS_LEBIH:
            return "[DITOLAK] SKS mahasiswa sudah penuh atau total SKS akan melebihi batas maksimal.";
        default:
            return "[ERROR] Status tidak diketahui.";
    }
}

// Helper untuk memproses enrollment dan mencetak hasilnya
void prosesEnroll(ListMhs &LM, ListMK &LK, string nim, string kodeMk, string semester) {
    adrMhs P = findParent(LM, nim);
    adrMK M = findMk(LK, kodeMk);

    if (P == NULL) {
        cout << "[GAGAL] Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
        return;
    }
    if (M == NULL) {
        cout << "[GAGAL] Mata kuliah dengan kode " << kodeMk << " tidak ditemukan." << endl;
        return;
    }

    StatusEnroll hasil = insertChild(P, M, semester);
    cout << "Enroll (" << P->info.nama << " -> " << M->info.kode << "): "
         << getPesanStatus(hasil) << endl;
}

// Helper untuk membaca pilihan menu dengan aman
int bacaPilihan() {
    int pilihan;
    if (!(cin >> pilihan)) {
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    cin.ignore(); 
    return pilihan;
}

// ==================== SUB-MENU MAHASISWA ====================
void menuMahasiswa(ListMhs &LM, ListMK &LK) {
    int pilihan;
    do {
        cout << "\n==================== MENU MAHASISWA ====================" << endl;
        cout << "1. Tambah Mahasiswa (Insert Parent)" << endl;
        cout << "2. Edit Data Mahasiswa" << endl;
        cout << "3. Hapus Mahasiswa (Delete Parent)" << endl;
        cout << "4. Cari Mahasiswa & Lihat KRS-nya" << endl;
        cout << "5. Daftarkan Mahasiswa ke Mata Kuliah (Insert Child)" << endl;
        cout << "6. Batalkan Enrollment Mahasiswa (Delete Child)" << endl;
        cout << "7. Tampilkan Daftar Mahasiswa Saja" << endl;
        cout << "8. Tampilkan Semua Data (Mahasiswa + KRS + Penanda SKS)" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "========================================================" << endl;
        cout << "Pilih menu: ";
        pilihan = bacaPilihan();

        if (pilihan == 1) {
            Mahasiswa mhs;
            cout << "NIM         : "; getline(cin, mhs.nim);
            cout << "Nama        : "; getline(cin, mhs.nama);
            cout << "Prodi       : "; getline(cin, mhs.prodi);
            cout << "Maks SKS    : "; cin >> mhs.maksSks;
            cout << "Min SKS     : "; cin >> mhs.minSks;
            mhs.sksDiambil = 0;

            if (insertParent(LM, mhs)) {
                cout << "[BERHASIL] Mahasiswa berhasil ditambahkan." << endl;
            } else {
                cout << "[GAGAL] NIM " << mhs.nim << " sudah terdaftar!" << endl;
            }

        } else if (pilihan == 2) {
            string nim;
            cout << "Masukkan NIM mahasiswa yang akan diedit: ";
            getline(cin, nim);

            adrMhs P = findParent(LM, nim);
            if (P == NULL) {
                cout << "[GAGAL] Mahasiswa tidak ditemukan." << endl;
            } else {
                Mahasiswa dataBaru = P->info;
                cout << "Nama Baru (" << P->info.nama << ")     : "; getline(cin, dataBaru.nama);
                cout << "Prodi Baru (" << P->info.prodi << ")   : "; getline(cin, dataBaru.prodi);
                cout << "Maks SKS Baru (" << P->info.maksSks << ") : "; cin >> dataBaru.maksSks;
                cout << "Min SKS Baru (" << P->info.minSks << ")   : "; cin >> dataBaru.minSks;

                if (editMhs(LM, nim, dataBaru)) {
                    cout << "[BERHASIL] Data mahasiswa diperbarui." << endl;
                } else {
                    cout << "[GAGAL] Maks SKS tidak boleh < SKS diambil (" << P->info.sksDiambil
                         << ") dan Min SKS tidak boleh > Maks SKS!" << endl;
                }
            }

        } else if (pilihan == 3) {
            string nim;
            cout << "Masukkan NIM mahasiswa yang akan dihapus: ";
            getline(cin, nim);

            if (deleteParent(LM, nim)) {
                cout << "[BERHASIL] Mahasiswa dan seluruh enrollment-nya dihapus (kuota MK dikembalikan)." << endl;
            } else {
                cout << "[GAGAL] Mahasiswa dengan NIM " << nim << " tidak ditemukan." << endl;
            }

        } else if (pilihan == 4) {
            string nim;
            cout << "Masukkan NIM yang dicari: ";
            getline(cin, nim);

            adrMhs P = findParent(LM, nim);
            if (P == NULL) {
                cout << "[INFO] Mahasiswa tidak ditemukan." << endl;
            } else {
                cout << "\n--- Detail Mahasiswa ---" << endl;
                cout << "NIM   : " << P->info.nim << endl;
                cout << "Nama  : " << P->info.nama << endl;
                cout << "Prodi : " << P->info.prodi << endl;
                cout << "SKS   : " << P->info.sksDiambil << "/" << P->info.maksSks
                     << " (Min: " << P->info.minSks << ")" << endl;
                if (isSksPenuh(P)) {
                    cout << "Status: SKS sudah penuh." << endl;
                }
                cout << "Mata Kuliah Diambil:" << endl;
                printChild(P);
            }

        } else if (pilihan == 5) {
            string nim, kode, semester;
            cout << "NIM Mahasiswa : "; getline(cin, nim);
            cout << "Kode Matkul   : "; getline(cin, kode);
            cout << "Semester      : "; getline(cin, semester);

            prosesEnroll(LM, LK, nim, kode, semester);

        } else if (pilihan == 6) {
            string nim, kode;
            cout << "NIM Mahasiswa : "; getline(cin, nim);
            cout << "Kode Matkul   : "; getline(cin, kode);

            adrMhs P = findParent(LM, nim);
            if (P == NULL) {
                cout << "[GAGAL] Mahasiswa tidak ditemukan." << endl;
            } else if (deleteChild(P, kode)) {
                cout << "[BERHASIL] Enrollment dibatalkan (SKS mahasiswa & kuota MK diperbarui)." << endl;
            } else {
                cout << "[GAGAL] Mahasiswa tidak mengambil mata kuliah " << kode << "." << endl;
            }

        } else if (pilihan == 7) {
            printMhs(LM);

        } else if (pilihan == 8) {
            printAll(LM);

        } else if (pilihan == 0) {
            cout << "Kembali ke Menu Utama..." << endl;

        } else {
            cout << "[PERINGATAN] Pilihan menu tidak valid." << endl;
        }

    } while (pilihan != 0);
}

// ==================== SUB-MENU MATA KULIAH ====================
void menuMatkul(ListMK &LK, ListMhs &LM) {
    int pilihan;
    do {
        cout << "\n=================== MENU MATA KULIAH ===================" << endl;
        cout << "1. Tambah Mata Kuliah (Master MK)" << endl;
        cout << "2. Edit Data Mata Kuliah" << endl;
        cout << "3. Hapus Mata Kuliah (Hapus MK + Bersihkan Enroll)" << endl;
        cout << "4. Cari Mata Kuliah" << endl;
        cout << "5. Tampilkan Daftar Mata Kuliah & Kuota" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "========================================================" << endl;
        cout << "Pilih menu: ";
        pilihan = bacaPilihan();

        if (pilihan == 1) {
            Matkul mk;
            cout << "Kode MK   : "; getline(cin, mk.kode);
            cout << "Nama MK   : "; getline(cin, mk.nama);
            cout << "SKS       : "; cin >> mk.sks;
            cout << "Kuota     : "; cin >> mk.kuota;
            mk.terisi = 0;

            if (tambahMk(LK, mk)) {
                cout << "[BERHASIL] Mata kuliah berhasil ditambahkan." << endl;
            } else {
                cout << "[GAGAL] Kode MK " << mk.kode << " sudah ada!" << endl;
            }

        } else if (pilihan == 2) {
            string kode;
            cout << "Masukkan Kode MK yang akan diedit: ";
            getline(cin, kode);

            adrMK M = findMk(LK, kode);
            if (M == NULL) {
                cout << "[GAGAL] Mata kuliah tidak ditemukan." << endl;
            } else {
                Matkul dataBaru = M->info;
                cout << "Nama MK Baru (" << M->info.nama << ") : "; getline(cin, dataBaru.nama);
                cout << "SKS Baru (" << M->info.sks << ")        : "; cin >> dataBaru.sks;
                cout << "Kuota Baru (" << M->info.kuota << ", terisi " << M->info.terisi << "): ";
                cin >> dataBaru.kuota;

                if (editMk(LK, kode, dataBaru)) {
                    cout << "[BERHASIL] Data mata kuliah diperbarui." << endl;
                } else {
                    cout << "[GAGAL] Kuota baru tidak boleh < peserta terisi (" << M->info.terisi
                         << ") dan SKS tidak bisa diubah jika sudah ada peserta!" << endl;
                }
            }

        } else if (pilihan == 3) {
            string kode;
            cout << "Masukkan Kode MK yang akan dihapus: ";
            getline(cin, kode);

            if (hapusMk(LK, LM, kode)) {
                cout << "[BERHASIL] Mata kuliah dihapus & enrollment terkait di semua mahasiswa dibersihkan." << endl;
            } else {
                cout << "[GAGAL] Mata kuliah tidak ditemukan." << endl;
            }

        } else if (pilihan == 4) {
            string kode;
            cout << "Masukkan Kode MK yang dicari: ";
            getline(cin, kode);

            adrMK M = findMk(LK, kode);
            if (M == NULL) {
                cout << "[INFO] Mata kuliah tidak ditemukan." << endl;
            } else {
                cout << "\n--- Detail Mata Kuliah ---" << endl;
                cout << "Kode   : " << M->info.kode << endl;
                cout << "Nama   : " << M->info.nama << endl;
                cout << "SKS    : " << M->info.sks << endl;
                cout << "Kuota  : " << M->info.terisi << "/" << M->info.kuota
                     << (isMkPenuh(M) ? " [PENUH]" : "") << endl;
            }

        } else if (pilihan == 5) {
            printMk(LK);

        } else if (pilihan == 0) {
            cout << "Kembali ke Menu Utama..." << endl;

        } else {
            cout << "[PERINGATAN] Pilihan menu tidak valid." << endl;
        }

    } while (pilihan != 0);
}

// ==================== MENU UTAMA ====================
int main() {
    ListMhs LM;
    ListMK LK;

    createParent(LM);
    createListMK(LK);

    int pilihan;
    do {
        cout << "\n====================== MENU UTAMA ======================" << endl;
        cout << "1. Mahasiswa" << endl;
        cout << "2. Mata Kuliah" << endl;
        cout << "0. Keluar" << endl;
        cout << "========================================================" << endl;
        cout << "Pilih menu: ";
        pilihan = bacaPilihan();

        if (pilihan == 1) {
            menuMahasiswa(LM, LK);
        } else if (pilihan == 2) {
            menuMatkul(LK, LM);
        } else if (pilihan == 0) {
            cout << "Program selesai. Terima kasih!" << endl;
        } else {
            cout << "[PERINGATAN] Pilihan menu tidak valid." << endl;
        }

    } while (pilihan != 0);

    return 0;
}