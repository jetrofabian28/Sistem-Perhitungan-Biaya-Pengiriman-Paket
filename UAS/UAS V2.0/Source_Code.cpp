
#include "Paket.h"
#include "PaketReguler.h"
#include "PaketPrioritas.h"
#include "PengirimanManager.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#ifdef NDEBUG
#error "Jangan definisikan NDEBUG karena assert harus aktif."
#endif

using namespace std;

// =====================================================
// FUNGSI PEMBANTU
// =====================================================

bool hampirSama(double a, double b, double toleransi = 0.001) {
    return fabs(a - b) < toleransi;
}

unique_ptr<Paket> buatPaketReguler(
    string nomor = "PKT001",
    string penerima = "Andi",
    string zona = "A",
    double nilai = 100000,
    double berat = 2,
    double panjang = 20,
    double lebar = 15,
    double tinggi = 10,
    bool asuransi = false
) {
    return make_unique<PaketReguler>(
        nomor, penerima, zona, nilai,
        berat, panjang, lebar, tinggi, asuransi
    );
}

unique_ptr<Paket> buatPaketPrioritas(
    string nomor = "PKT002",
    string penerima = "Budi",
    string zona = "B",
    double nilai = 200000,
    double berat = 3,
    double panjang = 30,
    double lebar = 20,
    double tinggi = 15,
    bool asuransi = true
) {
    return make_unique<PaketPrioritas>(
        nomor, penerima, zona, nilai,
        berat, panjang, lebar, tinggi, asuransi
    );
}

// =====================================================
// 1. PENGUJIAN PEMBUATAN OBJEK
// =====================================================

void ujiPembuatanPaket() {
    cout << "\n[1] Pengujian Pembuatan Objek\n";

    PaketReguler reguler(
        "PKT001", "Andi", "A",
        100000, 2, 20, 15, 10, false
    );

    assert(reguler.getNomor() == "PKT001");
    assert(reguler.getZona() == "A");
    assert(reguler.getLayanan() == "Reguler");
    assert(reguler.getStatus() == "Diproses");

    PaketPrioritas prioritas(
        "PKT002", "Budi", "B",
        200000, 3, 30, 20, 15, true
    );

    assert(prioritas.getNomor() == "PKT002");
    assert(prioritas.getZona() == "B");
    assert(prioritas.getLayanan() == "Prioritas");

    cout << "BERHASIL: Objek paket berhasil dibuat.\n";
}

// =====================================================
// 2. PENGUJIAN BERAT VOLUMETRIK
// =====================================================

void ujiBeratVolumetrik() {
    cout << "\n[2] Pengujian Berat Volumetrik\n";

    PaketReguler paket(
        "PKT003", "Citra", "A",
        100000, 2, 30, 20, 10, false
    );

    assert(hampirSama(paket.beratVolumetrik(), 1.0));

    cout << "BERHASIL: Berat volumetrik sesuai.\n";
}

// =====================================================
// 3. PENGUJIAN BERAT TAGIHAN
// =====================================================

void ujiBeratTagihan() {
    cout << "\n[3] Pengujian Berat Tagihan\n";

    PaketReguler paket(
        "PKT004", "Dina", "A",
        100000, 2.5, 30, 20, 10, false
    );

    assert(hampirSama(paket.beratTagihan(), 3.0));

    cout << "BERHASIL: Berat tagihan sesuai.\n";
}

// =====================================================
// 4. PENGUJIAN TARIF ZONA
// =====================================================

void ujiTarifZona() {
    cout << "\n[4] Pengujian Tarif Zona\n";

    PaketReguler zonaA(
        "PKT005", "Andi", "A",
        100000, 2, 20, 15, 10, false
    );

    PaketReguler zonaB(
        "PKT006", "Budi", "B",
        100000, 2, 20, 15, 10, false
    );

    PaketReguler zonaC(
        "PKT007", "Citra", "C",
        100000, 2, 20, 15, 10, false
    );

    assert(hampirSama(zonaA.tarifZona(), 8000));
    assert(hampirSama(zonaB.tarifZona(), 12000));
    assert(hampirSama(zonaC.tarifZona(), 18000));

    cout << "BERHASIL: Tarif zona A, B, dan C sesuai.\n";
}

