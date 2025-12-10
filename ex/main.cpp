// main.cpp
// Personal Productivity & Finance Manager
// Menggabungkan Scheduler (jadwal) + Finance (pengeluaran) + Ringkasan
// Menggunakan arrays dan fungsi.
// Compile: g++ -std=c++11 main.cpp -o ecoapp

#include <iostream>
#include <string>
#include <iomanip> // setw
#include <limits>  // numeric_limits

using namespace std;

/* ---------- Konfigurasi ---------- */
const int MAX_JADWAL = 200;
const int MAX_PENGELUARAN = 500;
const int MAX_KATEGORI = 20;

/* ---------- Struct / Tipe Data ---------- */
struct Jadwal {
    string kegiatan;
    string hari;    // contoh: "Senin", "Selasa", ...
    int jam;        // format 24h, mis: 800, 1330
    int durasi;     // menit
    int estimasiBiaya; // estimasi biaya (RP)
};

struct Pengeluaran {
    string kategori;
    int jumlah;     // RP
    string tanggal; // "YYYY-MM-DD" atau "DD/MM"
    string keterangan;
};

/* ---------- Data Global (array) ---------- */
Jadwal jadwals[MAX_JADWAL];
int jumlahJadwal = 0;

Pengeluaran pengeluarans[MAX_PENGELUARAN];
int jumlahPengeluaran = 0;

/* ---------- Utility ---------- */
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int inputInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            clearInput();
            return x;
        }
        else {
            cout << "Input tidak valid. Coba lagi.\n";
            clearInput();
        }
    }
}

