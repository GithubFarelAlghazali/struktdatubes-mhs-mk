#include "adt.h"
const StatusEnroll ENROLL_SKS_PENUH = ENROLL_SKS_LEBIH;

void createParent(ListMhs &L) {
    L.first = NULL;
}

adrMhs alokasiParent(Mahasiswa mhs) {
    adrMhs P = new elmMahasiswa;
    P->info = mhs;
    P->info.sksDiambil = 0;    
    P->firstEnroll = NULL;    
    P->next = NULL;
    return P;
}

bool insertParent(ListMhs &L, Mahasiswa mhs) {
    if (findParent(L, mhs.nim) != NULL) return false;   

    adrMhs P = alokasiParent(mhs);
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrMhs Q = L.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = P;                                    
    }
    return true;
}

bool deleteParent(ListMhs &L, string nim) {
    adrMhs prev = NULL, P = L.first;
    while (P != NULL && P->info.nim != nim) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) return false;

    while (P->firstEnroll != NULL) {
        adrEnroll E = P->firstEnroll;
        P->firstEnroll = E->next;
        E->matkul->info.terisi--;
        P->info.sksDiambil -= E->matkul->info.sks;
        delete E;
    }

    if (prev == NULL) L.first = P->next;
    else              prev->next = P->next;
    delete P;
    return true;
}

adrMhs findParent(ListMhs L, string nim) {
    adrMhs P = L.first;
    while (P != NULL) {
        if (P->info.nim == nim) return P;
        P = P->next;
    }
    return NULL;
}

bool editMhs(ListMhs &L, string nim, Mahasiswa dataBaru) {
    adrMhs P = findParent(L, nim);
    if (P == NULL) return false;
    if (dataBaru.maksSks < P->info.sksDiambil) return false;
    if (dataBaru.minSks > dataBaru.maksSks)    return false;

    P->info.nama    = dataBaru.nama;
    P->info.prodi   = dataBaru.prodi;
    P->info.maksSks = dataBaru.maksSks;
    P->info.minSks  = dataBaru.minSks;
    return true;
}

void printMhs(ListMhs L) {
    if (isEmpty(L)) {
        cout << "(data mahasiswa kosong)" << endl;
        return;
    }
    int no = 1;
    for (adrMhs P = L.first; P != NULL; P = P->next) {
        cout << no++ << ". " << P->info.nim << " | " << P->info.nama
             << " | " << P->info.prodi
             << " | SKS " << P->info.sksDiambil << "/" << P->info.maksSks
             << " (min " << P->info.minSks << ")" << endl;
    }
}


void createListMK(ListMK &L) {
    L.first = NULL;
}

adrMK alokasiMK(Matkul mk) {
    adrMK M = new elmMatkul;
    M->info = mk;
    M->info.terisi = 0;         
    M->next = NULL;
    return M;
}

bool tambahMk(ListMK &L, Matkul mkBaru) {
    if (findMk(L, mkBaru.kode) != NULL) return false;  

    adrMK M = alokasiMK(mkBaru);
    if (L.first == NULL) {
        L.first = M;
    } else {
        adrMK Q = L.first;
        while (Q->next != NULL) Q = Q->next;
        Q->next = M;
    }
    return true;
}

bool hapusMk(ListMK &LK, ListMhs &LM, string kode) {
    adrMK prev = NULL, M = LK.first;
    while (M != NULL && M->info.kode != kode) {
        prev = M;
        M = M->next;
    }
    if (M == NULL) return false;

    for (adrMhs P = LM.first; P != NULL; P = P->next) {
        deleteChild(P, kode);   
    }

    // lepas node matkul
    if (prev == NULL) LK.first = M->next;
    else              prev->next = M->next;
    delete M;
    return true;
}

adrMK findMk(ListMK L, string kode) {
    adrMK M = L.first;
    while (M != NULL) {
        if (M->info.kode == kode) return M;
        M = M->next;
    }
    return NULL;
}

