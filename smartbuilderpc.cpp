#include <bits/stdc++.h>
using namespace std;

struct Komponen {
    string nama;
    string kategori;
    long long harga;
    int watt;
    int performa;
    string socket;
};

// ======================================================
// LOAD DATA KATALOG
// ======================================================

vector<Komponen> loadKatalog() {
    vector<Komponen> katalog;
    ifstream file("C:\\Users\\AJI PANGESTU\\Documents\\Coding\\cpp\\katalog.csv");
    if (!file.is_open()) {
        cout << "File katalog.csv tidak ditemukan!\n";
        return katalog;
    }
    string baris;
    getline(file, baris);
    while (getline(file, baris)) {
        if (baris.empty()) continue;
       else  {stringstream ss(baris);
        Komponen item;
        string hargaStr, wattStr, performaStr;
        getline(ss, item.nama, ',');
        getline(ss, item.kategori, ',');
        getline(ss, hargaStr, ',');
        getline(ss, wattStr, ',');
        getline(ss, performaStr, ',');
        getline(ss, item.socket);
        try {
            item.harga = stoll(hargaStr);
            item.watt = stoi(wattStr);
            item.performa = stoi(performaStr);
            katalog.push_back(item);
        } catch (...) {
        }
    }
    }
    file.close();
    return katalog;
}

// ======================================================
// FORMAT TEKS
// ======================================================

string formatTeks(string str) {
    if (str.empty()) return str;
    str.erase(0, str.find_first_not_of(" \t\r\n"));
    str.erase(str.find_last_not_of(" \t\r\n") + 1);
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

// ======================================================
// MERGE SORT NAMA
// ======================================================

void mergeNama(vector<Komponen>& arr, int left, int mid, int right) {
    vector<Komponen> temp;
    int i = left;
    int j = mid + 1;
    while (i <= mid && j <= right) {
        if (formatTeks(arr[i].nama) <= formatTeks(arr[j].nama))
            temp.push_back(arr[i++]);
        else
            temp.push_back(arr[j++]);
    }
    while (i <= mid) temp.push_back(arr[i++]);
    while (j <= right) temp.push_back(arr[j++]);
    for (int k = left; k <= right; k++)
        arr[k] = temp[k - left];
}

void mergeSortNama(vector<Komponen>& arr, int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSortNama(arr, left, mid);
    mergeSortNama(arr, mid + 1, right);
    mergeNama(arr, left, mid, right);
}

// ======================================================
// BINARY SEARCH
// ======================================================

void cariKomponen(vector<Komponen> katalog) {
    if (katalog.empty()) return;
    mergeSortNama(katalog, 0, (int)katalog.size() - 1);
    string keyword;
    cout << "\nMasukkan nama komponen : ";
    getline(cin, keyword);
    keyword = formatTeks(keyword);
    if (keyword.empty()) return;

    int lower = -1, upper = -1;

    int l = 0, r = (int)katalog.size() - 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        string nama = formatTeks(katalog[mid].nama);
        if (nama.compare(0, keyword.length(), keyword) >= 0) {
            lower = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }

    if (lower == -1) {
        cout << "\nNama komponen tidak ditemukan.\n";
        return;
    }

    l = lower;
    r = (int)katalog.size() - 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        string nama = formatTeks(katalog[mid].nama);
        if (nama.compare(0, keyword.length(), keyword) <= 0) {
            upper = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }

    if (upper == -1) {
        cout << "\nNama komponen tidak ditemukan.\n";
        return;
    }

    string namaLower = formatTeks(katalog[lower].nama);
    if (namaLower.compare(0, keyword.length(), keyword) != 0) {
        cout << "\nNama komponen tidak ditemukan.\n";
        return;
    }

    cout << "\n========== HASIL PENCARIAN ==========\n\n";
    int jumlah = 0;
    for (int i = lower; i <= upper; i++) {
        cout << "Nama      : " << katalog[i].nama << endl;
        cout << "Kategori  : " << katalog[i].kategori << endl;
        cout << "Harga     : Rp " << katalog[i].harga << endl;
        cout << "Watt      : " << katalog[i].watt << endl;
        cout << "Performa  : " << katalog[i].performa << endl;
        cout << "Socket    : " << katalog[i].socket << endl;
        cout << "-----------------------------------\n";
        jumlah++;
    }
    cout << "\nTotal ditemukan : " << jumlah << " komponen\n";
}


// ======================================================
// MERGE SORT HARGA
// ======================================================

void mergeHarga(vector<Komponen>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<Komponen> L(n1);
    vector<Komponen> R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].harga <= R[j].harga)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortHarga(vector<Komponen>& arr, int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSortHarga(arr, left, mid);
    mergeSortHarga(arr, mid + 1, right);
    mergeHarga(arr, left, mid, right);
}