// =====================================================
// 5. PENGUJIAN BIAYA DASAR
// =====================================================

void ujiBiayaDasar() {
    cout << "\n[5] Pengujian Biaya Dasar\n";

    PaketReguler paket(
        "PKT008", "Dina", "A",
        100000, 2, 20, 15, 10, false
    );

    assert(hampirSama(paket.biayaDasar(), 16000));

    cout << "BERHASIL: Biaya dasar sesuai.\n";
}

// =====================================================
// 6. PENGUJIAN BIAYA PRIORITAS
// =====================================================

void ujiBiayaPrioritas() {
    cout << "\n[6] Pengujian Biaya Prioritas\n";

    PaketReguler reguler(
        "PKT009", "Andi", "A",
        100000, 2, 20, 15, 10, false
    );

    PaketPrioritas prioritas(
        "PKT010", "Budi", "A",
        100000, 2, 20, 15, 10, false
    );

    assert(hampirSama(reguler.biayaPrioritas(), 0));
    assert(hampirSama(prioritas.biayaPrioritas(), 6400));

    cout << "BERHASIL: Biaya prioritas sesuai.\n";
}

// =====================================================
// 7. PENGUJIAN BIAYA ASURANSI
// =====================================================

void ujiBiayaAsuransi() {
    cout << "\n[7] Pengujian Biaya Asuransi\n";

    PaketReguler tanpaAsuransi(
        "PKT011", "Andi", "A",
        100000, 2, 20, 15, 10, false
    );

    PaketReguler denganAsuransi(
        "PKT012", "Budi", "A",
        1000000, 2, 20, 15, 10, true
    );

    PaketReguler asuransiMinimum(
        "PKT013", "Citra", "A",
        100000, 2, 20, 15, 10, true
    );

    assert(hampirSama(tanpaAsuransi.biayaAsuransi(), 0));
    assert(hampirSama(denganAsuransi.biayaAsuransi(), 10000));
    assert(hampirSama(asuransiMinimum.biayaAsuransi(), 5000));

    cout << "BERHASIL: Biaya asuransi sesuai.\n";
}

// =====================================================
// 8. PENGUJIAN TOTAL BIAYA
// =====================================================

void ujiTotalBiaya() {
    cout << "\n[8] Pengujian Total Biaya\n";

    PaketPrioritas paket(
        "PKT014", "Dina", "A",
        1000000, 2, 20, 15, 10, true
    );

    assert(hampirSama(paket.totalBiaya(), 32400));

    cout << "BERHASIL: Total biaya sesuai.\n";
}

// =====================================================
// 9. PENGUJIAN POLIMORFISME
// =====================================================

void ujiPolimorfisme() {
    cout << "\n[9] Pengujian Polimorfisme\n";

    unique_ptr<Paket> reguler = make_unique<PaketReguler>(
        "PKT015", "Andi", "A",
        100000, 2, 20, 15, 10, false
    );

    unique_ptr<Paket> prioritas = make_unique<PaketPrioritas>(
        "PKT016", "Budi", "B",
        200000, 3, 30, 20, 15, true
    );

    assert(reguler->getLayanan() == "Reguler");
    assert(prioritas->getLayanan() == "Prioritas");

    assert(hampirSama(reguler->biayaPrioritas(), 0));
    assert(prioritas->biayaPrioritas() > 0);

    cout << "BERHASIL: Polimorfisme berjalan.\n";
}

// =====================================================
// 10. PENGUJIAN TAMBAH PAKET
// =====================================================

void ujiTambahPaket() {
    cout << "\n[10] Pengujian Tambah Paket\n";

    PengirimanManager manager;

    assert(manager.kosong());
    assert(manager.jumlah() == 0);

    bool hasil = manager.tambah(buatPaketReguler());

    assert(hasil);
    assert(manager.jumlah() == 1);
    assert(!manager.kosong());

    cout << "BERHASIL: Paket berhasil ditambahkan.\n";
}

