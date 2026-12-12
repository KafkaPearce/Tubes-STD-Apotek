#include "apotek.h"

int main()
{
    ListObat obat;
    ListResep resep;
    ListRelasi relasi;
    TreeBatch batch = nullptr;

    createListObat(&obat);
    createListResep(&resep);
    createListRelasi(&relasi);

    cout << "########## UJI LIST OBAT ##########" << endl;
    Obat o;
    o.kode = "OB01"; o.nama = "Paracetamol"; o.harga = 5000;  o.stok = 100; insertObat(&obat, o);
    o.kode = "OB02"; o.nama = "Amoxicillin"; o.harga = 12000; o.stok = 20;  insertObat(&obat, o);
    o.kode = "OB03"; o.nama = "Antasida";    o.harga = 7000;  o.stok = 5;   insertObat(&obat, o);
    tampilkanSemuaObat(obat);

    // alokasiObat dipakai langsung (insertObat juga memanggilnya di dalam)
    string kode = "OB99", nama = "Contoh";
    ObatPtr contoh = alokasiObat(kode, nama, 1000, 1);
    cout << "alokasiObat -> " << contoh->info.kode << " " << contoh->info.nama << endl;
    delete contoh;

    kode = "OB02";
    ObatPtr cari = searchObat(obat, kode);
    if (cari != nullptr) {
        cout << "searchObat(OB02) -> ditemukan: " << cari->info.nama << endl;
    }
    kode = "OB77";
    if (searchObat(obat, kode) == nullptr) {
        cout << "searchObat(OB77) -> tidak ditemukan" << endl;
    }

    kode = "OB01";
    updateStokObat(&obat, kode, -10);
    cout << "updateStokObat(OB01, -10)" << endl;
    tampilkanSemuaObat(obat);

    // ================= 3. LIST RESEP =================
    cout << endl << "########## UJI LIST RESEP ##########" << endl;
    Resep r;
    r.nomor = "R001"; r.namaPasien = "Andi";  r.dokter = "dr. Sari";  insertResep(&resep, r);
    r.nomor = "R002"; r.namaPasien = "Budi";  r.dokter = "dr. Tono";  insertResep(&resep, r);
    r.nomor = "R003"; r.namaPasien = "Citra"; r.dokter = "dr. Sari";  insertResep(&resep, r);
    tampilkanSemuaResep(resep);

    string nomor = "R009", pasien = "Contoh", dokter = "dr. Contoh";
    ResepPtr contohResep = alokasiResep(nomor, pasien, dokter);
    cout << "alokasiResep -> " << contohResep->info.nomor << " " << contohResep->info.namaPasien << endl;
    delete contohResep;

    nomor = "R002";
    ResepPtr cariResep = searchResep(resep, nomor);
    if (cariResep != nullptr) {
        cout << "searchResep(R002) -> pasien: " << cariResep->info.namaPasien << endl;
    }

    // ================= 4. RELASI =================
    cout << endl << "########## UJI RELASI ##########" << endl;
    string nr, ko, dosis;
    nr = "R001"; ko = "OB01"; dosis = "3x1"; insertRelasi(&relasi, nr, ko, dosis, 10);
    nr = "R001"; ko = "OB02"; dosis = "2x1"; insertRelasi(&relasi, nr, ko, dosis, 5);
    nr = "R002"; ko = "OB01"; dosis = "3x1"; insertRelasi(&relasi, nr, ko, dosis, 6);
    nr = "R003"; ko = "OB01"; dosis = "1x1"; insertRelasi(&relasi, nr, ko, dosis, 2);
    nr = "R003"; ko = "OB03"; dosis = "3x1"; insertRelasi(&relasi, nr, ko, dosis, 10); // stok OB03 cuma 5
    tampilkanSemuaRelasi(relasi);

    nr = "R009"; ko = "OB01"; dosis = "1x1";
    RelasiPtr contohRelasi = alokasiRelasi(nr, ko, dosis, 1);
    cout << "alokasiRelasi -> " << contohRelasi->nomorResep << " - " << contohRelasi->kodeObat << endl;
    delete contohRelasi;

    nr = "R001"; ko = "OB02";
    RelasiPtr cariRelasi = searchRelasi(relasi, nr, ko);
    if (cariRelasi != nullptr) {
        cout << "searchRelasi(R001, OB02) -> dosis " << cariRelasi->dosis
             << ", jumlah " << cariRelasi->jumlah << endl;
    }

    ko = "OB01";
    cout << "hitungRelasiObat(OB01) -> " << hitungRelasiObat(relasi, ko) << " resep" << endl;

    nr = "R001";
    tampilkanRelasiResep(relasi, nr);
    nr = "R002";
    tampilkanRelasiResep(relasi, nr);

    // ================= 5. TEBUS RESEP =================
    cout << endl << "########## UJI TEBUS RESEP ##########" << endl;
    int hasilTebus;
    nr = "R001";
    cout << "[tebus R001, stok cukup]" << endl;
    hasilTebus = tebusResep(&resep, &relasi, &obat, nr);
    cout << "hasil = " << hasilTebus << endl;
    nr = "R003";
    cout << "[tebus R003, stok OB03 kurang]" << endl;
    hasilTebus = tebusResep(&resep, &relasi, &obat, nr);
    cout << "hasil = " << hasilTebus << endl;
    nr = "R404";
    cout << "[tebus R404, resep tidak ada]" << endl;
    hasilTebus = tebusResep(&resep, &relasi, &obat, nr);
    cout << "hasil = " << hasilTebus << endl;
    tampilkanSemuaObat(obat);

    // ================= 6. OBAT PALING SERING =================
    cout << endl;
    obatPalingSeringDiresepkan(relasi, obat);

    // ================= 7. HELPER TANGGAL =================
    cout << endl << "########## UJI TANGGAL ##########" << endl;
    time_t sekarang = waktuSekarang();
    cout << "waktuSekarang -> ";
    cetakWaktu(sekarang);
    cout << " (time_t = " << (long long)sekarang << " detik sejak 1-1-1970)" << endl;

    time_t akhirTahun = buatTanggal(31, 12, 2026);
    cout << "buatTanggal(31, 12, 2026) -> ";
    cetakWaktu(akhirTahun);
    cout << endl;
    cout << "tanggalValid(29, 2, 2024) -> " << tanggalValid(29, 2, 2024) << endl;
    cout << "tanggalValid(29, 2, 2025) -> " << tanggalValid(29, 2, 2025) << endl;
    cout << "selisihHari(1-1-2026, 31-12-2026) -> "
         << selisihHari(buatTanggal(1, 1, 2026), akhirTahun) << endl;
    cout << "selisihHari(sekarang, 31-12-2026) -> "
         << selisihHari(sekarang, akhirTahun) << endl;

    // ================= 8. BATCH (BST) =================
    cout << endl << "########## UJI BATCH (BST) ##########" << endl;
    tm* hariIni = localtime(&sekarang);      // pecah waktu sekarang jadi hari/bulan/tahun
    time_t expHariIni = buatTanggal(hariIni->tm_mday, hariIni->tm_mon + 1, hariIni->tm_year + 1900);

    ko = "OB01"; insertBatch(&batch, alokasiBatch(ko, buatTanggal(1, 3, 2027), 50));
    ko = "OB02"; insertBatch(&batch, alokasiBatch(ko, buatTanggal(15, 1, 2026), 20));   // sudah lewat
    ko = "OB03"; insertBatch(&batch, alokasiBatch(ko, buatTanggal(30, 12, 2026), 10));
    ko = "OB01"; insertBatch(&batch, alokasiBatch(ko, buatTanggal(1, 10, 2026), 30));   // sudah lewat
    ko = "OB02"; insertBatch(&batch, alokasiBatch(ko, buatTanggal(20, 5, 2028), 40));
    ko = "OB03"; insertBatch(&batch, alokasiBatch(ko, expHariIni, 15));                 // habis hari ini

    if (!tanggalValid(29, 2, 2025)) {
        cout << "Batch dengan tanggal 29-02-2025 ditolak (tanggal tidak valid)" << endl;
    }

    tampilkanSemuaBatch(batch);
    cout << "-- inorderBatch langsung:" << endl;
    inorderBatch(batch);

    BatchNode* cariBatch = searchBatch(batch, buatTanggal(30, 12, 2026));
    if (cariBatch != nullptr) {
        cout << "searchBatch(30-12-2026) -> " << cariBatch->kodeObat
             << ", stok " << cariBatch->stok << endl;
    }
    if (searchBatch(batch, buatTanggal(1, 1, 2099)) == nullptr) {
        cout << "searchBatch(01-01-2099) -> tidak ditemukan" << endl;
    }

    cout << "-- batch yang kadaluarsa sebelum 01-01-2027:" << endl;
    tampilkanBatchSebelumTanggal(batch, buatTanggal(1, 1, 2027));

    cout << "-- hapusBatchKadaluarsa (batas = waktu sekarang):" << endl;
    hapusBatchKadaluarsa(&batch, sekarang);
    tampilkanSemuaBatch(batch);

    return 0;
}
