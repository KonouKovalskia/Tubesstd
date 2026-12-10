#include "MLL.h"

string toLowerStr(string s) {
    for (size_t i = 0; i < s.length(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

string toUpperStr(string s) {
    for (size_t i = 0; i < s.length(); i++) s[i] = toupper((unsigned char)s[i]);
    return s;
}

string inputWajib(string prompt) {
    string s = "";
    while (s == "") {
        cout << prompt;
        if (!getline(cin, s)) return "";
        while (s != "" && (s[0] == ' ' || s[0] == '\t')) s.erase(0, 1);
        while (s != "" && (s[s.length() - 1] == ' ' || s[s.length() - 1] == '\t' || s[s.length() - 1] == '\r')) s.erase(s.length() - 1);
        if (s == "") cout << "Input tidak boleh kosong." << endl;
    }
    return s;
}

int inputInt(string prompt) {
    while (true) {
        string s = inputWajib(prompt);
        if (!cin) return -1;
        bool valid = s.length() <= 9;
        int hasil = 0;
        for (size_t i = 0; i < s.length(); i++) {
            if (isdigit((unsigned char)s[i])) hasil = hasil * 10 + (s[i] - '0');
            else valid = false;
        }
        if (valid) return hasil;
        cout << "Input harus berupa angka bulat positif." << endl;
    }
}

bool konfirmasi(string prompt) {
    return toUpperStr(inputWajib(prompt + " (y/n): ")) == "Y";
}

char inputTim() {
    while (true) {
        string s = toUpperStr(inputWajib("Tim (H = home / A = away): "));
        if (!cin) return 'H';
        if (s == "H" || s == "A") return s[0];
        cout << "Pilih H atau A." << endl;
    }
}

void createList(ListPertandingan &L) { L.first = Nil; }
bool isEmpty(ListPertandingan L) { return L.first == Nil; }
string namaTim(adrPertandingan P, char tim) {
    if (tim == 'H') return P->info.timHome;
    return P->info.timAway;
}

int hitungJumlahPemain(adrPertandingan P) {
    int n = 0;
    for (adrPemain C = P->lPemain.first; C != Nil; C = C->next) n++;
    return n;
}

int hitungJenisKejadian(adrPemain C, string jenis) {
    int n = 0;
    for (adrKejadian K = C->lKejadian.first; K != Nil; K = K->next) {
        if (K->info.jenis == jenis) n++;
    }
    return n;
}

void hitungSkor(adrPertandingan P, int &skorHome, int &skorAway) {
    skorHome = skorAway = 0;
    if (P == Nil) return;
    for (adrPemain C = P->lPemain.first; C != Nil; C = C->next) {
        int gol = hitungJenisKejadian(C, GOL), bd = hitungJenisKejadian(C, GOL_BUNUH_DIRI);
        if (C->info.tim == 'H') {
            skorHome = skorHome + gol;
            skorAway = skorAway + bd;
        } else {
            skorAway = skorAway + gol;
            skorHome = skorHome + bd;
        }
    }
}

int menitKeluar(adrPemain C) {
    int kuning = 0;
    for (adrKejadian K = C->lKejadian.first; K != Nil; K = K->next) {
        if (K->info.jenis == KARTU_MERAH) return K->info.menit;
        if (K->info.jenis == KARTU_KUNING) {
            kuning++;
            if (kuning == 2) return K->info.menit;
        }
    }
    return -1;
}

adrPertandingan createParent(infoPertandingan data) {
    adrPertandingan P = new elmPertandingan;
    P->info = data;
    P->lPemain.first = Nil;
    P->next = Nil;
    return P;
}

bool insertParent(ListPertandingan &L, adrPertandingan P) {
    if (findParent(L, P->info.idMatch) != Nil) {
        cout << "Gagal: ID " << P->info.idMatch << " sudah digunakan." << endl;
        return false;
    }
    if (toLowerStr(P->info.timHome) == toLowerStr(P->info.timAway)) {
        cout << "Gagal: tim home dan tim away tidak boleh sama." << endl;
        return false;
    }
    if (isEmpty(L)) L.first = P;
    else {
        adrPertandingan Q = L.first;
        while (Q->next != Nil) Q = Q->next;
        Q->next = P;
    }
    return true;
}

void dealokasiPemain(adrPemain C) {
    while (C->lKejadian.first != Nil) {
        adrKejadian h = C->lKejadian.first;
        C->lKejadian.first = h->next;
        delete h;
    }
    delete C;
}

void deleteParent(ListPertandingan &L, adrPertandingan P) {
    if (isEmpty(L) || P == Nil) return;
    if (P == L.first) L.first = P->next;
    else {
        adrPertandingan Prec = L.first;
        while (Prec != Nil && Prec->next != P) Prec = Prec->next;
        if (Prec == Nil) return;
        Prec->next = P->next;
    }
    while (P->lPemain.first != Nil) {
        adrPemain h = P->lPemain.first;
        P->lPemain.first = h->next;
        dealokasiPemain(h);
    }
    delete P;
}

adrPertandingan findParent(ListPertandingan L, string idMatch) {
    string key = toLowerStr(idMatch);
    for (adrPertandingan P = L.first; P != Nil; P = P->next)
        if (toLowerStr(P->info.idMatch) == key) return P;
    return Nil;
}

void printSatuParent(adrPertandingan P) {
    if (P == Nil) return;
    int h, a;
    hitungSkor(P, h, a);
    cout << "[" << P->info.idMatch << "] " << P->info.timHome << " " << h << " - " << a << " " << P->info.timAway
         << " | Stadion: " << P->info.stadion << " | Pemain: " << hitungJumlahPemain(P) << endl;
}

void printParent(ListPertandingan L) {
    if (isEmpty(L)) { cout << "Belum ada data pertandingan." << endl; return; }
    cout << "=== DAFTAR PERTANDINGAN ===" << endl;
    int no = 1;
    for (adrPertandingan P = L.first; P != Nil; P = P->next) {
        cout << no++ << ". "; printSatuParent(P);
    }
}

void printParentTim(ListPertandingan L, string tim) {
    string t = toLowerStr(tim);
    int no = 0;
    for (adrPertandingan P = L.first; P != Nil; P = P->next) {
        if (toLowerStr(P->info.timHome) == t || toLowerStr(P->info.timAway) == t) {
            cout << ++no << ". "; printSatuParent(P);
        }
    }
    if (no == 0) cout << "Tim " << tim << " tidak ditemukan di pertandingan manapun." << endl;
}

adrPemain createChild(infoPemain data) {
    adrPemain C = new elmPemain;
    C->info = data;
    C->lKejadian.first = Nil;
    C->next = Nil;
    return C;
}

bool insertChild(adrPertandingan P, adrPemain C) {
    if (P == Nil || findChild(P, C->info.tim, C->info.noPunggung) != Nil) {
        cout << "Gagal: nomor #" << C->info.noPunggung << " di tim tersebut sudah terdaftar." << endl;
        return false;
    }
    if (P->lPemain.first == Nil) P->lPemain.first = C;
    else {
        adrPemain Q = P->lPemain.first;
        while (Q->next != Nil) Q = Q->next;
        Q->next = C;
    }
    return true;
}

int hitungKejadianTimMenit(adrPertandingan P, char tim, int menit, string jenis) {
    int n = 0;
    for (adrPemain Q = P->lPemain.first; Q != Nil; Q = Q->next)
        if (Q->info.tim == tim)
            for (adrKejadian K = Q->lKejadian.first; K != Nil; K = K->next)
                if (K->info.jenis == jenis && K->info.menit == menit) n++;
    return n;
}

bool adaGolRekan(adrPertandingan P, adrPemain C, int menit) {
    for (adrPemain Q = P->lPemain.first; Q != Nil; Q = Q->next)
        if (Q != C && Q->info.tim == C->info.tim)
            for (adrKejadian K = Q->lKejadian.first; K != Nil; K = K->next)
                if (K->info.jenis == GOL && K->info.menit == menit) return true;
    return false;
}

void lepasKejadian(adrPemain C, adrKejadian K) {
    if (C->lKejadian.first == K) C->lKejadian.first = K->next;
    else {
        adrKejadian Prec = C->lKejadian.first;
        while (Prec != Nil && Prec->next != K) Prec = Prec->next;
        if (Prec != Nil) Prec->next = K->next;
    }
    K->next = Nil;
}

int rapikanAssist(adrPertandingan P) {
    int n = 0;
    for (int tahap = 1; tahap <= 2; tahap++) {
        for (adrPemain C = P->lPemain.first; C != Nil; C = C->next) {
            adrKejadian K = C->lKejadian.first;
            while (K != Nil) {
                adrKejadian nextK = K->next;
                bool hapus = false;
                if (K->info.jenis == ASSIST && tahap == 1) {
                    hapus = !adaGolRekan(P, C, K->info.menit);
                } else if (K->info.jenis == ASSIST && tahap == 2) {
                    hapus = hitungKejadianTimMenit(P, C->info.tim, K->info.menit, ASSIST) >
                            hitungKejadianTimMenit(P, C->info.tim, K->info.menit, GOL);
                }
                if (hapus) {
                    lepasKejadian(C, K);
                    delete K;
                    n++;
                }
                K = nextK;
            }
        }
    }
    return n;
}

int deleteChild(adrPertandingan P, adrPemain C) {
    if (P == Nil || C == Nil || P->lPemain.first == Nil) return -1;
    if (P->lPemain.first == C) P->lPemain.first = C->next;
    else {
        adrPemain Prec = P->lPemain.first;
        while (Prec != Nil && Prec->next != C) Prec = Prec->next;
        if (Prec == Nil) return -1;
        Prec->next = C->next;
    }
    dealokasiPemain(C);
    return rapikanAssist(P);
}

adrPemain findChild(adrPertandingan P, char tim, int noPunggung) {
    for (adrPemain C = P->lPemain.first; C != Nil; C = C->next) {
        if (C->info.tim == tim && C->info.noPunggung == noPunggung) return C;
    }
    return Nil;
}

adrPemain findChildNama(adrPertandingan P, string nama, int ke) {
    string n = toLowerStr(nama);
    int no = 0;
    for (adrPemain C = P->lPemain.first; C != Nil; C = C->next) {
        if (toLowerStr(C->info.nama) == n) {
            no++;
            if (no == ke) return C;
        }
    }
    return Nil;
}

adrPemain pilihPemainNama(adrPertandingan P, string nama) {
    int jumlah = 0;
    adrPemain C = findChildNama(P, nama, 1);
    while (C != Nil) {
        jumlah++;
        cout << "  " << jumlah << ". [" << C->info.tim << "] #" << C->info.noPunggung << " " << C->info.nama
             << " - " << namaTim(P, C->info.tim) << endl;
        C = findChildNama(P, nama, jumlah + 1);
    }
    if (jumlah <= 1) return findChildNama(P, nama, 1);
    return findChildNama(P, nama, inputInt("Ada beberapa pemain dengan nama ini, pilih nomor: "));
}

void printChild(adrPertandingan P) {
    if (P == Nil) return;
    cout << "Pemain pada [" << P->info.idMatch << "] " << P->info.timHome << " vs " << P->info.timAway << ":" << endl;
    if (P->lPemain.first == Nil) { cout << "  (belum ada pemain)" << endl; return; }
    int no = 1;
    for (adrPemain C = P->lPemain.first; C != Nil; C = C->next) {
        cout << "  " << no++ << ". [" << C->info.tim << "] #" << C->info.noPunggung << " "
             << C->info.nama << " (" << C->info.posisi << ") - " << namaTim(P, C->info.tim)
             << " | G:" << hitungJenisKejadian(C, GOL) << " A:" << hitungJenisKejadian(C, ASSIST)
             << " K:" << hitungJenisKejadian(C, KARTU_KUNING) << " M:" << hitungJenisKejadian(C, KARTU_MERAH);
        if (menitKeluar(C) != -1) cout << " [KELUAR " << menitKeluar(C) << "']";
        cout << endl;
    }
}

adrKejadian createKejadian(infoKejadian data) {
    adrKejadian K = new elmKejadian;
    K->info = data;
    K->next = Nil;
    return K;
}

void insertKejadian(adrPemain C, adrKejadian K) {
    if (C == Nil || K == Nil) return;
    if (C->lKejadian.first == Nil || K->info.menit < C->lKejadian.first->info.menit) {
        K->next = C->lKejadian.first;
        C->lKejadian.first = K;
    } else {
        adrKejadian Prec = C->lKejadian.first;
        while (Prec->next != Nil && Prec->next->info.menit <= K->info.menit) Prec = Prec->next;
        K->next = Prec->next;
        Prec->next = K;
    }
}

int deleteKejadian(adrPertandingan P, adrPemain C, adrKejadian K) {
    if (P == Nil || C == Nil || K == Nil) return -1;
    lepasKejadian(C, K);
    delete K;
    return rapikanAssist(P);
}

adrKejadian findKejadian(adrPemain C, int menit, string jenis) {
    for (adrKejadian K = C->lKejadian.first; K != Nil; K = K->next) {
        if (K->info.menit == menit && K->info.jenis == jenis) return K;
    }
    return Nil;
}

adrKejadian findKejadianKe(adrPemain C, int urutan) {
    if (C == Nil || urutan < 1) return Nil;
    adrKejadian K = C->lKejadian.first;
    for (int i = 1; K != Nil && i < urutan; i++) K = K->next;
    return K;
}

void printKejadian(adrPemain C) {
    if (C == Nil || C->lKejadian.first == Nil) { cout << "     (belum ada kejadian)" << endl; return; }
    int no = 1, kuning = 0;
    for (adrKejadian K = C->lKejadian.first; K != Nil; K = K->next) {
        cout << "     " << no++ << ". " << K->info.menit << "' " << K->info.jenis;
        if (K->info.jenis == KARTU_KUNING) {
            kuning++;
            if (kuning == 2) cout << " (kedua, keluar)";
        }
        cout << endl;
    }
}

bool tambahKejadian(adrPertandingan P, adrPemain C, infoKejadian d) {
    if (d.menit < 1 || d.menit > 90) { cout << "Ditolak: menit harus 1..90." << endl; return false; }
    if (findKejadian(C, d.menit, d.jenis) != Nil) { cout << "Ditolak: kejadian kembar di menit sama." << endl; return false; }
    int keluar = menitKeluar(C);
    if (keluar != -1 && d.menit > keluar) { cout << "Ditolak: pemain sudah keluar menit " << keluar << "'." << endl; return false; }
    if (d.jenis == KARTU_MERAH && hitungJenisKejadian(C, KARTU_MERAH) >= 1) { cout << "Ditolak: sudah kartu merah." << endl; return false; }
    if (d.jenis == KARTU_KUNING && hitungJenisKejadian(C, KARTU_KUNING) >= 2) { cout << "Ditolak: sudah 2 kartu kuning." << endl; return false; }
    if (d.jenis == ASSIST) {
        if (!adaGolRekan(P, C, d.menit)) { cout << "Ditolak: butuh gol rekan setim di menit yang sama." << endl; return false; }
        if (hitungKejadianTimMenit(P, C->info.tim, d.menit, ASSIST) >= hitungKejadianTimMenit(P, C->info.tim, d.menit, GOL)) {
            cout << "Ditolak: gol pada menit ini sudah memiliki assist." << endl; return false;
        }
    }
    adrKejadian baru = createKejadian(d);
    insertKejadian(C, baru);
    keluar = menitKeluar(C);
    if (keluar != -1) {
        for (adrKejadian K = C->lKejadian.first; K != Nil; K = K->next) {
            if (K->info.menit > keluar) {
                lepasKejadian(C, baru); delete baru;
                cout << "Ditolak: kartu ini bentrok dengan kejadian setelah menit keluar." << endl;
                return false;
            }
        }
    }
    cout << "Kejadian " << d.jenis << " " << d.menit << "' ditambahkan." << endl;
    printSatuParent(P);
    return true;
}

void printAll(ListPertandingan L) {
    if (isEmpty(L)) { cout << "Multi Linked List kosong." << endl; return; }
    for (adrPertandingan P = L.first; P != Nil; P = P->next) {
        cout << "==================================================" << endl;
        printSatuParent(P);
        if (P->lPemain.first == Nil) cout << "  (belum ada pemain)" << endl;
        for (adrPemain C = P->lPemain.first; C != Nil; C = C->next) {
            cout << "  [" << C->info.tim << "] #" << C->info.noPunggung << " " << C->info.nama
                 << " (" << C->info.posisi << ") - " << namaTim(P, C->info.tim) << endl;
            printKejadian(C);
        }
    }
    cout << "==================================================" << endl;
}

void printRelasiParentChild(ListPertandingan L) {
    if (isEmpty(L)) { cout << "Belum ada data pertandingan." << endl; return; }
    for (adrPertandingan P = L.first; P != Nil; P = P->next) printChild(P);
}

void printLaporanPertandingan(adrPertandingan P) {
    if (P == Nil) return;
    printSatuParent(P);
    for (adrPemain C = P->lPemain.first; C != Nil; C = C->next) {
        if (C->lKejadian.first != Nil) {
            cout << "  - " << C->info.nama << " (" << namaTim(P, C->info.tim) << "):" << endl;
            printKejadian(C);
        }
    }
}

void printTopScorer(adrPertandingan P) {
    if (P == Nil) return;
    int maks = 0;
    for (adrPemain C = P->lPemain.first; C != Nil; C = C->next)
        if (hitungJenisKejadian(C, GOL) > maks) maks = hitungJenisKejadian(C, GOL);
    if (maks == 0) { cout << "Belum ada gol di pertandingan ini." << endl; return; }
    cout << "Top scorer (" << maks << " gol):" << endl;
    for (adrPemain C = P->lPemain.first; C != Nil; C = C->next)
        if (hitungJenisKejadian(C, GOL) == maks)
            cout << "  - " << C->info.nama << " (#" << C->info.noPunggung << ", " << namaTim(P, C->info.tim) << ")" << endl;
}

void printTimeline(adrPertandingan P) {
    if (P == Nil) return;
    bool ada = false;
    for (int m = 1; m <= 90; m++) {
        for (adrPemain C = P->lPemain.first; C != Nil; C = C->next) {
            for (adrKejadian K = C->lKejadian.first; K != Nil; K = K->next) {
                if (K->info.menit == m) {
                    cout << "  " << m << "' " << K->info.jenis << " - " << C->info.nama
                         << " (#" << C->info.noPunggung << ", " << namaTim(P, C->info.tim) << ")" << endl;
                    ada = true;
                }
            }
        }
    }
    if (!ada) cout << "Belum ada kejadian di pertandingan ini." << endl;
}

void cariPemainSemuaPertandingan(ListPertandingan L, string nama, string tim, int noPunggung) {
    if (isEmpty(L)) { cout << "Belum ada data pertandingan." << endl; return; }
    int jumlahMain = 0, gol = 0, assist = 0, kuning = 0, merah = 0;
    string tLow = toLowerStr(tim), nLow = toLowerStr(nama);
    for (adrPertandingan P = L.first; P != Nil; P = P->next) {
        adrPemain C = Nil;
        if (toLowerStr(P->info.timHome) == tLow) C = findChild(P, 'H', noPunggung);
        else if (toLowerStr(P->info.timAway) == tLow) C = findChild(P, 'A', noPunggung);
        if (C != Nil && toLowerStr(C->info.nama) == nLow) {
            int g = hitungJenisKejadian(C, GOL), a = hitungJenisKejadian(C, ASSIST),
                k = hitungJenisKejadian(C, KARTU_KUNING), m = hitungJenisKejadian(C, KARTU_MERAH);
            cout << "  [" << P->info.idMatch << "] " << P->info.timHome << " vs " << P->info.timAway
                 << " | G:" << g << " A:" << a << " K:" << k << " M:" << m << endl;
            jumlahMain++; gol += g; assist += a; kuning += k; merah += m;
        }
    }
    if (jumlahMain == 0) cout << "Pemain tidak ditemukan di tim tersebut." << endl;
    else cout << "TOTAL: " << jumlahMain << " match, " << gol << " gol, " << assist << " assist, "
              << kuning << " kuning, " << merah << " merah." << endl;
}

int kunciPemain(adrPemain C) {
    if (C->info.tim == 'H') return C->info.noPunggung;
    return 100 + C->info.noPunggung;
}

void insertTree(adrTree &root, adrPemain C) {
    if (root == Nil) {
        root = new elmTree;
        root->info = C;
        root->left = Nil;
        root->right = Nil;
    } else if (kunciPemain(C) < kunciPemain(root->info)) {
        insertTree(root->left, C);
    } else {
        insertTree(root->right, C);
    }
}

void inOrder(adrPertandingan P, adrTree root) {
    if (root != Nil) {
        inOrder(P, root->left);
        adrPemain C = root->info;
        cout << "  [" << C->info.tim << "] #" << C->info.noPunggung << " " << C->info.nama
             << " (" << C->info.posisi << ") - " << namaTim(P, C->info.tim) << endl;
        inOrder(P, root->right);
    }
}

void hapusTree(adrTree &root) {
    if (root != Nil) {
        hapusTree(root->left);
        hapusTree(root->right);
        delete root;
        root = Nil;
    }
}

void printPemainUrut(adrPertandingan P) {
    if (P == Nil) return;
    if (P->lPemain.first == Nil) { cout << "Belum ada pemain." << endl; return; }
    adrTree root = Nil;
    for (adrPemain C = P->lPemain.first; C != Nil; C = C->next) insertTree(root, C);
    cout << "Pemain urut nomor punggung (Home lalu Away):" << endl;
    inOrder(P, root);
    hapusTree(root);
}

void hapusSemua(ListPertandingan &L) {
    while (!isEmpty(L)) deleteParent(L, L.first);
}

adrPertandingan pilihPertandingan(ListPertandingan L) {
    if (isEmpty(L)) { cout << "Belum ada data pertandingan." << endl; return Nil; }
    string id = toUpperStr(inputWajib("ID pertandingan: "));
    adrPertandingan P = findParent(L, id);
    if (P == Nil) cout << "Pertandingan " << id << " tidak ditemukan." << endl;
    return P;
}

adrPemain pilihPemain(adrPertandingan P, bool tampilkan) {
    if (P->lPemain.first == Nil) { cout << "Belum ada pemain." << endl; return Nil; }
    if (tampilkan) printChild(P);
    char tim = inputTim();
    int no = inputInt("No punggung: ");
    adrPemain C = findChild(P, tim, no);
    if (C == Nil) cout << "Pemain tidak ditemukan." << endl;
    return C;
}

void tambahMatchDefault(ListPertandingan &L, string id, string home, string away, string stadion) {
    infoPertandingan d;
    d.idMatch = id;
    d.timHome = home;
    d.timAway = away;
    d.stadion = stadion;
    insertParent(L, createParent(d));
}

void tambahPemainDefault(ListPertandingan L, string id, char tim, int no, string nama, string posisi) {
    infoPemain d;
    d.tim = tim;
    d.noPunggung = no;
    d.nama = nama;
    d.posisi = posisi;
    insertChild(findParent(L, id), createChild(d));
}

void isiDataDefault(ListPertandingan &L) {
    tambahMatchDefault(L, "M01", "Manchester United", "Tottenham Hotspur", "Old Trafford");
    tambahMatchDefault(L, "M02", "Manchester City", "Liverpool", "Etihad Stadium");
    tambahMatchDefault(L, "M03", "Arsenal", "Chelsea", "Emirates Stadium");
    tambahPemainDefault(L, "M01", 'H', 1, "Senne Lammens", "GK");
    tambahPemainDefault(L, "M01", 'H', 8, "Bruno Fernandes", "MF");
    tambahPemainDefault(L, "M01", 'A', 1, "Guglielmo Vicario", "GK");
    tambahPemainDefault(L, "M01", 'A', 19, "Dominic Solanke", "FW");
    tambahPemainDefault(L, "M02", 'H', 9, "Erling Haaland", "FW");
    tambahPemainDefault(L, "M02", 'H', 16, "Rodri", "MF");
    tambahPemainDefault(L, "M02", 'A', 1, "Alisson Becker", "GK");
    tambahPemainDefault(L, "M02", 'A', 11, "Mohamed Salah", "FW");
    tambahPemainDefault(L, "M03", 'H', 7, "Bukayo Saka", "FW");
    tambahPemainDefault(L, "M03", 'H', 41, "Declan Rice", "MF");
    tambahPemainDefault(L, "M03", 'A', 10, "Cole Palmer", "MF");
    tambahPemainDefault(L, "M03", 'A', 24, "Reece James", "DF");
}

void menuTambahPertandingan(ListPertandingan &L) {
    infoPertandingan d;
    d.idMatch = toUpperStr(inputWajib("ID pertandingan: "));
    d.timHome = inputWajib("Tim home: ");
    d.timAway = inputWajib("Tim away: ");
    d.stadion = inputWajib("Stadion: ");
    adrPertandingan P = createParent(d);
    if (insertParent(L, P)) cout << "Pertandingan " << d.idMatch << " ditambahkan." << endl;
    else delete P;
}

void menuCariPertandingan(ListPertandingan L) {
    if (isEmpty(L)) { cout << "Belum ada data." << endl; return; }
    int p = inputInt("Cari by (1. ID / 2. Nama tim): ");
    if (p == 1) { adrPertandingan P = pilihPertandingan(L); if (P != Nil) printSatuParent(P); }
    else if (p == 2) printParentTim(L, inputWajib("Nama tim: "));
    else cout << "Pilihan tidak valid." << endl;
}

void menuHapusPertandingan(ListPertandingan &L) {
    adrPertandingan P = pilihPertandingan(L);
    if (P == Nil) return;
    printSatuParent(P);
    if (konfirmasi("Hapus pertandingan ini beserta seluruh datanya?")) {
        deleteParent(L, P); cout << "Pertandingan dihapus." << endl;
    }
}

void menuTambahPemain(ListPertandingan &L) {
    adrPertandingan P = pilihPertandingan(L);
    if (P == Nil) return;
    infoPemain d;
    d.tim = inputTim();
    d.noPunggung = inputInt("No punggung (1-99): ");
    if (d.noPunggung < 1 || d.noPunggung > 99) { cout << "Nomor harus 1..99." << endl; return; }
    d.nama = inputWajib("Nama pemain: ");
    d.posisi = toUpperStr(inputWajib("Posisi (GK/DF/MF/FW): "));
    if (d.posisi != "GK" && d.posisi != "DF" && d.posisi != "MF" && d.posisi != "FW") {
        cout << "Posisi tidak valid." << endl; return;
    }
    adrPemain C = createChild(d);
    if (insertChild(P, C)) cout << d.nama << " ditambahkan ke " << namaTim(P, d.tim) << "." << endl;
    else delete C;
}

void menuCariPemain(ListPertandingan L) {
    adrPertandingan P = pilihPertandingan(L);
    if (P == Nil) return;
    if (P->lPemain.first == Nil) { cout << "Belum ada pemain." << endl; return; }
    int p = inputInt("Cari by (1. Tim & No / 2. Nama): ");
    adrPemain C = Nil;
    if (p == 1) {
        C = pilihPemain(P, false);
        if (C == Nil) return;
    } else if (p == 2) {
        C = pilihPemainNama(P, inputWajib("Nama: "));
        if (C == Nil) { cout << "Pemain tidak ditemukan." << endl; return; }
    } else {
        cout << "Pilihan tidak valid." << endl;
        return;
    }
    cout << "[" << C->info.tim << "] #" << C->info.noPunggung << " " << C->info.nama << " (" << C->info.posisi << ")" << endl;
    printKejadian(C);
}

void menuHapusPemain(ListPertandingan &L) {
    adrPertandingan P = pilihPertandingan(L);
    if (P == Nil) return;
    adrPemain C = pilihPemain(P, true);
    if (C == Nil || !konfirmasi("Hapus " + C->info.nama + "?")) return;
    int ass = deleteChild(P, C);
    cout << "Pemain dihapus.";
    if (ass > 0) cout << " (" << ass << " assist ikut terhapus)";
    cout << endl;
    printSatuParent(P);
}

void menuTambahKejadian(ListPertandingan &L) {
    adrPertandingan P = pilihPertandingan(L);
    if (P == Nil) return;
    adrPemain C = pilihPemain(P, true);
    if (C == Nil) return;
    int menit = inputInt("Menit (1-90): ");
    cout << "1.Gol  2.Assist  3.Kartu Kuning  4.Kartu Merah  5.Gol Bunuh Diri" << endl;
    int j = inputInt("Jenis (1-5): ");
    string jenis[] = {GOL, ASSIST, KARTU_KUNING, KARTU_MERAH, GOL_BUNUH_DIRI};
    if (j < 1 || j > 5) { cout << "Pilihan tidak valid." << endl; return; }
    infoKejadian d;
    d.menit = menit;
    d.jenis = jenis[j - 1];
    tambahKejadian(P, C, d);
}

void menuHapusKejadian(ListPertandingan &L) {
    adrPertandingan P = pilihPertandingan(L);
    if (P == Nil) return;
    adrPemain C = pilihPemain(P, true);
    if (C == Nil) return;
    printKejadian(C);
    if (C->lKejadian.first == Nil) return;
    adrKejadian K = findKejadianKe(C, inputInt("Nomor urut kejadian: "));
    if (K == Nil) { cout << "Nomor urut tidak valid." << endl; return; }
    int ass = deleteKejadian(P, C, K);
    cout << "Kejadian dihapus.";
    if (ass > 0) cout << " (" << ass << " assist ikut terhapus)";
    cout << endl;
    printSatuParent(P);
}

void menuRekapPemain(ListPertandingan L) {
    string nama = inputWajib("Nama pemain: "), tim = inputWajib("Nama tim: ");
    int no = inputInt("No punggung (1-99): ");
    if (no >= 1 && no <= 99) cariPemainSemuaPertandingan(L, nama, tim, no);
    else cout << "Nomor punggung tidak valid." << endl;
}

void tampilMenu() {
    cout << "\n+=== FOOTBALL MATCH CENTER (MLL) ===+"
         << "\n| 1. Tambah pertandingan            |"
         << "\n| 2. Daftar pertandingan (Parent)   |"
         << "\n| 3. Cari pertandingan              |"
         << "\n| 4. Hapus pertandingan             |"
         << "\n| 5. Tambah pemain (Child)          |"
         << "\n| 6. Daftar pemain pada match       |"
         << "\n| 7. Cari pemain                    |"
         << "\n| 8. Hapus pemain                   |"
         << "\n| 9. Tambah kejadian (Grandchild)   |"
         << "\n|10. Hapus kejadian                 |"
         << "\n|11. Show relasi Parent - Child     |"
         << "\n|12. Tampilkan semua (printAll)     |"
         << "\n|13. Laporan pertandingan           |"
         << "\n|14. Timeline pertandingan          |"
         << "\n|15. Top scorer pertandingan        |"
         << "\n|16. Rekap pemain semua match       |"
         << "\n|17. Pemain urut no punggung (BST)  |"
         << "\n| 0. Keluar                         |"
         << "\n+===================================+\n";
}