// =====================================================
// 11. PENGUJIAN PAKET DUPLIKAT
// =====================================================

void ujiPaketDuplikat() {
    cout << "\n[11] Pengujian Nomor Paket Duplikat\n";

    PengirimanManager manager;

    bool pertama = manager.tambah(
        buatPaketReguler("PKT017")
    );

    bool kedua = manager.tambah(
        buatPaketPrioritas("PKT017")
    );

    assert(pertama);
    assert(!kedua);
    assert(manager.jumlah() == 1);

    cout << "BERHASIL: Paket duplikat ditolak.\n";
}

// =====================================================
// 12. PENGUJIAN PENCARIAN PAKET
// =====================================================

void ujiCariPaket() {
    cout << "\n[12] Pengujian Pencarian Paket\n";

    PengirimanManager manager;

    manager.tambah(buatPaketReguler("PKT018"));

    assert(manager.cari("PKT018") != nullptr);
    assert(manager.cari("PKT999") == nullptr);

    cout << "BERHASIL: Pencarian paket berjalan.\n";
}

// =====================================================
// 13. PENGUJIAN PERUBAHAN STATUS
// =====================================================

void ujiUbahStatus() {
    cout << "\n[13] Pengujian Perubahan Status\n";

    PengirimanManager manager;

    manager.tambah(buatPaketReguler("PKT019"));

    Paket* paket = manager.cari("PKT019");

    assert(paket != nullptr);

    paket->setStatus("Dalam Perjalanan");

    assert(paket->getStatus() == "Dalam Perjalanan");

    cout << "BERHASIL: Status paket berhasil diubah.\n";
}

// =====================================================
// 14. PENGUJIAN PENGHAPUSAN PAKET
// =====================================================

void ujiHapusPaket() {
    cout << "\n[14] Pengujian Penghapusan Paket\n";

    PengirimanManager manager;

    manager.tambah(buatPaketReguler("PKT020"));

    assert(manager.jumlah() == 1);

    bool hasil = manager.hapus("PKT020");

    assert(hasil);
    assert(manager.jumlah() == 0);
    assert(manager.kosong());

    bool tidakAda = manager.hapus("PKT999");

    assert(!tidakAda);

    cout << "BERHASIL: Penghapusan paket berjalan.\n";
}

// =====================================================
// 15. PENGUJIAN KAPASITAS MANAGER
// =====================================================

void ujiKapasitasManager() {
    cout << "\n[15] Pengujian Kapasitas Manager\n";

    PengirimanManager manager;

    for (int i = 1; i <= 50; i++) {
        string nomor = "PKT" + to_string(1000 + i);

        bool hasil = manager.tambah(
            buatPaketReguler(nomor)
        );

        assert(hasil);
    }

    assert(manager.jumlah() == 50);
    assert(manager.penuh());

    bool paketKe51 = manager.tambah(
        buatPaketReguler("PKT9999")
    );

    assert(!paketKe51);
    assert(manager.jumlah() == 50);

    cout << "BERHASIL: Kapasitas maksimum diterapkan.\n";
}

// =====================================================
// 16. PENGUJIAN UBAH DATA
// =====================================================

void ujiUbahData() {
    cout << "\n[16] Pengujian Perubahan Data Paket\n";

    PaketReguler paket(
        "PKT021", "Andi", "A",
        100000, 2, 20, 15, 10, false
    );

    paket.ubahData(
        "Budi", "B",
        200000, 3, 30, 20, 15, true
    );

    assert(paket.getZona() == "B");
    assert(hampirSama(paket.getBeratAktual(), 3));

    cout << "BERHASIL: Data paket berhasil diperbarui.\n";
}

// =====================================================
// 17. PENGUJIAN VALIDASI DATA
// =====================================================

