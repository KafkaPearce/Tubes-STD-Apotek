#ifndef APOTEK_H_INCLUDED
#define APOTEK_H_INCLUDED

#include <iostream>
#include <ctime>

using namespace std;

struct Obat {
    string kode;
    string nama;
    int harga;
    int stok;
};

struct Resep {
    string nomor;
    string namaPasien;
    string dokter;
};

typedef struct RelasiNode *RelasiPtr;

struct RelasiNode {
    string nomorResep;
    string kodeObat;
    string dosis;
    int jumlah;
    RelasiPtr next;
};


struct ListRelasi {
    RelasiPtr first;
};

typedef struct ObatNode *ObatPtr;

struct ObatNode {
    Obat info;
    ObatPtr next;
};


struct ListObat {
    ObatPtr first;
};

typedef struct ResepNode *ResepPtr;

struct ResepNode {
    Resep info;
    ResepPtr next;
};


struct ListResep {
    ResepPtr first;
};


typedef struct BatchNode *TreeBatch;

struct BatchNode {
    string kodeObat;
    time_t tglKadaluarsa;
    int stok;
    TreeBatch left;
    TreeBatch right;
};

void createListObat(ListObat *L);
void createListResep(ListResep *L);
void createListRelasi(ListRelasi *L);
ObatPtr alokasiObat( string &kode,  string &nama, int harga, int stok);
void insertObat(ListObat *L, Obat data);
ObatPtr searchObat(ListObat L, string &kode);
void updateStokObat(ListObat *L, string &kode, int delta);
void tampilkanSemuaObat(ListObat L);
ResepPtr alokasiResep( string &nomor,  string &namaPasien,  string &dokter);
void insertResep(ListResep *L, Resep data);
ResepPtr searchResep(ListResep L, string &nomor);
void tampilkanSemuaResep(ListResep L);
RelasiPtr alokasiRelasi( string &nomorResep,  string &kodeObat, string &dosis, int jumlah);
void insertRelasi(ListRelasi *L, string &nomorResep,  string &kodeObat,  string &dosis, int jumlah);
RelasiPtr searchRelasi(ListRelasi L, string &nomorResep,  string &kodeObat);
int hitungRelasiObat(ListRelasi L, string &kodeObat);
void tampilkanRelasiResep(ListRelasi L, string &nomorResep);
void tampilkanSemuaRelasi(ListRelasi L);
//batch
time_t waktuSekarang();
time_t buatTanggal(int hari, int bulan, int tahun);
bool tanggalValid(int hari, int bulan, int tahun);
int selisihHari(time_t dari, time_t ke);
void cetakTanggal(time_t waktu);
void cetakWaktu(time_t waktu);
BatchNode *alokasiBatch( string &kodeObat, time_t tglKadaluarsa, int stok);
void insertBatch(TreeBatch *root, BatchNode *node);
BatchNode *searchBatch(TreeBatch root, time_t tglKadaluarsa);
void tampilkanBatchSebelumTanggal(TreeBatch root, time_t tanggal);
void hapusBatchKadaluarsa(TreeBatch* root, time_t tanggalBatasi);
void inorderBatch(TreeBatch root);
void tampilkanSemuaBatch(TreeBatch root);
int tebusResep(ListResep* resep, ListRelasi* relasi, ListObat* obat,  string& nomorResep);
void obatPalingSeringDiresepkan(ListRelasi relasi, ListObat obat);

#endif /* APOTEK_H_INCLUDED */
