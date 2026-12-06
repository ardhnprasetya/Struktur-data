#include <iostream>
#include <string>
using namespace std;

// MLL Tipe B: Parent = Ancaman, Child = Aset, Relasi = Insiden
// Catatan input: ketik tanpa spasi (contoh: SQL_Injection)

/* ---------- Tipe data ---------- */
struct Ancaman { string id, nama; int risiko; };
struct Aset    { string id, layanan; int pengguna; };
struct Insiden { string status; float jam; };

typedef struct ElmAncaman *adrAncaman;
typedef struct ElmAset *adrAset;
typedef struct ElmInsiden *adrInsiden;

struct ElmAncaman { Ancaman info; adrAncaman next; };
struct ElmAset    { Aset info;    adrAset next; };
struct ElmInsiden {
    Insiden info;
    adrAncaman ancaman;   // pointer ke parent
    adrAset aset;         // pointer ke child
    adrInsiden next;
};

struct ListAncaman { adrAncaman first; };
struct ListAset    { adrAset first; };
struct ListInsiden { adrInsiden first; };

/* ---------- Membuat element ---------- */
adrAncaman createElmAncaman(Ancaman x) {
    adrAncaman p = new ElmAncaman;
    p->info = x;
    p->next = NULL;
    return p;
}
adrAset createElmAset(Aset x) {
    adrAset c = new ElmAset;
    c->info = x;
    c->next = NULL;
    return c;
}
adrInsiden createElmInsiden(Insiden x, adrAncaman p, adrAset c) {
    adrInsiden r = new ElmInsiden;
    r->info = x;
    r->ancaman = p;
    r->aset = c;
    r->next = NULL;
    return r;
}

