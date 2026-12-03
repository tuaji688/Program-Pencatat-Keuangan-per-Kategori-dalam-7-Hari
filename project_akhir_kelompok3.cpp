#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>

using namespace std;

const int JUMLAH_HARI = 7;
const int JUMLAH_KATEGORI = 4;
const string NAMA_FILE = "rekap_keuangan.txt";

enum StatusKeuangan {
    DEFISIT,
    SEIMBANG,
    SURPLUS
};

union NilaiTampil {
    long long nominal_bulat;
    double rata_desimal;
};

struct RingkasanKeuangan {
    long long total_masuk;
    long long total_keluar;
    long long saldo;
    double rata_keluar;
    StatusKeuangan status;
};

string labelStatus(StatusKeuangan status) {
    switch (status) {
        case SURPLUS:  return "SURPLUS";
        case SEIMBANG: return "SEIMBANG";
        case DEFISIT:  return "DEFISIT";
        default:       return "TIDAK DIKETAHUI";
    }
}

void hitungRingkasanPointer(
    RingkasanKeuangan* rkp,
    const long long pemasukan_harian[JUMLAH_HARI],
    const long long pengeluaran_kat[JUMLAH_HARI][JUMLAH_KATEGORI]
) {
    rkp->total_masuk = 0;
    rkp->total_keluar = 0;

    for (int i = 0; i < JUMLAH_HARI; i++) {
        rkp->total_masuk += pemasukan_harian[i];
        for (int k = 0; k < JUMLAH_KATEGORI; k++) {
            rkp->total_keluar += pengeluaran_kat[i][k];
        }
    }

    rkp->saldo = rkp->total_masuk - rkp->total_keluar;
    rkp->rata_keluar = static_cast<double>(rkp->total_keluar) / JUMLAH_HARI;

    if (rkp->saldo > 0) {
        rkp->status = SURPLUS;
    } else if (rkp->saldo < 0) {
        rkp->status = DEFISIT;
    } else {
        rkp->status = SEIMBANG;
    }
}

void tampilkanMenu(const RingkasanKeuangan* rkp) {
    NilaiTampil tampilan;
    tampilan.nominal_bulat = rkp->saldo;

    cout << "\n=== PEMASUKAN & PENGELUARAN (7 HARI) ===\n";
    cout << "Total Pemasukan   : " << rkp->total_masuk << "\n";
    cout << "Total Pengeluaran : " << rkp->total_keluar << "\n";
    cout << "Saldo (via union) : " << tampilan.nominal_bulat << "\n";
    cout << "Status Keuangan   : " << labelStatus(rkp->status) << "\n";
    cout << "1. Catat Pemasukan (Hari 1-7)\n";
    cout << "2. Catat Pengeluaran per Kategori (Hari 1-7)\n";
    cout << "3. Urutkan Kategori Pengeluaran Terbesar (7 Hari)\n";
    cout << "4. Lihat Rata-rata Pengeluaran\n";
    cout << "5. Simpan Rekap ke File (Buka & Tulis File)\n";
    cout << "6. Baca Rekap dari File (Buka & Baca File)\n";
    cout << "0. Keluar\n";
    cout << "Pilih: ";
}

void catatPemasukan(long long pemasukan_harian[JUMLAH_HARI]) {
    int hari;
    long long masuk;

    cout << "Hari (1-" << JUMLAH_HARI << "): ";
    cin >> hari;
    if (hari < 1 || hari > JUMLAH_HARI) {
        cout << "Hari harus antara 1 sampai " << JUMLAH_HARI << "!\n";
        return;
    }

    cout << "Nominal pemasukan: ";
    cin >> masuk;
    if (masuk > 0) {
        pemasukan_harian[hari - 1] += masuk;
        cout << "Pemasukan hari ke-" << hari << " tersimpan!\n";
    } else {
        cout << "Nominal harus lebih dari 0!\n";
    }
}

void catatPengeluaran(
    const string nama_kategori[JUMLAH_KATEGORI],
    long long pengeluaran_kat[JUMLAH_HARI][JUMLAH_KATEGORI]
) {
    int hari;
    int kat;
    long long keluar;

    cout << "Hari (1-" << JUMLAH_HARI << "): ";
    cin >> hari;
    if (hari < 1 || hari > JUMLAH_HARI) {
        cout << "Hari harus antara 1 sampai " << JUMLAH_HARI << "!\n";
        return;
    }

    cout << "Pilih Kategori:\n";
    for (int k = 0; k < JUMLAH_KATEGORI; k++) {
        cout << (k + 1) << ". " << nama_kategori[k] << "\n";
    }
    cout << "Kategori (1-" << JUMLAH_KATEGORI << "): ";
    cin >> kat;
    if (kat < 1 || kat > JUMLAH_KATEGORI) {
        cout << "Kategori tidak valid!\n";
        return;
    }

    cout << "Nominal pengeluaran (" << nama_kategori[kat - 1] << "): ";
    cin >> keluar;
    if (keluar > 0) {
        pengeluaran_kat[hari - 1][kat - 1] += keluar;
        cout << "Pengeluaran " << nama_kategori[kat - 1]
             << " hari ke-" << hari << " tersimpan!\n";
    } else {
        cout << "Nominal harus lebih dari 0!\n";
    }
}

