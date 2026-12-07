#ifndef ADT_H_INCLUDED
#define ADT_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;

typedef struct elmMahasiswa *adrMhs;
typedef struct elmMatkul    *adrMK;
typedef struct elmEnroll    *adrEnroll;

struct Mahasiswa{
    string nim, nama, prodi;
    int maksSks, minSks, sksDiambil;
};

struct Matkul{
    string kode, nama;
    int sks, kuota, terisi;
};

struct elmEnroll {
    adrMK matkul;
    string semester;
    adrEnroll next;
};

struct elmMatkul {
    Matkul info;
    adrMK next;
};

struct elmMahasiswa {
    Mahasiswa info;
    adrEnroll firstEnroll;
    adrMhs next;
};

struct ListMhs { adrMhs first; };
struct ListMK  { adrMK first; };

enum StatusEnroll { ENROLL_OK, ENROLL_DUPLIKAT, ENROLL_KUOTA_PENUH, ENROLL_SKS_LEBIH };

// PARENT : Mahasiswa
void createParent(ListMhs &L);
adrMhs alokasiParent(Mahasiswa mhs);
bool insertParent(ListMhs &L, Mahasiswa mhs);
bool deleteParent(ListMhs &L, string nim);
adrMhs findParent(ListMhs L, string nim);
bool editMhs(ListMhs &L, string nim, Mahasiswa dataBaru);
void printMhs(ListMhs L);

// Matkul (list master)
void createListMK(ListMK &L);
adrMK alokasiMK(Matkul mk);
bool tambahMk(ListMK &L, Matkul mkBaru);
bool hapusMk(ListMK &LK, ListMhs &LM, string kode);
adrMK findMk(ListMK L, string kode);
bool editMk(ListMK &L, string kode, Matkul dataBaru);
void printMk(ListMK L);

// CHILD: Enrollment
adrEnroll alokasiChild(adrMK mk, string semester);
StatusEnroll insertChild(adrMhs P, adrMK M, string semester);
bool deleteChild(adrMhs P, string kodeMk);
adrEnroll findChild(adrMhs P, string kodeMk);
void printChild(adrMhs P);

// Pengecekan
bool isEmpty(ListMhs L);
bool isEmpty(ListMK L);
bool isEmpty(adrMhs P);
bool isMkPenuh(adrMK mk);
bool isSksPenuh(adrMhs P);

void printAll(ListMhs L);

#endif // ADT_H_INCLUDED