// ======================================================
// MERGE SORT WATT
// ======================================================

void mergeWatt(vector<Komponen>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<Komponen> L(n1);
    vector<Komponen> R(n2);
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].watt <= R[j].watt)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortWatt(vector<Komponen>& arr, int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSortWatt(arr, left, mid);
    mergeSortWatt(arr, mid + 1, right);
    mergeWatt(arr, left, mid, right);
}

// ======================================================
// MENAMPILKAN DATA PER KATEGORI
// ======================================================

void tampilKategori(string kategori, vector<Komponen> data) {
    if (data.empty()) return;
    cout << "\n========== " << kategori << " ==========\n\n";
    cout << left << setw(35) << "Nama" << setw(15) << "Harga" << setw(10) << "Watt" << endl;
    cout << "-------------------------------------------------------------\n";
    for (int i = 0; i < (int)data.size(); i++) {
        cout << left << setw(35) << data[i].nama << setw(15) << data[i].harga << setw(10) << data[i].watt << endl;
    }
}

// ======================================================
// MENAMPILKAN SEMUA KOMPONEN
// ======================================================

void tampilSemuaKomponen(vector<Komponen> data) {
    vector<Komponen> cpu, motherboard, ram, gpu, ssd, psu, cooler, casing;
    for (int i = 0; i < (int)data.size(); i++) {
        if (data[i].kategori == "CPU") cpu.push_back(data[i]);
        else if (data[i].kategori == "Motherboard") motherboard.push_back(data[i]);
        else if (data[i].kategori == "RAM") ram.push_back(data[i]);
        else if (data[i].kategori == "GPU") gpu.push_back(data[i]);
        else if (data[i].kategori == "SSD") ssd.push_back(data[i]);
        else if (data[i].kategori == "PSU") psu.push_back(data[i]);
        else if (data[i].kategori == "CPU Cooler") cooler.push_back(data[i]);
        else if (data[i].kategori == "Casing") casing.push_back(data[i]);
    }
    tampilKategori("CPU", cpu);
    tampilKategori("Motherboard", motherboard);
    tampilKategori("RAM", ram);
    tampilKategori("GPU", gpu);
    tampilKategori("SSD", ssd);
    tampilKategori("PSU", psu);
    tampilKategori("CPU Cooler", cooler);
    tampilKategori("Casing", casing);
}

// ======================================================
// FITUR KATALOG
// ======================================================

void tampilKatalog(vector<Komponen> katalog) {
    tampilSemuaKomponen(katalog);

    int pilihan;
    cout << "\n===== Opsi Urutan =====\n";
    cout << "1. Urutkan berdasarkan Harga\n";
    cout << "2. Urutkan berdasarkan Watt\n";
    cout << "0. Kembali ke menu utama\n";
    cout << "Pilihan : ";
    cin >> pilihan;

    if (pilihan == 0) return;

    vector<Komponen> cpu, motherboard, ram, gpu, ssd, psu, cooler, casing;
    for (int i = 0; i < (int)katalog.size(); i++) {
        if (katalog[i].kategori == "CPU") cpu.push_back(katalog[i]);
        else if (katalog[i].kategori == "Motherboard") motherboard.push_back(katalog[i]);
        else if (katalog[i].kategori == "RAM") ram.push_back(katalog[i]);
        else if (katalog[i].kategori == "GPU") gpu.push_back(katalog[i]);
        else if (katalog[i].kategori == "SSD") ssd.push_back(katalog[i]);
        else if (katalog[i].kategori == "PSU") psu.push_back(katalog[i]);
        else if (katalog[i].kategori == "CPU Cooler") cooler.push_back(katalog[i]);
        else if (katalog[i].kategori == "Casing") casing.push_back(katalog[i]);
    }

    if (pilihan == 1) {
        if (!cpu.empty()) mergeSortHarga(cpu, 0, (int)cpu.size() - 1);
        if (!motherboard.empty()) mergeSortHarga(motherboard, 0, (int)motherboard.size() - 1);
        if (!ram.empty()) mergeSortHarga(ram, 0, (int)ram.size() - 1);
        if (!gpu.empty()) mergeSortHarga(gpu, 0, (int)gpu.size() - 1);
        if (!ssd.empty()) mergeSortHarga(ssd, 0, (int)ssd.size() - 1);
        if (!psu.empty()) mergeSortHarga(psu, 0, (int)psu.size() - 1);
        if (!cooler.empty()) mergeSortHarga(cooler, 0, (int)cooler.size() - 1);
        if (!casing.empty()) mergeSortHarga(casing, 0, (int)casing.size() - 1);
    } else if (pilihan == 2) {
        if (!cpu.empty()) mergeSortWatt(cpu, 0, (int)cpu.size() - 1);
        if (!motherboard.empty()) mergeSortWatt(motherboard, 0, (int)motherboard.size() - 1);
        if (!ram.empty()) mergeSortWatt(ram, 0, (int)ram.size() - 1);
        if (!gpu.empty()) mergeSortWatt(gpu, 0, (int)gpu.size() - 1);
        if (!ssd.empty()) mergeSortWatt(ssd, 0, (int)ssd.size() - 1);
        if (!psu.empty()) mergeSortWatt(psu, 0, (int)psu.size() - 1);
        if (!cooler.empty()) mergeSortWatt(cooler, 0, (int)cooler.size() - 1);
        if (!casing.empty()) mergeSortWatt(casing, 0, (int)casing.size() - 1);
    } else {
        cout << "\nPilihan tidak valid.\n";
        return;
    }

    tampilKategori("CPU", cpu);
    tampilKategori("Motherboard", motherboard);
    tampilKategori("RAM", ram);
    tampilKategori("GPU", gpu);
    tampilKategori("SSD", ssd);
    tampilKategori("PSU", psu);
    tampilKategori("CPU Cooler", cooler);
    tampilKategori("Casing", casing);
}

