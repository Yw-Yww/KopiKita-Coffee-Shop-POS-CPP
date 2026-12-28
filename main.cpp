#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <filesystem>
#include <algorithm>

using namespace std;
namespace fs = std::filesystem;

struct MenuItem {
    string kode;
    string nama;
    string kategori;
    long long harga;
    int stok;
};

struct KeranjangItem {
    string kode;
    string nama;
    long long harga;
    int jumlah;
};

vector<MenuItem> daftarMenu;

const string FILE_MENU = "data/menu.txt";
const string FILE_TRANSAKSI = "data/transaksi.txt";

string inputTeks(const string& pesan) {
    string hasil;
    cout << pesan;
    getline(cin, hasil);
    return hasil;
}

int inputAngka(const string& pesan) {
    while (true) {
        cout << pesan;
        string input;
        getline(cin, input);
        stringstream ss(input);
        int angka;
        char sisa;
        if ((ss >> angka) && !(ss >> sisa) && angka >= 0) return angka;
        cout << "Masukkan angka bulat positif atau nol.\n";
    }
}

long long inputHarga(const string& pesan) {
    while (true) {
        cout << pesan;
        string input;
        getline(cin, input);
        stringstream ss(input);
        long long angka;
        char sisa;
        if ((ss >> angka) && !(ss >> sisa) && angka >= 0) return angka;
        cout << "Harga tidak valid.\n";
    }
}

string rupiah(long long angka) {
    string hasil = to_string(angka);
    for (int i = static_cast<int>(hasil.length()) - 3; i > 0; i -= 3) {
        hasil.insert(i, ".");
    }
    return "Rp" + hasil;
}

int cariKode(const string& kode) {
    for (int i = 0; i < static_cast<int>(daftarMenu.size()); i++) {
        if (daftarMenu[i].kode == kode) return i;
    }
    return -1;
}

void simpanMenu() {
    ofstream file(FILE_MENU);
    if (!file) {
        cout << "Gagal menyimpan menu!\n";
        return;
    }

    for (const auto& m : daftarMenu) {
        file << m.kode << "|" << m.nama << "|" << m.kategori
             << "|" << m.harga << "|" << m.stok << "\n";
    }
}

void muatMenu() {
    ifstream file(FILE_MENU);

    if (!file.is_open()) {
        daftarMenu = {
            {"K001", "Espresso", "Kopi", 18000, 30},
            {"K002", "Cafe Latte", "Kopi", 25000, 25},
            {"K003", "Americano", "Kopi", 20000, 25},
            {"F001", "Croissant", "Makanan", 22000, 15},
            {"S001", "French Fries", "Snack", 18000, 20}
        };
        simpanMenu();
        return;
    }

    string baris;
    while (getline(file, baris)) {
        stringstream ss(baris);
        MenuItem m;
        string harga, stok;

        if (getline(ss, m.kode, '|') &&
            getline(ss, m.nama, '|') &&
            getline(ss, m.kategori, '|') &&
            getline(ss, harga, '|') &&
            getline(ss, stok)) {
            try {
                size_t p1, p2;
                m.harga = stoll(harga, &p1);
                m.stok = stoi(stok, &p2);
                if (p1 == harga.size() && p2 == stok.size() &&
                    m.harga >= 0 && m.stok >= 0 &&
                    m.kode.find('|') == string::npos &&
                    m.nama.find('|') == string::npos &&
                    m.kategori.find('|') == string::npos) {
                    daftarMenu.push_back(m);
                }
            } catch (...) {
                // Abaikan baris dengan format yang tidak valid.
            }
        }
    }
}

