#include <iostream>
#include <string>
using namespace std;

/* ====================================================
   TUBES STRUKTUR DATA - MLL TIPE B (PROGRESS 1 / 40%)
   Kasus  : Sistem Pemantauan & Pemetaan Insiden Keamanan Siber
   Parent : Ancaman (ListAncaman)
   Child  : Aset Server (ListAsetServer)
   Relasi : Insiden (ListInsiden)
   ==================================================== */

/* ---------- Tipe bentukan (info) ---------- */
struct Ancaman {
    string idCVE, nama;
    int tingkatRisiko;          // 1 - 10
};
struct AsetServer {
    string idAset, namaLayanan, divisi;
    int jumlahPengguna;
};
struct Insiden {
    string tglDeteksi, statusMitigasi;
    float waktuPenanganan;      // jam
};

/* ---------- Element & List ---------- */
typedef struct ElmAncaman *adrAncaman;
typedef struct ElmAset *adrAset;
typedef struct ElmInsiden *adrInsiden;

struct ElmAncaman {
    Ancaman info;
    adrAncaman next;
};
struct ElmAset {
    AsetServer info;
    adrAset next;
};
struct ElmInsiden {
    Insiden info;
    adrAncaman ancaman;   // pointer ke parent
    adrAset aset;         // pointer ke child
    adrInsiden next;
};

struct ListAncaman    { adrAncaman first; };
struct ListAsetServer { adrAset first; };
struct ListInsiden    { adrInsiden first; };

/* ====================================================
   BAGIAN 1 : LIST ANCAMAN (PIC X)
   ==================================================== */
void createListAncaman(ListAncaman &L) { L.first = NULL; }

adrAncaman createElmAncaman(Ancaman x) {
    adrAncaman p = new ElmAncaman;
    p->info = x;
    p->next = NULL;
    return p;
}

// (a) Insert ancaman : insert last
void insertLastAncaman(ListAncaman &L, adrAncaman p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrAncaman q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

// (g) Find ancaman berdasarkan ID (kode CVE)
adrAncaman findAncaman(ListAncaman L, string id) {
    adrAncaman p = L.first;
    while (p != NULL) {
        if (p->info.idCVE == id) return p;
        p = p->next;
    }
    return NULL;
}

// (j) Show all ancaman
void showAllAncaman(ListAncaman L) {
    adrAncaman p = L.first;
    if (p == NULL) { cout << "ListAncaman kosong\n"; return; }
    while (p != NULL) {
        cout << p->info.idCVE << " | " << p->info.nama
             << " | risiko " << p->info.tingkatRisiko << endl;
        p = p->next;
    }
}

/* ====================================================
   BAGIAN 2 : LIST ASET SERVER (PIC Y)
   ==================================================== */
void createListAset(ListAsetServer &L) { L.first = NULL; }

adrAset createElmAset(AsetServer x) {
    adrAset c = new ElmAset;
    c->info = x;
    c->next = NULL;
    return c;
}

// (b) Insert aset : insert last
void insertLastAset(ListAsetServer &L, adrAset c) {
    if (L.first == NULL) {
        L.first = c;
    } else {
        adrAset q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = c;
    }
}

// (h) Find aset berdasarkan ID
adrAset findAset(ListAsetServer L, string id) {
    adrAset c = L.first;
    while (c != NULL) {
        if (c->info.idAset == id) return c;
        c = c->next;
    }
    return NULL;
}

// (k) Show all aset
void showAllAset(ListAsetServer L) {
    adrAset c = L.first;
    if (c == NULL) { cout << "ListAsetServer kosong\n"; return; }
    while (c != NULL) {
        cout << c->info.idAset << " | " << c->info.namaLayanan << " | "
             << c->info.divisi << " | " << c->info.jumlahPengguna
             << " pengguna" << endl;
        c = c->next;
    }
}

/* ====================================================
   BAGIAN 3 : LIST INSIDEN / RELASI (PIC Z)
   ==================================================== */
void createListInsiden(ListInsiden &L) { L.first = NULL; }

adrInsiden createElmInsiden(Insiden x, adrAncaman p, adrAset c) {
    adrInsiden r = new ElmInsiden;
    r->info = x;
    r->ancaman = p;
    r->aset = c;
    r->next = NULL;
    return r;
}

// (i) Find relasi antara ancaman dan aset tertentu
adrInsiden findInsiden(ListInsiden L, adrAncaman p, adrAset c) {
    adrInsiden r = L.first;
    while (r != NULL) {
        if (r->ancaman == p && r->aset == c) return r;
        r = r->next;
    }
    return NULL;
}

// (c) Insert insiden : insert last, tolak jika relasi sudah ada
bool insertLastInsiden(ListInsiden &L, adrInsiden r) {
    if (findInsiden(L, r->ancaman, r->aset) != NULL) return false;
    if (L.first == NULL) {
        L.first = r;
    } else {
        adrInsiden q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
    return true;
}

// (l) Show aset terdampak dari ancaman tertentu
void showAsetOfAncaman(ListInsiden L, adrAncaman p) {
    adrInsiden r = L.first;
    bool ada = false;
    while (r != NULL) {
        if (r->ancaman == p) {
            cout << r->aset->info.idAset << " | "
                 << r->aset->info.namaLayanan << endl;
            ada = true;
        }
        r = r->next;
    }
    if (!ada) cout << "Ancaman ini belum menimbulkan insiden\n";
}

/* ====================================================
   MAIN (data dummy untuk uji awal)
   ==================================================== */
int main() {
    ListAncaman LA; ListAsetServer LS; ListInsiden LI;
    createListAncaman(LA);
    createListAset(LS);
    createListInsiden(LI);

    insertLastAncaman(LA, createElmAncaman({"CVE-2024-0001", "Phishing", 6}));
    insertLastAncaman(LA, createElmAncaman({"CVE-2024-0002", "Ransomware", 9}));
    insertLastAset(LS, createElmAset({"SRV-01", "Portal Akademik", "Akademik", 5000}));
    insertLastAset(LS, createElmAset({"SRV-02", "Email Kampus", "UPT TIK", 3200}));

    adrAncaman a = findAncaman(LA, "CVE-2024-0001");
    adrAset s1 = findAset(LS, "SRV-01");
    adrAset s2 = findAset(LS, "SRV-02");
    insertLastInsiden(LI, createElmInsiden({"01-12-2025", "Dalam penanganan", 4.5f}, a, s1));
    insertLastInsiden(LI, createElmInsiden({"02-12-2025", "Selesai", 2.0f}, a, s2));

    cout << "=== Semua Ancaman ===\n";  showAllAncaman(LA);
    cout << "\n=== Semua Aset ===\n";    showAllAset(LS);
    cout << "\n=== Aset terdampak Phishing ===\n"; showAsetOfAncaman(LI, a);
    cout << "\nPhishing & Portal Akademik berelasi? "
         << (findInsiden(LI, a, s1) != NULL ? "Ya" : "Tidak") << endl;
    return 0;
}
