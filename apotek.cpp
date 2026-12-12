#include "apotek.h"

// ==================== LIST OBAT ====================

void createListObat(ListObat &L) {
    // I.S. ListObat L sembarang
    // F.S. Terbentuk ListObat L kosong (L->first == nullptr)
    if (L != nullptr) {
        L->first = nullptr;
    }
}

ObatPtr alokasiObat(string kode, string nama, int harga, int stok) {
    // I.S. kode, nama, harga, dan stok terdefinisi
    // F.S. Mengembalikan pointer ObatPtr ke node ObatNode baru dengan info terisi dan next = nullptr
    ObatPtr P = new ObatNode;
    P->info.kode = kode;
    P->info.nama = nama;
    P->info.harga = harga;
    P->info.stok = stok;
    P->next = nullptr;
    return P;
}

void insertObat(ListObat &L, Obat data) {
    // I.S. ListObat L dan data Obat terdefinisi
    // F.S. Node obat baru ditambahkan ke akhir ListObat L
    // sudah ada alokasi langsung
    if (L != nullptr) {
        ObatPtr obatbaru = alokasiObat(data.kode, data.nama, data.harga, data.stok);
        if (L->first == nullptr) {
            L->first = baru;
        } else {
            ObatPtr Q = L->first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = obatbaru;
        }
    }
}

ObatPtr searchObat(ListObat L, string kode) {
    // I.S. ListObat L dan kode obat terdefinisi
    // F.S. Mengembalikan ObatPtr yang cocok dengan kode, atau nullptr jika tidak ditemukan
    ObatPtr P = L.first;
    ObatPtr hasil = nullptr;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.kode == kode) {
            hasil = P;
            found = true;
        }
        P = P->next;
    }
    return hasil;
}

void updateStokObat(ListObat &L, string kode, int peubahStock) {
    // I.S. ListObat L, kode obat, dan perubahan stok delta terdefinisi
    // F.S. Jika obat ditemukan, stok bertambah/berkurang sebesar peubah stock
    // untuk mengurangi stock gunakan angka negatif
    if (L != nullptr) {
        ObatPtr target = searchObat(L, kode);
        if (target != nullptr) {
            target->info.stok = target->info.stok + peubahStock;
        }
    }
}

void createListResep(ListResep* L) {
    // I.S. ListResep L sembarang
    // F.S. Terbentuk ListResep L kosong (L->first == nullptr)
    if (L != nullptr) {
        L->first = nullptr;
    }
}

// ==================== LIST RESEP ====================
ResepPtr alokasiResep(string nomor, string namaPasien, string dokter) {
    // I.S. nomor, namaPasien, dan dokter terdefinisi
    // F.S. Mengembalikan ResepPtr ke node ResepNode baru dengan info terisi dan next = nullptr
    ResepPtr P = new ResepNode;
    P->info.nomor = nomor;
    P->info.namaPasien = namaPasien;
    P->info.dokter = dokter;
    P->next = nullptr;
    return P;
}

void insertResep(ListResep &L, Resep data) {
    // I.S. ListResep L dan data Resep terdefinisi
    // F.S. Node resep baru ditambahkan ke akhir ListResep L
    if (L != nullptr) {
        ResepPtr Resepbaru = alokasiResep(data.nomor, data.namaPasien, data.dokter);
        if (L->first == nullptr) {
            L->first = Resepbaru;
        } else {
            ResepPtr Q = L->first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = Resepbaru;
        }
    }
}

ResepPtr searchResep(ListResep L, string nomor) {
    // I.S. ListResep L dan nomor resep terdefinisi
    // F.S. Mengembalikan ResepPtr yang cocok dengan nomor, atau nullptr jika tidak ditemukan
    ResepPtr P = L.first;
    ResepPtr hasil = nullptr;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.nomor == nomor) {
            hasil = P;
            found = true;
        }
        P = P->next;
    }
    return hasil;
}

void tampilkanSemuaResep(ListResep L) {
    // I.S. ListResep L terdefinisi
    // F.S. Seluruh data resep pada L ditampilkan ke layar
    ResepPtr P = L.first;
    cout << "=== DAFTAR RESEP ===\n";
    if (P == nullptr) {
        cout << "(Kosong)"<<endl;
    } else {
        while (P != nullptr) {
            cout << "No. Resep: " << P->info.nomor
                 << " | Pasien: " << P->info.namaPasien
                 << " | Dokter: " << P->info.dokter <<endl;
            P = P->next;
        }
    }
}

// ==================== LIST RELASI ====================

void createListRelasi(ListRelasi* L) {
    // I.S. ListRelasi L sembarang
    // F.S. Terbentuk ListRelasi L kosong (L->first == nullptr)
    if (L != nullptr) {
        L->first = nullptr;
    }
}

