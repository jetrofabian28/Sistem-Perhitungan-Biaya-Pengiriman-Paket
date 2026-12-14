
# Flowchart Modul B – PengirimanManager

```mermaid
flowchart TD
    A([Mulai]) --> B[Inisialisasi PengirimanManager]
    B --> C[Tampilkan Menu]
    C --> D[/Masukkan Pilihan/]
    D --> E{Pilihan Menu}

    E -->|Tambah| F[Validasi Data Paket]
    F --> G{Data Valid dan Kapasitas Tersedia?}
    G -->|Ya| H[Simpan Objek Paket]
    G -->|Tidak| I[Tampilkan Pesan Kesalahan]
    H --> C
    I --> C

    E -->|Tampilkan| J{Data Kosong?}
    J -->|Ya| K[Tampilkan Pesan Kosong]
    J -->|Tidak| L[Tampilkan Seluruh Paket]
    K --> C
    L --> C

    E -->|Cari| M[Pencarian Linear Nomor Paket]
    M --> N{Paket Ditemukan?}
    N -->|Ya| O[Tampilkan Detail Paket]
    N -->|Tidak| P[Tampilkan Pesan Tidak Ditemukan]
    O --> C
    P --> C

    E -->|Ubah| Q[Cari Objek Paket]
    Q --> R{Ditemukan?}
    R -->|Ya| S[Validasi dan Simpan Perubahan]
    R -->|Tidak| T[Tampilkan Pesan Kesalahan]
    S --> C
    T --> C

    E -->|Rekap| U[Hitung Data Seluruh Paket]
    U --> V[Tampilkan Rekapitulasi]
    V --> C

    E -->|Keluar| W([Selesai])
    E -->|Lainnya| X[Tampilkan Pilihan Tidak Valid]
    X --> C
```