void tambahMenu() {
    cout << "\n========== TAMBAH MENU COFFEE SHOP ==========\n";
    MenuItem m;

    m.kode = inputTeks("Kode menu       : ");
    if (m.kode.empty() || m.kode.find('|') != string::npos) {
        cout << "Kode tidak valid.\n";
        return;
    }
    if (cariKode(m.kode) != -1) {
        cout << "Kode menu sudah digunakan.\n";
        return;
    }

    m.nama = inputTeks("Nama makanan/minuman: ");
    m.kategori = inputTeks("Kategori (Kopi/Makanan/Snack/Lainnya): ");

    if (m.nama.empty() || m.kategori.empty() ||
        m.nama.find('|') != string::npos ||
        m.kategori.find('|') != string::npos) {
        cout << "Nama atau kategori tidak valid.\n";
        return;
    }

    m.harga = inputHarga("Harga menu      : Rp");
    m.stok = inputAngka("Stok/porsi      : ");

    daftarMenu.push_back(m);
    simpanMenu();
    cout << "Menu berhasil ditambahkan dan disimpan!\n";
}

void cekMenu() {
    cout << "\n========== CARI MENU ==========\n";
    cout << "1. Cari berdasarkan kode\n";
    cout << "2. Cari berdasarkan nama\n";
    int pilihan = inputAngka("Pilih pencarian: ");

    if (pilihan != 1 && pilihan != 2) {
        cout << "Pilihan tidak tersedia.\n";
        return;
    }

    string kata = inputTeks("Masukkan kode/nama: ");
    bool ditemukan = false;

    for (const auto& m : daftarMenu) {
        bool cocok = (pilihan == 1 && m.kode == kata) ||
                     (pilihan == 2 && m.nama.find(kata) != string::npos);
        if (cocok) {
            cout << "\nKode     : " << m.kode
                 << "\nNama     : " << m.nama
                 << "\nKategori : " << m.kategori
                 << "\nHarga    : " << rupiah(m.harga)
                 << "\nStok     : " << m.stok << "\n";
            ditemukan = true;
        }
    }

    if (!ditemukan) cout << "Menu tidak ditemukan.\n";
}

void cekHargaMenu() {
    cout << "\n========== CEK HARGA MENU ==========\n";
    string kode = inputTeks("Masukkan kode menu: ");
    int i = cariKode(kode);

    if (i == -1) {
        cout << "Menu tidak ditemukan.\n";
        return;
    }

    cout << "Nama     : " << daftarMenu[i].nama << "\n";
    cout << "Kategori : " << daftarMenu[i].kategori << "\n";
    cout << "Harga    : " << rupiah(daftarMenu[i].harga) << "\n";
}

void tampilSemuaMenu() {
    cout << "\n================ DAFTAR MENU COFFEE SHOP ================\n";

    if (daftarMenu.empty()) {
        cout << "Belum ada menu.\n";
        return;
    }

    cout << left << setw(9) << "KODE"
         << setw(22) << "NAMA MENU"
         << setw(13) << "KATEGORI"
         << setw(15) << "HARGA" << "STOK\n";
    cout << string(70, '-') << "\n";

    for (const auto& m : daftarMenu) {
        cout << left << setw(9) << m.kode
             << setw(22) << m.nama
             << setw(13) << m.kategori
             << setw(15) << rupiah(m.harga)
             << m.stok << "\n";
    }
}