/* ---------- Insert last (a, b, c) ---------- */
void insertLastAncaman(ListAncaman &L, adrAncaman p) {
    if (L.first == NULL) L.first = p;
    else {
        adrAncaman q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}
void insertLastAset(ListAset &L, adrAset c) {
    if (L.first == NULL) L.first = c;
    else {
        adrAset q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = c;
    }
}
void insertLastInsiden(ListInsiden &L, adrInsiden r) {
    if (L.first == NULL) L.first = r;
    else {
        adrInsiden q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
}

/* ---------- Find (g, h, i) ---------- */
adrAncaman findAncaman(ListAncaman L, string id) {
    adrAncaman p = L.first;
    while (p != NULL && p->info.id != id) p = p->next;
    return p;
}
adrAset findAset(ListAset L, string id) {
    adrAset c = L.first;
    while (c != NULL && c->info.id != id) c = c->next;
    return c;
}
adrInsiden findInsiden(ListInsiden L, adrAncaman p, adrAset c) {
    adrInsiden r = L.first;
    while (r != NULL && !(r->ancaman == p && r->aset == c)) r = r->next;
    return r;
}

/* ---------- Delete (d, e, f) ---------- */
// Hapus insiden yang cocok. p = NULL berarti "semua ancaman", c = NULL berarti "semua aset".
// d: hapusInsiden(LI, p, NULL)   e: hapusInsiden(LI, NULL, c)   f: hapusInsiden(LI, p, c)
int hapusInsiden(ListInsiden &L, adrAncaman p, adrAset c) {
    int n = 0;
    adrInsiden r = L.first, prev = NULL;
    while (r != NULL) {
        adrInsiden nxt = r->next;
        if ((p == NULL || r->ancaman == p) && (c == NULL || r->aset == c)) {
            if (prev == NULL) L.first = nxt;
            else prev->next = nxt;
            delete r;
            n++;
        } else {
            prev = r;
        }
        r = nxt;
    }
    return n;
}
// d: hapus ancaman dari list, insiden yang menunjuknya dihapus dulu
int deleteAncaman(ListAncaman &L, ListInsiden &LI, adrAncaman p) {
    int n = hapusInsiden(LI, p, NULL);
    if (L.first == p) L.first = p->next;
    else {
        adrAncaman prev = L.first;
        while (prev->next != p) prev = prev->next;
        prev->next = p->next;
    }
    delete p;
    return n;
}
// e: hapus aset dari list, insiden yang menunjuknya dihapus dulu
int deleteAset(ListAset &L, ListInsiden &LI, adrAset c) {
    int n = hapusInsiden(LI, NULL, c);
    if (L.first == c) L.first = c->next;
    else {
        adrAset prev = L.first;
        while (prev->next != c) prev = prev->next;
        prev->next = c->next;
    }
    delete c;
    return n;
}

/* ---------- Show (j, k, l, + semua insiden) ---------- */
void showAllAncaman(ListAncaman L) {
    if (L.first == NULL) cout << "ListAncaman kosong\n";
    for (adrAncaman p = L.first; p != NULL; p = p->next)
        cout << p->info.id << " | " << p->info.nama << " | risiko " << p->info.risiko << endl;
}
void showAllAset(ListAset L) {
    if (L.first == NULL) cout << "ListAset kosong\n";
    for (adrAset c = L.first; c != NULL; c = c->next)
        cout << c->info.id << " | " << c->info.layanan << " | " << c->info.pengguna << " pengguna\n";
}
void showAsetOfAncaman(ListInsiden L, adrAncaman p) {
    int n = 0;
    for (adrInsiden r = L.first; r != NULL; r = r->next)
        if (r->ancaman == p) {
            cout << r->aset->info.id << " | " << r->aset->info.layanan << " | "
                 << r->info.status << " | " << r->info.jam << " jam\n";
            n++;
        }
    cout << "Jumlah aset terdampak: " << n << endl;
}
void showAllInsiden(ListInsiden L) {
    if (L.first == NULL) cout << "ListInsiden kosong\n";
    for (adrInsiden r = L.first; r != NULL; r = r->next)
        cout << r->ancaman->info.id << " -> " << r->aset->info.id << " | "
             << r->info.status << " | " << r->info.jam << " jam\n";
}

/* ---------- Input angka dengan batas ---------- */
int inputAngka(string pesan, int min, int max) {
    int x;
    cout << pesan;
    cin >> x;
    while (cin.fail() || x < min || x > max) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Masukkan angka " << min << " sampai " << max << ": ";
        cin >> x;
    }
    return x;
}

/* ---------- Main ---------- */
int main() {
    ListAncaman LA; ListAset LS; ListInsiden LI;
    LA.first = NULL; LS.first = NULL; LI.first = NULL;

    int pilih;
    string ida, ids;
    adrAncaman p;
    adrAset c;
    Ancaman a;
    Aset s;
    Insiden i;

    do {
        cout << "\n===== MLL TIPE B: INSIDEN KEAMANAN SIBER =====\n"
             << " 1. Tambah ancaman        2. Tambah aset        3. Tambah insiden\n"
             << " 4. Hapus ancaman         5. Hapus aset         6. Hapus insiden\n"
             << " 7. Cari ancaman          8. Cari aset          9. Cari relasi\n"
             << "10. Tampil semua ancaman 11. Tampil semua aset 12. Tampil aset dari ancaman\n"
             << "13. Tampil semua insiden 14. Isi data contoh    0. Keluar\n";
        pilih = inputAngka("Pilih: ", 0, 14);

        if (pilih == 1) {
            cout << "ID ancaman: "; cin >> a.id;
            if (findAncaman(LA, a.id) != NULL) cout << "Gagal: ID sudah ada\n";
            else {
                cout << "Nama ancaman: "; cin >> a.nama;
                a.risiko = inputAngka("Risiko (1-10): ", 1, 10);
                insertLastAncaman(LA, createElmAncaman(a));
                cout << "Berhasil\n";
            }
        } else if (pilih == 2) {
            cout << "ID aset: "; cin >> s.id;
            if (findAset(LS, s.id) != NULL) cout << "Gagal: ID sudah ada\n";
            else {
                cout << "Nama layanan: "; cin >> s.layanan;
                s.pengguna = inputAngka("Jumlah pengguna: ", 0, 100000000);
                insertLastAset(LS, createElmAset(s));
                cout << "Berhasil\n";
            }
        } else if (pilih == 3) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            cout << "ID aset: ";    cin >> ids; c = findAset(LS, ids);
            if (p == NULL || c == NULL) cout << "Gagal: ancaman atau aset tidak ditemukan\n";
            else if (findInsiden(LI, p, c) != NULL) cout << "Gagal: relasi sudah ada\n";
            else {
                cout << "Status (Open/InProgress/Mitigated): "; cin >> i.status;
                cout << "Waktu penanganan (jam): "; cin >> i.jam;
                if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); i.jam = 0; }
                insertLastInsiden(LI, createElmInsiden(i, p, c));
                cout << "Berhasil\n";
            }
        } else if (pilih == 4) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            if (p == NULL) cout << "Gagal: ancaman tidak ditemukan\n";
            else cout << "Berhasil, " << deleteAncaman(LA, LI, p) << " insiden ikut dihapus\n";
        } else if (pilih == 5) {
            cout << "ID aset: "; cin >> ids; c = findAset(LS, ids);
            if (c == NULL) cout << "Gagal: aset tidak ditemukan\n";
            else cout << "Berhasil, " << deleteAset(LS, LI, c) << " insiden ikut dihapus\n";
        } else if (pilih == 6) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            cout << "ID aset: ";    cin >> ids; c = findAset(LS, ids);
            if (p == NULL || c == NULL) cout << "Gagal: ancaman atau aset tidak ditemukan\n";
            else if (hapusInsiden(LI, p, c) == 0) cout << "Gagal: relasi tidak ada\n";
            else cout << "Berhasil, ancaman dan aset tetap ada\n";
        } else if (pilih == 7) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            if (p == NULL) cout << "Tidak ditemukan\n";
            else cout << p->info.id << " | " << p->info.nama << " | risiko " << p->info.risiko << endl;
        } else if (pilih == 8) {
            cout << "ID aset: "; cin >> ids; c = findAset(LS, ids);
            if (c == NULL) cout << "Tidak ditemukan\n";
            else cout << c->info.id << " | " << c->info.layanan << " | " << c->info.pengguna << " pengguna\n";
        } else if (pilih == 9) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            cout << "ID aset: ";    cin >> ids; c = findAset(LS, ids);
            if (p == NULL || c == NULL) cout << "Ancaman atau aset tidak ditemukan\n";
            else if (findInsiden(LI, p, c) == NULL) cout << "Tidak ada relasi\n";
            else cout << "Ada relasi\n";
        } else if (pilih == 10) {
            showAllAncaman(LA);
        } else if (pilih == 11) {
            showAllAset(LS);
        } else if (pilih == 12) {
            cout << "ID ancaman: "; cin >> ida; p = findAncaman(LA, ida);
            if (p == NULL) cout << "Ancaman tidak ditemukan\n";
            else showAsetOfAncaman(LI, p);
        } else if (pilih == 13) {
            showAllInsiden(LI);
        } else if (pilih == 14) {
            if (LA.first != NULL || LS.first != NULL) cout << "Kosongkan data dulu (hanya untuk list kosong)\n";
            else {
                insertLastAncaman(LA, createElmAncaman({"CVE-2024-01", "SQL_Injection", 9}));
                insertLastAncaman(LA, createElmAncaman({"CVE-2025-14", "LockBit_Ransom", 10}));
                insertLastAncaman(LA, createElmAncaman({"THR-2026-03", "SYN_Flood_DDoS", 7}));
                insertLastAset(LS, createElmAset({"SRV-01", "Portal_Akademik", 12500}));
                insertLastAset(LS, createElmAset({"SRV-02", "DB_Keuangan", 450}));
                insertLastAset(LS, createElmAset({"SRV-03", "Gateway_API", 8200}));
                insertLastInsiden(LI, createElmInsiden({"Mitigated", 3.5f}, findAncaman(LA, "CVE-2024-01"), findAset(LS, "SRV-01")));
                insertLastInsiden(LI, createElmInsiden({"InProgress", 1.5f}, findAncaman(LA, "CVE-2025-14"), findAset(LS, "SRV-03")));
                insertLastInsiden(LI, createElmInsiden({"Open", 0.5f}, findAncaman(LA, "THR-2026-03"), findAset(LS, "SRV-03")));
                cout << "Data contoh dimuat\n";
            }
        }
    } while (pilih != 0);

    cout << "Program selesai\n";
    return 0;
}