void ujiValidasiData() {
    cout << "\n[17] Pengujian Validasi Data\n";

    bool nomorKosongDitolak = false;
    bool zonaSalahDitolak = false;
    bool nilaiNegatifDitolak = false;
    bool beratNegatifDitolak = false;

    try {
        PaketReguler paket(
            "", "Andi", "A",
            100000, 2, 20, 15, 10, false
        );
    } catch (const invalid_argument&) {
        nomorKosongDitolak = true;
    }

    try {
        PaketReguler paket(
            "PKT022", "Andi", "D",
            100000, 2, 20, 15, 10, false
        );
    } catch (const invalid_argument&) {
        zonaSalahDitolak = true;
    }

    try {
        PaketReguler paket(
            "PKT023", "Andi", "A",
            -100000, 2, 20, 15, 10, false
        );
    } catch (const invalid_argument&) {
        nilaiNegatifDitolak = true;
    }

    try {
        PaketReguler paket(
            "PKT024", "Andi", "A",
            100000, -2, 20, 15, 10, false
        );
    } catch (const invalid_argument&) {
        beratNegatifDitolak = true;
    }

    assert(nomorKosongDitolak);
    assert(zonaSalahDitolak);
    assert(nilaiNegatifDitolak);
    assert(beratNegatifDitolak);

    cout << "BERHASIL: Validasi data berjalan.\n";
}

// =====================================================
// 18. PENGUJIAN TAMPILAN PAKET
// =====================================================

void ujiTampilanPaket() {
    cout << "\n[18] Pengujian Tampilan Paket\n";

    PaketReguler paket(
        "PKT025", "Andi", "A",
        100000, 2, 20, 15, 10, false
    );

    paket.tampilkan();

    cout << "BERHASIL: Fungsi tampilan dapat dijalankan.\n";
}

// =====================================================
// 19. PENGUJIAN REKAPITULASI
// =====================================================

void ujiRekapitulasi() {
    cout << "\n[19] Pengujian Rekapitulasi\n";

    PengirimanManager manager;

    manager.tambah(buatPaketReguler("PKT026"));
    manager.tambah(buatPaketPrioritas("PKT027"));

    assert(manager.jumlah() == 2);

    manager.tampilkanSemua();
    manager.prosesSemua();
    manager.rekap();

    cout << "BERHASIL: Rekapitulasi berjalan.\n";
}

// =====================================================
// 20. PENGUJIAN FILTER STATUS
// =====================================================

void ujiTampilkanStatus() {
    cout << "\n[20] Pengujian Filter Status\n";

    PengirimanManager manager;

    manager.tambah(buatPaketReguler("PKT028"));

    Paket* paket = manager.cari("PKT028");

    assert(paket != nullptr);

    paket->setStatus("Dalam Perjalanan");

    manager.tampilkanStatus("Dalam Perjalanan");

    cout << "BERHASIL: Filter status berjalan.\n";
}

// =====================================================
// MAIN PENGUJIAN
// =====================================================

int main() {
    cout << "============================================\n";
    cout << "   PENGUJIAN SISTEM PENGIRIMAN PAKET UAS\n";
    cout << "============================================\n";

    try {
        ujiPembuatanPaket();
        ujiBeratVolumetrik();
        ujiBeratTagihan();
        ujiTarifZona();
        ujiBiayaDasar();
        ujiBiayaPrioritas();
        ujiBiayaAsuransi();
        ujiTotalBiaya();
        ujiPolimorfisme();
        ujiTambahPaket();
        ujiPaketDuplikat();
        ujiCariPaket();
        ujiUbahStatus();
        ujiHapusPaket();
        ujiKapasitasManager();
        ujiUbahData();
        ujiValidasiData();
        ujiTampilanPaket();
        ujiRekapitulasi();
        ujiTampilkanStatus();

        cout << "\n============================================\n";
        cout << "   SEMUA PENGUJIAN SELESAI DIJALANKAN\n";
        cout << "============================================\n";

        return 0;
    } catch (const exception& e) {
        cerr << "\nPENGUJIAN GAGAL: "
             << e.what() << '\n';

        return 1;
    }
}