string inputLine(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

/* ---------- Fungsi Scheduler ---------- */
void tambahJadwal() {
    if (jumlahJadwal >= MAX_JADWAL) {
        cout << "Kapasitas jadwal penuh.\n";
        return;
    }
    Jadwal j;
    cout << "--- Tambah Jadwal ---\n";
    j.kegiatan = inputLine("Nama kegiatan: ");
    j.hari = inputLine("Hari (mis: Senin): ");
    j.jam = inputInt("Jam mulai (format 24h, contoh 800 untuk 08:00): ");
    j.durasi = inputInt("Durasi (menit): ");
    j.estimasiBiaya = inputInt("Estimasi biaya untuk kegiatan (Rp, 0 kalau tidak ada): ");

    jadwals[jumlahJadwal++] = j;
    cout << "Jadwal ditambahkan.\n";
}

void tampilkanJadwalSingkat(int idx) {
    const Jadwal& j = jadwals[idx];
    cout << setw(3) << idx + 1 << ". "
        << setw(20) << left << j.kegiatan.substr(0, 20)
        << " | " << setw(8) << left << j.hari
        << " | " << setw(5) << right << j.jam
        << " | " << setw(4) << right << j.durasi << "m"
        << " | Rp " << j.estimasiBiaya << '\n';
}

void tampilkanSemuaJadwal() {
    cout << "=== Daftar Jadwal (" << jumlahJadwal << ") ===\n";
    if (jumlahJadwal == 0) {
        cout << "Belum ada jadwal.\n";
        return;
    }
    for (int i = 0; i < jumlahJadwal; ++i) tampilkanJadwalSingkat(i);
}

void hapusJadwal() {
    tampilkanSemuaJadwal();
    if (jumlahJadwal == 0) return;
    int idx = inputInt("Masukkan nomor jadwal yang ingin dihapus (0 untuk batal): ");
    if (idx <= 0 || idx > jumlahJadwal) {
        cout << "Batal atau nomor tidak valid.\n";
        return;
    }
    idx -= 1; // ke 0-index
    for (int i = idx; i < jumlahJadwal - 1; ++i) {
        jadwals[i] = jadwals[i + 1];
    }
    --jumlahJadwal;
    cout << "Jadwal dihapus.\n";
}

void swapJadwal(Jadwal& a, Jadwal& b) {
    Jadwal tmp = a;
    a = b;
    b = tmp;
}

void sortJadwalByHariJam() {
    // Simple bubble sort berdasarkan hari (string) lalu jam
    // Untuk hasil sederhana: kita sort lexicographic hari, kemudian jam.
    for (int i = 0; i < jumlahJadwal - 1; ++i) {
        for (int j = 0; j < jumlahJadwal - i - 1; ++j) {
            bool lebihBesar = false;
            if (jadwals[j].hari > jadwals[j + 1].hari) lebihBesar = true;
            else if (jadwals[j].hari == jadwals[j + 1].hari && jadwals[j].jam > jadwals[j + 1].jam) lebihBesar = true;
            if (lebihBesar) swapJadwal(jadwals[j], jadwals[j + 1]);
        }
    }
    cout << "Jadwal sudah diurutkan berdasarkan hari & jam.\n";
}

bool overlap(int start1, int dur1, int start2, int dur2) {
    // ubah jam contoh 1330 -> menit dari 00:00
    auto toMinutes = [](int jamformat) {
        int jam = jamformat / 100;
        int menit = jamformat % 100;
        return jam * 60 + menit;
        };
    int a1 = toMinutes(start1);
    int b1 = a1 + dur1;
    int a2 = toMinutes(start2);
    int b2 = a2 + dur2;
    return !(b1 <= a2 || b2 <= a1);
}

void deteksiBentrok() {
    bool ada = false;
    for (int i = 0; i < jumlahJadwal; ++i) {
        for (int j = i + 1; j < jumlahJadwal; ++j) {
            if (jadwals[i].hari == jadwals[j].hari && overlap(jadwals[i].jam, jadwals[i].durasi, jadwals[j].jam, jadwals[j].durasi)) {
                ada = true;
                cout << "Bentrok: \n";
                tampilkanJadwalSingkat(i);
                tampilkanJadwalSingkat(j);
                cout << "----------------------\n";
            }
        }
    }
    if (!ada) cout << "Tidak ada jadwal bentrok.\n";
}

/* ---------- Fungsi Finance ---------- */
void tambahPengeluaran() {
    if (jumlahPengeluaran >= MAX_PENGELUARAN) {
        cout << "Kapasitas pengeluaran penuh.\n";
        return;
    }
    Pengeluaran p;
    cout << "--- Tambah Pengeluaran ---\n";
    p.kategori = inputLine("Kategori (mis: Makan, Transport, Print): ");
    p.jumlah = inputInt("Jumlah (Rp): ");
    p.tanggal = inputLine("Tanggal (DD/MM atau YYYY-MM-DD): ");
    p.keterangan = inputLine("Keterangan (opsional): ");
    pengeluarans[jumlahPengeluaran++] = p;
    cout << "Pengeluaran tersimpan.\n";
}

void tampilkanPengeluaranSingkat(int idx) {
    const Pengeluaran& p = pengeluarans[idx];
    cout << setw(3) << idx + 1 << ". "
        << setw(12) << left << p.tanggal
        << " | " << setw(12) << left << p.kategori.substr(0, 12)
        << " | Rp " << setw(7) << right << p.jumlah
        << " | " << p.keterangan << '\n';
}

void tampilkanSemuaPengeluaran() {
    cout << "=== Daftar Pengeluaran (" << jumlahPengeluaran << ") ===\n";
    if (jumlahPengeluaran == 0) {
        cout << "Belum ada pengeluaran.\n";
        return;
    }
    for (int i = 0; i < jumlahPengeluaran; ++i) tampilkanPengeluaranSingkat(i);
}

int hitungTotalPengeluaran() {
    int total = 0;
    for (int i = 0; i < jumlahPengeluaran; ++i) total += pengeluarans[i].jumlah;
    return total;
}

double hitungRataRataPengeluaran() {
    if (jumlahPengeluaran == 0) return 0.0;
    return (double)hitungTotalPengeluaran() / jumlahPengeluaran;
}

void pengeluaranByKategori() {
    if (jumlahPengeluaran == 0) {
        cout << "Belum ada pengeluaran.\n";
        return;
    }
    string cari = inputLine("Masukkan nama kategori yang dicari: ");
    bool ada = false;
    int total = 0;
    for (int i = 0; i < jumlahPengeluaran; ++i) {
        if (pengeluarans[i].kategori == cari) {
            tampilkanPengeluaranSingkat(i);
            ada = true;
            total += pengeluarans[i].jumlah;
        }
    }
    if (!ada) cout << "Kategori tidak ditemukan.\n";
    else cout << "Total pengeluaran kategori " << cari << ": Rp " << total << '\n';
}

void grafikPengeluaranASCII() {
    if (jumlahPengeluaran == 0) {
        cout << "Belum ada pengeluaran.\n";
        return;
    }
    // Aggregate by kategori (simple): up to MAX_KATEGORI distinct categories
    string kategoriList[MAX_KATEGORI];
    int kategoriTotal[MAX_KATEGORI];
    int kategoriCount = 0;

    for (int i = 0; i < jumlahPengeluaran; ++i) {
        string k = pengeluarans[i].kategori;
        int found = -1;
        for (int j = 0; j < kategoriCount; ++j) {
            if (kategoriList[j] == k) { found = j; break; }
        }
        if (found == -1) {
            if (kategoriCount < MAX_KATEGORI) {
                kategoriList[kategoriCount] = k;
                kategoriTotal[kategoriCount] = pengeluarans[i].jumlah;
                kategoriCount++;
            }
        }
        else {
            kategoriTotal[found] += pengeluarans[i].jumlah;
        }
    }

    int maxVal = 0;
    for (int i = 0; i < kategoriCount; ++i) if (kategoriTotal[i] > maxVal) maxVal = kategoriTotal[i];

    cout << "\n--- Grafik Pengeluaran (ASCII) ---\n";
    for (int i = 0; i < kategoriCount; ++i) {
        cout << setw(12) << left << kategoriList[i] << " | ";
        int barLength = (int)((double)kategoriTotal[i] / maxVal * 40.0); // max 40 '='
        for (int b = 0; b < barLength; ++b) cout << '=';
        cout << " Rp " << kategoriTotal[i] << '\n';
    }
}

/* ---------- Fungsi Integrasi / Ringkasan ---------- */
void ringkasanHarian() {
    // untuk contoh sederhana, tanyakan hari yang ingin diringkas
    string hari = inputLine("Masukkan hari untuk ringkasan (mis: Senin): ");
    int totalKegiatan = 0;
    int totalDurasi = 0;
    int totalEstimasiBiaya = 0;

    for (int i = 0; i < jumlahJadwal; ++i) {
        if (jadwals[i].hari == hari) {
            totalKegiatan++;
            totalDurasi += jadwals[i].durasi;
            totalEstimasiBiaya += jadwals[i].estimasiBiaya;
        }
    }
    // hitung pengeluaran hari ini (sederhana: cocokkan tanggal string)
    string tanggalCari = inputLine("Masukkan tanggal untuk ringkasan (format DD/MM atau YYYY-MM-DD): ");
    int totalPengeluaranHari = 0;
    for (int i = 0; i < jumlahPengeluaran; ++i) {
        if (pengeluarans[i].tanggal == tanggalCari) totalPengeluaranHari += pengeluarans[i].jumlah;
    }

    cout << "\n=== RINGKASAN HARI (" << hari << " / " << tanggalCari << ") ===\n";
    cout << "Total kegiatan hari ini: " << totalKegiatan << '\n';
    cout << "Total durasi kegiatan: " << totalDurasi << " menit\n";
    cout << "Total estimasi biaya kegiatan: Rp " << totalEstimasiBiaya << '\n';
    cout << "Total pengeluaran hari ini: Rp " << totalPengeluaranHari << '\n';
    double efisiensi = 0;
    if (totalEstimasiBiaya + totalPengeluaranHari > 0) {
        efisiensi = (double)totalEstimasiBiaya / (totalEstimasiBiaya + totalPengeluaranHari) * 100.0;
    }
    cout << "Efisiensi biaya (estimasi / (estimasi + pengeluaran nyata)) : " << fixed << setprecision(2) << efisiensi << "%\n";

    cout << "Tekan enter untuk kembali ke menu...";
    getline(cin, hari);
}

/* ---------- Menu ---------- */
void menuScheduler() {
    while (true) {
        cout << "\n--- MENU SCHEDULER ---\n";
        cout << "1. Tambah Jadwal\n2. Hapus Jadwal\n3. Tampilkan Semua Jadwal\n4. Urutkan Jadwal (hari+jam)\n5. Deteksi Bentrok\n6. Kembali\nPilihan: ";
        int p = inputInt("");
        if (p == 1) tambahJadwal();
        else if (p == 2) hapusJadwal();
        else if (p == 3) tampilkanSemuaJadwal();
        else if (p == 4) sortJadwalByHariJam();
        else if (p == 5) deteksiBentrok();
        else if (p == 6) break;
        else cout << "Pilihan tidak diketahui.\n";
    }
}

void menuFinance() {
    while (true) {
        cout << "\n--- MENU FINANCE ---\n";
        cout << "1. Tambah Pengeluaran\n2. Tampilkan Semua Pengeluaran\n3. Total & Rata-rata Pengeluaran\n4. Pengeluaran Berdasarkan Kategori\n5. Grafik Pengeluaran (ASCII)\n6. Kembali\nPilihan: ";
        int p = inputInt("");
        if (p == 1) tambahPengeluaran();
        else if (p == 2) tampilkanSemuaPengeluaran();
        else if (p == 3) {
            int total = hitungTotalPengeluaran();
            double rata = hitungRataRataPengeluaran();
            cout << "Total: Rp " << total << "\nRata-rata: Rp " << fixed << setprecision(2) << rata << '\n';
        }
        else if (p == 4) pengeluaranByKategori();
        else if (p == 5) grafikPengeluaranASCII();
        else if (p == 6) break;
        else cout << "Pilihan tidak diketahui.\n";
    }
}

/* ---------- Program Utama ---------- */
int main() {
    cout << "==============================================\n";
    cout << "  Personal Productivity & Finance Manager\n";
    cout << "  (Scheduler + Finance) - Versi C++ (Array)\n";
    cout << "==============================================\n";

    while (true) {
        cout << "\n====== MENU UTAMA ======\n";
        cout << "1. Manajemen Jadwal (Scheduler)\n";
        cout << "2. Manajemen Keuangan (Finance)\n";
        cout << "3. Ringkasan Harian (Integrasi)\n";
        cout << "4. Exit\n";
        cout << "Pilih menu: ";
        int pilihan = inputInt("");
        if (pilihan == 1) menuScheduler();
        else if (pilihan == 2) menuFinance();
        else if (pilihan == 3) ringkasanHarian();
        else if (pilihan == 4) {
            cout << "Keluar. Sampai jumpa!\n";
            break;
        }
        else {
            cout << "Pilihan tidak valid.\n";
        }
    }
    return 0;
}
