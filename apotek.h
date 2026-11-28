#ifndef APOTEK_H_INCLUDED
#define APOTEK_H_INCLUDED

#include <iostream>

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


struct RelasiNode {
    string nomorResep;
    string kodeObat;
    string dosis;
    int jumlah;       
    RelasiPtr next;   
};

typedef RelasiNode* RelasiPtr;

struct ListRelasi {
    RelasiPtr first;
};


struct ObatNode {
    Obat info;
    ObatPtr next;    
};

typedef ObatNode* ObatPtr;

struct ListObat {
    ObatPtr first;
};


struct ResepNode {
    Resep info;
    ResepPtr next;     
};

typedef ResepNode* ResepPtr;

struct ListResep {
    ResepPtr first;
};


struct BatchNode {
    string kodeObat;
    int tglKadaluarsa;  
    int stok;            
    TreeBatch left;        
    TreeBatch right;       
};

typedef BatchNode* TreeBatch;

void createListObat(ListObat* L);
void createListResep(ListResep* L);
void createListRelasi(ListRelasi* L);
ObatPtr alokasiObat( string& kode,  string& nama, int harga, int stok);
void insertObat(ListObat* L, Obat data);
ObatPtr searchObat(ListObat L, string& kode);
void updateStokObat(ListObat* L, string& kode, int delta);
void tampilkanSemuaObat(ListObat L);
ResepPtr alokasiResep( string& nomor,  string& namaPasien,  string& dokter);
void insertResep(ListResep* L, Resep data);
ResepPtr searchResep(ListResep L, string& nomor);
void tampilkanSemuaResep(ListResep L);
RelasiPtr alokasiRelasi( string& nomorResep,  string& kodeObat, string& dosis, int jumlah);
void insertRelasi(ListRelasi* L, string& nomorResep,  string& kodeObat,  string& dosis, int jumlah);
RelasiPtr searchRelasi(ListRelasi L, string& nomorResep,  string& kodeObat);
int hitungRelasiObat(ListRelasi L, string& kodeObat);
void tampilkanRelasiResep(ListRelasi L, string& nomorResep);
void tampilkanSemuaRelasi(ListRelasi L);
BatchNode* alokasiBatch( string& kodeObat, int tglKadaluarsa, int stok);
void insertBatch(TreeBatch* root, BatchNode* node);
BatchNode* searchBatch(TreeBatch root, int tglKadaluarsa);
void tampilkanBatchSebelumTanggal(TreeBatch root, int tanggal);
void hapusBatchKadaluarsa(TreeBatch* root, int tanggalBatasi);
void inorderBatch(TreeBatch root);
void tampilkanSemuaBatch(TreeBatch root);
int tebusResep(ListResep* resep, ListRelasi* relasi, ListObat* obat,  string& nomorResep);
void obatPalingSeringDiresepkan(ListRelasi relasi, ListObat obat);

#endif /* APOTEK_H_INCLUDED */
