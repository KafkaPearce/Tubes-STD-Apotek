Topik 14 — Resep dan Stok Obat Apotek (MLL-02)
Deskripsi. Apotek melayani resep yang berisi banyak obat, dan satu obat dapat muncul di
banyak resep.
Struktur data. Parent: Resep (nomor resep, nama pasien, dokter penulis). Child: Obat
(kode, nama, harga, stok). Relasi: list relasi terpisah (dosis, jumlah). BST: Batch obat
dengan key tanggal kedaluwarsa (format YYYYMMDD).
Fungsionalitas khusus.
1. Menebus resep: mengurangi stok obat dan menolak bila stok tidak cukup.
2. Menampilkan batch obat yang akan kedaluwarsa sebelum tanggal tertentu.
3. Menghapus batch obat yang sudah kedaluwarsa dari BST.
4. Menampilkan obat yang paling sering diresepkan.
Fungsionalitas saran (opsional).
Peringatan stok di bawah batas minimum.
Saran obat pengganti dengan kategori sama bila stok habis.
Laporan penjualan obat per periode.