void urutkanKategoriTerbesar(
    const string nama_kategori[JUMLAH_KATEGORI],
    const long long pengeluaran_kat[JUMLAH_HARI][JUMLAH_KATEGORI]
) {
    long long total_per_kat[JUMLAH_KATEGORI] = {0};
    string label_kat[JUMLAH_KATEGORI];

    for (int k = 0; k < JUMLAH_KATEGORI; k++) {
        label_kat[k] = nama_kategori[k];
        for (int i = 0; i < JUMLAH_HARI; i++) {
            total_per_kat[k] += pengeluaran_kat[i][k];
        }
    }

    for (int i = 0; i < JUMLAH_KATEGORI - 1; i++) {
        for (int j = 0; j < JUMLAH_KATEGORI - 1 - i; j++) {
            if (total_per_kat[j] < total_per_kat[j + 1]) {
                long long temp_nominal = total_per_kat[j];
                total_per_kat[j] = total_per_kat[j + 1];
                total_per_kat[j + 1] = temp_nominal;

                string temp_nama = label_kat[j];
                label_kat[j] = label_kat[j + 1];
                label_kat[j + 1] = temp_nama;
            }
        }
    }

    cout << "\n--- URUTAN KATEGORI PENGELUARAN TERBESAR (7 HARI) ---\n";
    for (int k = 0; k < JUMLAH_KATEGORI; k++) {
        cout << (k + 1) << ". " << label_kat[k]
             << " : " << total_per_kat[k] << "\n";
    }
}

void tampilkanRataRata(const RingkasanKeuangan* rkp) {
    NilaiTampil nilai;
    nilai.rata_desimal = rkp->rata_keluar;

    cout << "\n--- RATA-RATA PENGELUARAN ---\n";
    cout << fixed << setprecision(2);
    cout << "Rata-rata pengeluaran per hari (7 hari) : " << nilai.rata_desimal << "\n";
}

void simpanKeFile(
    const RingkasanKeuangan* rkp,
    const string nama_kategori[JUMLAH_KATEGORI],
    const long long pengeluaran_kat[JUMLAH_HARI][JUMLAH_KATEGORI]
) {
    ofstream file_out;
    file_out.open(NAMA_FILE);

    if (!file_out.is_open()) {
        cout << "Gagal membuka file " << NAMA_FILE << " untuk menulis!\n";
        return;
    }

    file_out << "=== REKAP KEUANGAN 7 HARI ===\n";
    file_out << "Total Pemasukan   : " << rkp->total_masuk << "\n";
    file_out << "Total Pengeluaran : " << rkp->total_keluar << "\n";
    file_out << "Saldo             : " << rkp->saldo << "\n";
    file_out << "Status            : " << labelStatus(rkp->status) << "\n";
    file_out << fixed << setprecision(2);
    file_out << "Rata-rata / Hari  : " << rkp->rata_keluar << "\n";
    file_out << "\nPengeluaran per Kategori (7 Hari):\n";

    for (int k = 0; k < JUMLAH_KATEGORI; k++) {
        long long total_kat = 0;
        for (int i = 0; i < JUMLAH_HARI; i++) {
            total_kat += pengeluaran_kat[i][k];
        }
        file_out << "- " << nama_kategori[k] << " : " << total_kat << "\n";
    }

    file_out.close();
    cout << "Data berhasil disimpan dan file ditutup (" << NAMA_FILE << ").\n";
}

void bacaDariFile() {
    ifstream file_in;
    file_in.open(NAMA_FILE);

    if (!file_in.is_open()) {
        cout << "File " << NAMA_FILE << " belum ada atau gagal dibuka!\n";
        return;
    }

    cout << "\n--- ISI FILE: " << NAMA_FILE << " ---\n";
    string baris;
    while (getline(file_in, baris)) {
        cout << baris << "\n";
    }

    file_in.close();
    cout << "--- FILE DITUTUP ---\n";
}

int main() {
    string nama_kategori[JUMLAH_KATEGORI] = {
        "Makan",
        "Transport",
        "Belanja",
        "Lainnya"
    };

    long long pemasukan_harian[JUMLAH_HARI] = {0};
    long long pengeluaran_kat[JUMLAH_HARI][JUMLAH_KATEGORI] = {0};

    RingkasanKeuangan rekap = {0, 0, 0, 0.0, SEIMBANG};
    RingkasanKeuangan* ptr_rekap = &rekap;

    int menu;

    do {
        hitungRingkasanPointer(ptr_rekap, pemasukan_harian, pengeluaran_kat);
        tampilkanMenu(ptr_rekap);
        cin >> menu;

        if (menu == 1) {
            catatPemasukan(pemasukan_harian);
        } else if (menu == 2) {
            catatPengeluaran(nama_kategori, pengeluaran_kat);
        } else if (menu == 3) {
            urutkanKategoriTerbesar(nama_kategori, pengeluaran_kat);
        } else if (menu == 4) {
            tampilkanRataRata(ptr_rekap);
        } else if (menu == 5) {
            simpanKeFile(ptr_rekap, nama_kategori, pengeluaran_kat);
        } else if (menu == 6) {
            bacaDariFile();
        } else if (menu != 0) {
            cout << "Pilihan menu tidak valid!\n";
        }
    } while (menu != 0);

    return 0;
}