bool editMk(ListMK &L, string kode, Matkul dataBaru) {
    adrMK M = findMk(L, kode);
    if (M == NULL) return false;
    if (dataBaru.kuota < M->info.terisi) return false;   

    if (dataBaru.sks != M->info.sks && M->info.terisi > 0) return false;

    M->info.nama  = dataBaru.nama;
    M->info.sks   = dataBaru.sks;
    M->info.kuota = dataBaru.kuota;
    return true;
}

void printMk(ListMK L) {
    if (isEmpty(L)) {
        cout << "(data matkul kosong)" << endl;
        return;
    }
    int no = 1;
    for (adrMK M = L.first; M != NULL; M = M->next) {
        cout << no++ << ". " << M->info.kode << " | " << M->info.nama
             << " | " << M->info.sks << " SKS"
             << " | terisi " << M->info.terisi << "/" << M->info.kuota
             << (isMkPenuh(M) ? "  [PENUH]" : "") << endl;
    }
}


adrEnroll alokasiChild(adrMK mk, string semester) {
    adrEnroll E = new elmEnroll;
    E->matkul = mk;
    E->semester = semester;
    E->next = NULL;
    return E;
}

StatusEnroll insertChild(adrMhs P, adrMK M, string semester) {
    if (findChild(P, M->info.kode) != NULL)                    return ENROLL_DUPLIKAT;
    if (isMkPenuh(M))                                          return ENROLL_KUOTA_PENUH;
    if (isSksPenuh(P))                                         return ENROLL_SKS_PENUH;
    if (P->info.sksDiambil + M->info.sks > P->info.maksSks)    return ENROLL_SKS_LEBIH;

    adrEnroll E = alokasiChild(M, semester);
    if (P->firstEnroll == NULL) {
        P->firstEnroll = E;
    } else {
        adrEnroll Q = P->firstEnroll;
        while (Q->next != NULL) Q = Q->next;
        Q->next = E;
    }
    M->info.terisi++;
    P->info.sksDiambil += M->info.sks;
    return ENROLL_OK;
}

bool deleteChild(adrMhs P, string kodeMk) {
    adrEnroll prev = NULL, E = P->firstEnroll;
    while (E != NULL && E->matkul->info.kode != kodeMk) {
        prev = E;
        E = E->next;
    }
    if (E == NULL) return false;

    if (prev == NULL) P->firstEnroll = E->next;
    else              prev->next = E->next;

    E->matkul->info.terisi--;
    P->info.sksDiambil -= E->matkul->info.sks;
    delete E;
    return true;
}

adrEnroll findChild(adrMhs P, string kodeMk) {
    adrEnroll E = P->firstEnroll;
    while (E != NULL) {
        if (E->matkul->info.kode == kodeMk) return E;
        E = E->next;
    }
    return NULL;
}

void printChild(adrMhs P) {
    if (isEmpty(P)) {
        cout << "   (belum mengambil matkul)" << endl;
        return;
    }
    for (adrEnroll E = P->firstEnroll; E != NULL; E = E->next) {
        cout << "   - " << E->matkul->info.kode << " | " << E->matkul->info.nama
             << " | " << E->matkul->info.sks << " SKS"
             << " | semester " << E->semester << endl;
    }
}


bool isEmpty(ListMhs L)  { return L.first == NULL; }
bool isEmpty(ListMK L)   { return L.first == NULL; }
bool isEmpty(adrMhs P)   { return P->firstEnroll == NULL; }

bool isMkPenuh(adrMK mk)  { return mk->info.terisi >= mk->info.kuota; }
bool isSksPenuh(adrMhs P) { return P->info.sksDiambil >= P->info.maksSks; }

void printAll(ListMhs L) {
    if (isEmpty(L)) {
        cout << "(data mahasiswa kosong)" << endl;
        return;
    }
    for (adrMhs P = L.first; P != NULL; P = P->next) {
        cout << P->info.nim << " | " << P->info.nama << " | " << P->info.prodi
             << " | SKS " << P->info.sksDiambil << "/" << P->info.maksSks;
        if (P->info.sksDiambil < P->info.minSks) {
            cout << "  [!] di bawah minimum (" << P->info.minSks << " SKS)";
        }
        cout << endl;
        printChild(P);
        cout << endl;
    }
}