// ======================================================
// KATEGORI KOMPONEN
// ======================================================

string kategoriPC[8] = {
    "CPU",
    "Motherboard",
    "RAM",
    "GPU",
    "SSD",
    "PSU",
    "CPU Cooler",
    "Casing"
};

// ======================================================
// HITUNG CADANGAN
// ======================================================

long long hitungCadangan(vector<Komponen>& katalog, int indexMulai) {
    long long total = 0;
    for (int i = indexMulai; i < 8; i++) {
        long long termurah = 9999999999;
        for (int j = 0; j < (int)katalog.size(); j++) {
            if (katalog[j].kategori == kategoriPC[i]) {
                if (katalog[j].harga < termurah)
                    termurah = katalog[j].harga;
            }
        }
        if (termurah != 9999999999)
            total += termurah;
    }
    return total;
}

// ======================================================
// REKOMENDASI PC (DIPERBAIKI)
// ======================================================

void rekomendasiPC(vector<Komponen>& katalog) {
    long long budget;
    int mode;

    cout << "\n===== REKOMENDASI PC =====\n";
    long long minBudget = hitungCadangan(katalog, 0);
    cout << "Budget Minimum : Rp " << minBudget << endl;

    while (true) {
        cout << "Masukkan Budget : Rp " << flush;
        cin >> budget;
        if (cin.fail() || budget <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input tidak valid. Masukkan angka positif.\n";
        } else if (budget < minBudget) {
            cout << "Budget tidak cukup. Minimal budget adalah Rp " << minBudget << endl;
        } else {
            break;
        }
    }

    cout << "\n1. Performa Tertinggi\n";
    cout << "2. Low Watt\n";
    cout << "Pilihan : " << flush;
    cin >> mode;
    while (mode != 1 && mode != 2) {
        cout << "Pilihan tidak valid. Masukkan 1 atau 2: " << flush;
        cin >> mode;
    }

    // ========== PRIORITAS KOMPONEN ==========
    double bobotPrioritas[8] = { 25.0, 15.0, 10.0, 30.0, 5.0, 5.0, 5.0, 5.0 };
    long long budgetIdeal[8];
    for (int i = 0; i < 8; i++) {
        budgetIdeal[i] = (budget * bobotPrioritas[i]) / 100.0;
    }

    Komponen rakitan[8];
    long long sisaBudget = budget;
    int totalWatt = 0;
    bool sukses = true;
    string socketCPU = "";

    for (int i = 0; i < 8; i++) {
        string kategoriSekarang = kategoriPC[i];
        long long cadangan = hitungCadangan(katalog, i + 1);
        Komponen terbaik;
        terbaik.nama = "";

        if (mode == 1) {
            int skorTerbaik = -1;
            for (int j = 0; j < (int)katalog.size(); j++) {
                if (katalog[j].kategori != kategoriSekarang) continue;
                if (i == 1 && socketCPU != "" && katalog[j].socket != socketCPU) continue;
                if (katalog[j].harga + cadangan > sisaBudget) continue;

                double faktorHarga = 1.0;
                long long ideal = budgetIdeal[i];
                if (ideal > 0) {
                    double selisihPersen = abs(katalog[j].harga - ideal) / (double)ideal;
                    faktorHarga = max(0.0, 1.0 - selisihPersen);
                }
                double skor = katalog[j].performa * faktorHarga;
                if (skor > skorTerbaik) {
                    skorTerbaik = skor;
                    terbaik = katalog[j];
                }
            }
            if (terbaik.nama == "") {
                for (int j = 0; j < (int)katalog.size(); j++) {
                    if (katalog[j].kategori != kategoriSekarang) continue;
                    if (i == 1 && socketCPU != "" && katalog[j].socket != socketCPU) continue;
                    if (katalog[j].harga + cadangan > sisaBudget) continue;
                    if (terbaik.nama == "" || katalog[j].harga < terbaik.harga) {
                        terbaik = katalog[j];
                    }
                }
            }
        } else {
            int wattTerendah = INT_MAX;
            for (int j = 0; j < (int)katalog.size(); j++) {
                if (katalog[j].kategori != kategoriSekarang) continue;
                if (i == 1 && socketCPU != "" && katalog[j].socket != socketCPU) continue;
                if (katalog[j].harga + cadangan > sisaBudget) continue;
                if (katalog[j].watt < wattTerendah) {
                    wattTerendah = katalog[j].watt;
                }
            }
            if (wattTerendah != INT_MAX) {
                long long hargaTermurah = LLONG_MAX;
                for (int j = 0; j < (int)katalog.size(); j++) {
                    if (katalog[j].kategori != kategoriSekarang) continue;
                    if (i == 1 && socketCPU != "" && katalog[j].socket != socketCPU) continue;
                    if (katalog[j].harga + cadangan > sisaBudget) continue;
                    if (katalog[j].watt == wattTerendah && katalog[j].harga < hargaTermurah) {
                        hargaTermurah = katalog[j].harga;
                        terbaik = katalog[j];
                    }
                }
            }
            if (terbaik.nama == "") {
                for (int j = 0; j < (int)katalog.size(); j++) {
                    if (katalog[j].kategori != kategoriSekarang) continue;
                    if (i == 1 && socketCPU != "" && katalog[j].socket != socketCPU) continue;
                    if (katalog[j].harga + cadangan > sisaBudget) continue;
                    if (terbaik.nama == "" || katalog[j].harga < terbaik.harga) {
                        terbaik = katalog[j];
                    }
                }
            }
        }

        if (terbaik.nama == "") {
            sukses = false;
            cout << "\nGagal memilih " << kategoriSekarang << endl;
            break;
        }

        rakitan[i] = terbaik;
        sisaBudget -= terbaik.harga;
        totalWatt += terbaik.watt;
        if (i == 0) {
            socketCPU = terbaik.socket;
        }
    }

    if (!sukses) return;

    cout << "\n========== HASIL RAKITAN ==========\n\n";
    for (int i = 0; i < 8; i++) {
        cout << i + 1 << ". " << kategoriPC[i] << " : " << rakitan[i].nama << " (Rp " << rakitan[i].harga << ")\n";
    }
    cout << "\n----------------------------------\n";
    cout << "Total Harga : Rp " << budget - sisaBudget << endl;
    cout << "Sisa Budget : Rp " << sisaBudget << endl;
    cout << "Total Watt  : " << totalWatt << " W" << endl;
}

// ======================================================
// MENU UTAMA
// ======================================================

void menuUtama(vector<Komponen>& katalog) {
    int pilihan;
    do {
        cout << "\n=================================\n";
        cout << "       SMART BUILDER PC\n";
        cout << "=================================\n";
        cout << "1. Cari Komponen\n";
        cout << "2. Lihat Katalog\n";
        cout << "3. Rekomendasi PC\n";
        cout << "0. Keluar\n";
        cout << "\nPilihan : ";
        cin >> pilihan;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
        case 1:
            cariKomponen(katalog);
            break;
        case 2:
            tampilKatalog(katalog);
            break;
        case 3:
            rekomendasiPC(katalog);
            break;
        case 0:
            cout << "\nTerima kasih.\n";
            break;
        default:
            cout << "\nPilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

// ======================================================
// MAIN PROGRAM
// ======================================================

int main() {
    vector<Komponen> katalog = loadKatalog();
    if (katalog.empty()) {
        cout << "Data katalog tidak ditemukan.\n";
        return 0;
    }
    cout << "Berhasil memuat " << katalog.size() << " komponen.\n";
    menuUtama(katalog);
    return 0;
}