RelasiPtr alokasiRelasi(string nomorResep, string kodeObat, string dosis, int jumlah) {
    // I.S. nomorResep, kodeObat, dosis, dan jumlah terdefinisi
    // F.S. Mengembalikan RelasiPtr ke node RelasiNode baru dengan next = nullptr
    RelasiPtr P = new RelasiNode;
    P->nomorResep = nomorResep;
    P->kodeObat = kodeObat;
    P->dosis = dosis;
    P->jumlah = jumlah;
    P->next = nullptr;
    return P;
}

void insertRelasi(ListRelasi &L, string nomorResep, string kodeObat, string dosis, int jumlah) {
    // I.S. ListRelasi L, nomorResep, kodeObat, dosis, dan jumlah terdefinisi
    // F.S. Node relasi baru ditambahkan ke akhir ListRelasi L
    if (L != nullptr) {
        RelasiPtr Relasibaru = alokasiRelasi(nomorResep, kodeObat, dosis, jumlah);
        if (L->first == nullptr) {
            L->first = Relasibaru;
        } else {
            RelasiPtr Q = L->first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = Relasibaru;
        }
    }
}

RelasiPtr searchRelasi(ListRelasi L, string& nomorResep, string& kodeObat) {
    // I.S. ListRelasi L, nomorResep, dan kodeObat terdefinisi
    // F.S. Mengembalikan RelasiPtr yang cocok dengan nomorResep dan kodeObat, atau nullptr jika tidak ada
    RelasiPtr P = L.first;
    RelasiPtr hasil = nullptr;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->nomorResep == nomorResep && P->kodeObat == kodeObat) {
            hasil = P;
            found = true;
        }
        P = P->next;
    }
    return hasil;
}

int hitungRelasiObat(ListRelasi L, string kodeObat) {
    // I.S. ListRelasi L dan kodeObat terdefinisi
    // F.S. Mengembalikan jumlah kemunculan kodeObat pada ListRelasi L
    int total = 0;
    RelasiPtr P = L.first;
    while (P != nullptr) {
        if (P->kodeObat == kodeObat) {
            total = total + 1;
        }
        P = P->next;
    }
    return total;
}

void tampilkanRelasiResep(ListRelasi L, string nomorResep) {
    // I.S. ListRelasi L dan nomorResep terdefinisi
    // F.S. Menampilkan seluruh item relasi (obat, dosis, jumlah) pada nomorResep
    RelasiPtr P = L.first;
    bool found = false;
    cout << "ITEM OBAT PADA RESEP [" << nomorResep << "]"<<endl;
    while (P != nullptr) {
        if (P->nomorResep == nomorResep) {
            cout << "- Kode Obat: " << P->kodeObat
                 << " | Dosis: " << P->dosis
                 << " | Jumlah: " << P->jumlah << endl;
            found = true;
        }
        P = P->next;
    }
    if (!found) {
        cout << "(Tidak ada relasi untuk resep ini)"<<endl;
    }
}

void tampilkanSemuaRelasi(ListRelasi L) {
    // I.S. ListRelasi L terdefinisi
    // F.S. Menampilkan seluruh data relasi pada L ke layar
    RelasiPtr P = L.first;
    cout << "=== DAFTAR RELASI RESEP - OBAT ===\n";
    if (P == nullptr) {
        cout << "(Kosong)"<<endl;
    } else {
        while (P != nullptr) {
            cout << "Resep: " << P->nomorResep
                 << " | Obat: " << P->kodeObat
                 << " | Dosis: " << P->dosis
                 << " | Jumlah: " << P->jumlah <<endl;
            P = P->next;
        }
    }
}

// ==================== BST BATCH ====================

BatchNode alokasiBatch(string kodeObat, int tglKadaluarsa, int stok) {
    // I.S. kodeObat, tglKadaluarsa (YYYYMMDD), dan stok terdefinisi
    // F.S. Mengembalikan BatchNode* baru dengan left = nullptr dan right = nullptr
    BatchNode batchbaru = new BatchNode;
    baru->kodeObat = kodeObat;
    baru->tglKadaluarsa = tglKadaluarsa;
    baru->stok = stok;
    baru->left = nullptr;
    baru->right = nullptr;
    return batchbaru;
}

void inorderBatch(TreeBatch root) {
    // I.S. Akar BST root terdefinisi
    // F.S. Menampilkan seluruh node batch secara in-order (terurut tglKadaluarsa menaik)
    if (root != nullptr) {
        inorderBatch(root->left);
        cout << "- Obat: " << root->kodeObat
             << " | Exp: " << root->tglKadaluarsa
             << " | Stok: " << root->stok <<endl;
        inorderBatch(root->right);
    }
}

void tampilkanSemuaBatch(TreeBatch root) {
    // I.S. Akar BST root terdefinisi
    // F.S. Menampilkan seluruh batch pada BST root ke layar
    cout << "=== DAFTAR BATCH OBAT (BST) ==="<<endl;
    if (root == nullptr) {
        cout << "(Kosong)"<<endl;
    } else {
        inorderBatch(root);
    }
}
