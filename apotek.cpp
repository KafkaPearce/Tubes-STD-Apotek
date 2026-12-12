#include "apotek.h"

//list obat
void createListObat(ListObat* L) {

    if (L != nullptr) {
        L->first = nullptr;
    }
}

ObatPtr alokasiObat(string& kode, string& nama, int harga, int stok) {

    ObatPtr P = new ObatNode;
    P->info.kode = kode;
    P->info.nama = nama;
    P->info.harga = harga;
    P->info.stok = stok;
    P->next = nullptr;
    return P;
}

void insertObat(ListObat* L, Obat data) {

    if (L != nullptr) {
        ObatPtr obatbaru = alokasiObat(data.kode, data.nama, data.harga, data.stok);
        if (L->first == nullptr) {
            L->first = obatbaru;
        } else {
            ObatPtr Q = L->first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = obatbaru;
        }
    }
}

ObatPtr searchObat(ListObat L, string& kode) {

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

void updateStokObat(ListObat* L, string& kode, int peubahStock) {

    if (L != nullptr) {
        ObatPtr target = searchObat(*L, kode);
        if (target != nullptr) {
            target->info.stok = target->info.stok + peubahStock;
        }
    }
}

void tampilkanSemuaObat(ListObat L) {

    ObatPtr P = L.first;
    cout << "=== DAFTAR OBAT ===" << endl;
    if (P == nullptr) {
        cout << "(Kosong)" << endl;
    } else {
        while (P != nullptr) {
            cout << "Kode: " << P->info.kode
                 << " | Nama: " << P->info.nama
                 << " | Harga: " << P->info.harga
                 << " | Stok: " << P->info.stok << endl;
            P = P->next;
        }
    }
}

//list resep
void createListResep(ListResep* L) {

    if (L != nullptr) {
        L->first = nullptr;
    }
}

ResepPtr alokasiResep(string& nomor, string& namaPasien, string& dokter) {

    ResepPtr P = new ResepNode;
    P->info.nomor = nomor;
    P->info.namaPasien = namaPasien;
    P->info.dokter = dokter;
    P->next = nullptr;
    return P;
}

void insertResep(ListResep* L, Resep data) {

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

ResepPtr searchResep(ListResep L, string& nomor) {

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

    ResepPtr P = L.first;
    cout << "=== DAFTAR RESEP ===" << endl;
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

//relasi

void createListRelasi(ListRelasi* L) {

    if (L != nullptr) {
        L->first = nullptr;
    }
}

RelasiPtr alokasiRelasi(string& nomorResep, string& kodeObat, string& dosis, int jumlah) {

    RelasiPtr P = new RelasiNode;
    P->nomorResep = nomorResep;
    P->kodeObat = kodeObat;
    P->dosis = dosis;
    P->jumlah = jumlah;
    P->next = nullptr;
    return P;
}

void insertRelasi(ListRelasi* L, string& nomorResep, string& kodeObat, string& dosis, int jumlah) {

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

int hitungRelasiObat(ListRelasi L, string& kodeObat) {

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

void tampilkanRelasiResep(ListRelasi L, string& nomorResep) {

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

    RelasiPtr P = L.first;
    cout << "=== DAFTAR RELASI RESEP - OBAT ===" << endl;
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

//fungsionalitas khusus

int tebusResep(ListResep* resep, ListRelasi* relasi, ListObat* obat, string& nomorResep) {

    int hasil = 0;
    if (resep != nullptr && relasi != nullptr && obat != nullptr) {
        if (searchResep(*resep, nomorResep) == nullptr) {
            cout << "Gagal: resep " << nomorResep << " tidak ditemukan" << endl;
        } else {
            bool cukup = true;
            bool adaItem = false;
            RelasiPtr P = relasi->first;
            while (P != nullptr) {
                if (P->nomorResep == nomorResep) {
                    adaItem = true;
                    ObatPtr O = searchObat(*obat, P->kodeObat);
                    if (O == nullptr) {
                        cout << "Gagal: obat " << P->kodeObat << " tidak terdaftar" << endl;
                        cukup = false;
                    } else if (O->info.stok < P->jumlah) {
                        cout << "Gagal: stok " << O->info.nama << " tidak cukup (stok "
                             << O->info.stok << ", butuh " << P->jumlah << ")" << endl;
                        cukup = false;
                    }
                }
                P = P->next;
            }

            if (!adaItem) {
                cout << "Gagal: resep " << nomorResep << " tidak berisi obat" << endl;
            } else if (cukup) {
                P = relasi->first;
                while (P != nullptr) {
                    if (P->nomorResep == nomorResep) {
                        updateStokObat(obat, P->kodeObat, -P->jumlah);
                    }
                    P = P->next;
                }
                cout << "Resep " << nomorResep << " berhasil ditebus" << endl;
                hasil = 1;
            }
        }
    }
    return hasil;
}

void obatPalingSeringDiresepkan(ListRelasi relasi, ListObat obat) {

    int maks = 0;
    ObatPtr P = obat.first;
    while (P != nullptr) {
        int n = hitungRelasiObat(relasi, P->info.kode);
        if (n > maks) {
            maks = n;
        }
        P = P->next;
    }

    cout << "=== OBAT PALING SERING DIRESEPKAN ===" << endl;
    if (maks == 0) {
        cout << "(Belum ada obat yang diresepkan)" << endl;
    } else {
        P = obat.first;
        while (P != nullptr) {
            if (hitungRelasiObat(relasi, P->info.kode) == maks) {
                cout << "- " << P->info.kode << " (" << P->info.nama << "): "
                     << maks << " resep" << endl;
            }
            P = P->next;
        }
    }
}

//batch

// Tanggal disimpan sebagai time_t = jumlah detik sejak 1 Jan 1970 00:00.
// time_t bisa langsung dibandingkan dengan < > ==, jadi cocok jadi key BST.

time_t waktuSekarang() {

    return time(nullptr);
}

time_t buatTanggal(int hari, int bulan, int tahun) {

    // obat masih berlaku sampai akhir hari kadaluarsanya (23:59:59)
    tm t = {};
    t.tm_mday = hari;
    t.tm_mon  = bulan - 1;
    t.tm_year = tahun - 1900;
    t.tm_hour = 23;
    t.tm_min  = 59;
    t.tm_sec  = 59;
    t.tm_isdst = -1;

    // mktime menormalkan tanggal (31 Feb -> awal Maret); kalau berubah, tanggal tidak ada
    time_t hasil = mktime(&t);
    if (hasil != -1) {
        if (t.tm_mday != hari || t.tm_mon != bulan - 1 || t.tm_year != tahun - 1900) {
            hasil = -1;
        }
    }
    return hasil;
}

bool tanggalValid(int hari, int bulan, int tahun) {

    return buatTanggal(hari, bulan, tahun) != -1;
}

int selisihHari(time_t dari, time_t ke) {

    double detik = difftime(ke, dari);
    return (int)(detik / 86400.0);
}

void cetakTanggal(time_t waktu) {

    tm* t = localtime(&waktu);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y", t);
    cout << buffer;
}

void cetakWaktu(time_t waktu) {

    tm* t = localtime(&waktu);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", t);
    cout << buffer;
}

//BST

BatchNode* alokasiBatch(string& kodeObat, time_t tglKadaluarsa, int stok) {

    BatchNode* batchbaru = new BatchNode;
    batchbaru->kodeObat = kodeObat;
    batchbaru->tglKadaluarsa = tglKadaluarsa;
    batchbaru->stok = stok;
    batchbaru->left = nullptr;
    batchbaru->right = nullptr;
    return batchbaru;
}

void insertBatch(TreeBatch* root, BatchNode* node) {

    if (root != nullptr && node != nullptr) {
        if (*root == nullptr) {
            *root = node;
        } else if (node->tglKadaluarsa < (*root)->tglKadaluarsa) {
            insertBatch(&(*root)->left, node);
        } else {
            insertBatch(&(*root)->right, node);
        }
    }
}

BatchNode* searchBatch(TreeBatch root, time_t tglKadaluarsa) {

    TreeBatch P = root;
    BatchNode* hasil = nullptr;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->tglKadaluarsa == tglKadaluarsa) {
            hasil = P;
            found = true;
        } else if (tglKadaluarsa < P->tglKadaluarsa) {
            P = P->left;
        } else {
            P = P->right;
        }
    }
    return hasil;
}

void tampilkanBatchSebelumTanggal(TreeBatch root, time_t tanggal) {

    if (root != nullptr) {
        tampilkanBatchSebelumTanggal(root->left, tanggal);
        if (root->tglKadaluarsa < tanggal) {
            cout << "- Obat: " << root->kodeObat << " | Exp: ";
            cetakTanggal(root->tglKadaluarsa);
            cout << " | Stok: " << root->stok << endl;
            tampilkanBatchSebelumTanggal(root->right, tanggal);
        }
    }
}

void hapusBatchKadaluarsa(TreeBatch* root, time_t tanggalBatasi) {

    if (root != nullptr && *root != nullptr) {
        hapusBatchKadaluarsa(&(*root)->left, tanggalBatasi);
        if ((*root)->tglKadaluarsa < tanggalBatasi) {
            TreeBatch hapus = *root;
            *root = hapus->right;
            delete hapus;
            hapusBatchKadaluarsa(root, tanggalBatasi);
        }
    }
}

void inorderBatch(TreeBatch root) {

    if (root != nullptr) {
        inorderBatch(root->left);
        time_t sekarang = waktuSekarang();
        cout << "- Obat: " << root->kodeObat << " | Exp: ";
        cetakTanggal(root->tglKadaluarsa);
        cout << " | Stok: " << root->stok;
        if (root->tglKadaluarsa < sekarang) {
            int lalu = selisihHari(root->tglKadaluarsa, sekarang) + 1;
            cout << " | SUDAH KADALUARSA (" << lalu << " hari lalu)";
        } else {
            int sisa = selisihHari(sekarang, root->tglKadaluarsa);
            if (sisa == 0) {
                cout << " | Kadaluarsa HARI INI";
            } else {
                cout << " | Sisa " << sisa << " hari";
            }
        }
        cout << endl;
        inorderBatch(root->right);
    }
}

void tampilkanSemuaBatch(TreeBatch root) {

    cout << "=== DAFTAR BATCH OBAT (BST) ==="<<endl;
    if (root == nullptr) {
        cout << "(Kosong)"<<endl;
    } else {
        inorderBatch(root);
    }
}