void menuKasir() {
    vector<KeranjangItem> keranjang;

    cout << "\n========== KASIR COFFEE SHOP ==========\n";
    cout << "Masukkan kode menu. Ketik 0 untuk selesai.\n";

    while (true) {
        string kode = inputTeks("\nKode menu: ");
        if (kode == "0") break;

        int index = cariKode(kode);
        if (index == -1) {
            cout << "Kode menu tidak ditemukan.\n";
            continue;
        }

        int jumlah = inputAngka("Jumlah/porsi: ");
        if (jumlah == 0) {
            cout << "Jumlah harus lebih dari 0.\n";
            continue;
        }

        int sudahDiKeranjang = 0;
        for (const auto& item : keranjang) {
            if (item.kode == kode) sudahDiKeranjang += item.jumlah;
        }

        int sisa = daftarMenu[index].stok - sudahDiKeranjang;
        if (jumlah > sisa) {
            cout << "Stok tidak mencukupi. Sisa yang dapat ditambahkan: "
                 << max(0, sisa) << "\n";
            continue;
        }

        keranjang.push_back({daftarMenu[index].kode,
                             daftarMenu[index].nama,
                             daftarMenu[index].harga,
                             jumlah});
        cout << daftarMenu[index].nama << " masuk ke keranjang.\n";
    }

    if (keranjang.empty()) {
        cout << "Belum ada pesanan.\n";
        return;
    }

    long long total = 0;
    cout << "\n================ STRUK PESANAN ================\n";
    cout << left << setw(22) << "MENU"
         << setw(8) << "JUMLAH"
         << setw(15) << "HARGA"
         << "SUBTOTAL\n";
    cout << string(62, '-') << "\n";

    for (const auto& item : keranjang) {
        long long subtotal = item.harga * item.jumlah;
        total += subtotal;
        cout << left << setw(22) << item.nama
             << setw(8) << item.jumlah
             << setw(15) << rupiah(item.harga)
             << rupiah(subtotal) << "\n";
    }

    cout << string(62, '-') << "\n";
    cout << "TOTAL PESANAN : " << rupiah(total) << "\n";

    long long bayar;
    while (true) {
        bayar = inputHarga("Uang pembayaran: Rp");
        if (bayar >= total) break;
        cout << "Pembayaran masih kurang.\n";
    }

    time_t sekarang = time(nullptr);
    tm* waktu = localtime(&sekarang);
    char tanggal[30];
    strftime(tanggal, sizeof(tanggal), "%d-%m-%Y %H:%M:%S", waktu);

    ofstream file(FILE_TRANSAKSI, ios::app);
    if (!file) {
        cout << "Gagal menyimpan transaksi. Stok tidak diubah.\n";
        return;
    }

    long long kembalian = bayar - total;
    file << "Tanggal: " << tanggal << "\n";
    for (const auto& item : keranjang) {
        file << item.kode << " | " << item.nama << " | "
             << item.jumlah << " | "
             << rupiah(item.harga * item.jumlah) << "\n";
    }
    file << "Total: " << rupiah(total) << "\n"
         << "Bayar: " << rupiah(bayar) << "\n"
         << "Kembalian: " << rupiah(kembalian) << "\n"
         << "---------------------------------------------\n";
    file.close();

    for (const auto& item : keranjang) {
        int i = cariKode(item.kode);
        if (i != -1) daftarMenu[i].stok -= item.jumlah;
    }
    simpanMenu();

    cout << "\n========== PEMBAYARAN BERHASIL ==========\n";
    cout << "Total     : " << rupiah(total) << "\n";
    cout << "Dibayar   : " << rupiah(bayar) << "\n";
    cout << "Kembalian : " << rupiah(kembalian) << "\n";
    cout << "Pesanan berhasil disimpan. Terima kasih!\n";
}

void riwayatTransaksi() {
    cout << "\n========== RIWAYAT TRANSAKSI ==========\n";
    ifstream file(FILE_TRANSAKSI);
    if (!file) {
        cout << "Belum ada transaksi.\n";
        return;
    }

    string baris;
    bool ada = false;
    while (getline(file, baris)) {
        cout << baris << "\n";
        ada = true;
    }
    if (!ada) cout << "Belum ada transaksi.\n";
}

int main() {
    fs::create_directories("data");
    muatMenu();

    int pilihan;
    do {
        cout << "\n============================================\n"
             << "             KOPIKITA COFFEE SHOP           \n"
             << "============================================\n"
             << "1. Kasir / Pesanan\n"
             << "2. Tambah Menu\n"
             << "3. Cari Menu\n"
             << "4. Cek Harga Menu\n"
             << "5. Daftar Semua Menu\n"
             << "6. Riwayat Transaksi\n"
             << "0. Keluar\n"
             << "============================================\n";

        pilihan = inputAngka("Pilih menu: ");

        switch (pilihan) {
            case 1: menuKasir(); break;
            case 2: tambahMenu(); break;
            case 3: cekMenu(); break;
            case 4: cekHargaMenu(); break;
            case 5: tampilSemuaMenu(); break;
            case 6: riwayatTransaksi(); break;
            case 0: cout << "\nTerima kasih sudah berkunjung ke KopiKita!\n"; break;
            default: cout << "Pilihan menu tidak tersedia.\n";
        }
    } while (pilihan != 0);

    return 0;
}
