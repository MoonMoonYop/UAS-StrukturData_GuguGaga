
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <unordered_map>
#include <climits>
using namespace std;

struct Paket {
    int id;
    string nama;
    string kategori;
    int biaya;
};

struct Transaksi {
    int id;
    vector<int> daftarPaket;
    int totalBiaya;
    Transaksi* next;
};

const int JUMLAH = 20;
const int V = 10;

Paket paket[JUMLAH] = {
    {101, "Laptop Kerja 14 Inch", "Elektronik", 45000},
    {102, "Monitor LED 24 Inch", "Elektronik", 65000},
    {103, "Keyboard Mechanical", "Elektronik", 25000},
    {104, "Powerbank 20.000 mAh", "Elektronik", 20000},
    {105, "Printer Inkjet", "Elektronik", 75000},
    {106, "Berkas Kontrak Kerja", "Dokumen", 15000},
    {107, "Ijazah & Transkrip", "Dokumen", 18000},
    {108, "Sertifikat Tanah", "Dokumen", 22000},
    {109, "Buku Katalog Produk", "Dokumen", 12000},
    {110, "Dokumen Pajak Tahunan", "Dokumen", 16000},
    {111, "Jaket Denim Tebal", "Pakaian", 28000},
    {112, "Sepatu Lari Olahraga", "Pakaian", 32000},
    {113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000},
    {114, "Tas Ransel Gunung", "Pakaian", 40000},
    {115, "Kaos Polos (1 Lus in)", "Pakaian", 35000},
    {116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000},
    {117, "Kue Kering Lebaran", "Makanan", 30000},
    {118, "Madu Hutan Murni", "Makanan", 26000},
    {119, "Keripik Pisang Cokelat", "Makanan", 14000},
    {120, "Rendang Kemasan Vakum", "Makanan", 28000}
};

unordered_map<int, int> hashPaket;
unordered_map<int, Transaksi*> hashTransaksi;

vector<int> manifest;

Transaksi* riwayat = nullptr;

int nomorTransaksi = 1001;

int graph[V][V] = {
    {0,4,6,5,0,0,0,0,0,0},
    {4,0,0,0,7,3,0,0,0,0},
    {6,0,0,2,0,0,8,0,0,0},
    {5,0,2,0,0,6,4,0,0,0},
    {0,7,0,0,0,0,0,5,4,9},
    {0,3,0,6,0,0,0,4,0,10},
    {0,0,8,4,0,0,0,0,0,3},
    {0,0,0,0,5,4,0,0,2,0},
    {0,0,0,0,4,0,0,2,0,6},
    {0,0,0,0,9,10,3,0,6,0}
};

void tampilPaket(Paket p) {
    cout << left << setw(6) << p.id
         << setw(35) << p.nama
         << setw(15) << p.kategori
         << "Rp " << p.biaya << endl;
}

void tampilSemuaPaket() {
    cout << "\n========== DATA PAKET ==========\n";
    cout << left << setw(6) << "ID"
         << setw(35) << "Nama Barang"
         << setw(15) << "Kategori"
         << "Biaya Dasar\n";

    for (int i = 0; i < JUMLAH; i++) {
        tampilPaket(paket[i]);
    }
}

// 1. SORTING

void sortingPaket() {
    int pilihan;
    vector<Paket> data(paket, paket + JUMLAH);

    cout << "\n=== SORTING PAKET ===\n";
    cout << "1. Berdasarkan Kategori\n";
    cout << "2. Berdasarkan Biaya Termurah\n";
    cout << "3. Berdasarkan Biaya Termahal\n";
    cout << "Pilih: ";
    cin >> pilihan;

    if (pilihan == 1) {
        sort(data.begin(), data.end(),
             [](Paket a, Paket b) {
                 if (a.kategori == b.kategori)
                     return a.biaya < b.biaya;
                 return a.kategori < b.kategori;
             });
    }
    else if (pilihan == 2) {
        sort(data.begin(), data.end(),
             [](Paket a, Paket b) {
                 return a.biaya < b.biaya;
             });
    }
    else if (pilihan == 3) {
        sort(data.begin(), data.end(),
             [](Paket a, Paket b) {
                 return a.biaya > b.biaya;
             });
    }
    else {
        cout << "Pilihan tidak valid!\n";
        return;
    }

    cout << "\nHasil Sorting:\n";
    cout << left << setw(6) << "ID"
         << setw(35) << "Nama Barang"
         << setw(15) << "Kategori"
         << "Biaya Dasar\n";

    for (Paket p : data) {
        tampilPaket(p);
    }
}

// 2. HASH TABLE

void pencarianID() {
    int id;

    cout << "\nMasukkan ID Paket: ";
    cin >> id;

    if (hashPaket.find(id) != hashPaket.end()) {
        int index = hashPaket[id];

        cout << "\nPaket Ditemukan:\n";
        cout << left << setw(6) << "ID"
             << setw(35) << "Nama Barang"
             << setw(15) << "Kategori"
             << "Biaya Dasar\n";

        tampilPaket(paket[index]);
    }
    else {
        cout << "Paket tidak ditemukan!\n";
    }
}

// 3. SEARCHING

void pencarianLinear() {
    string kata;
    bool ditemukan = false;

    cin.ignore();

    cout << "\nMasukkan Nama Barang / Kategori: ";
    getline(cin, kata);

    cout << "\nHasil Pencarian:\n";

    for (int i = 0; i < JUMLAH; i++) {
        if (paket[i].nama.find(kata) != string::npos ||
            paket[i].kategori.find(kata) != string::npos) {

            tampilPaket(paket[i]);
            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Data tidak ditemukan!\n";
    }
}

void pencarianBiaya() {
    int minimum, maksimum;

    cout << "\nMasukkan Biaya Minimum: ";
    cin >> minimum;

    cout << "Masukkan Biaya Maksimum: ";
    cin >> maksimum;

    if (minimum > maksimum) {
        cout << "Rentang biaya tidak valid!\n";
        return;
    }

    vector<Paket> data(paket, paket + JUMLAH);

    sort(data.begin(), data.end(),
         [](Paket a, Paket b) {
             return a.biaya < b.biaya;
         });

    auto awal = lower_bound(
        data.begin(), data.end(), minimum,
        [](Paket a, int nilai) {
            return a.biaya < nilai;
        });

    auto akhir = upper_bound(
        data.begin(), data.end(), maksimum,
        [](int nilai, Paket a) {
            return nilai < a.biaya;
        });

    cout << "\nHasil Pencarian Biaya:\n";

    if (awal == akhir) {
        cout << "Tidak ada paket dalam rentang biaya tersebut.\n";
        return;
    }

    for (auto it = awal; it != akhir; it++) {
        tampilPaket(*it);
    }
}

void menuSearching() {
    int pilihan;

    cout << "\n=== PENCARIAN PAKET ===\n";
    cout << "1. Linear Search (Nama / Kategori)\n";
    cout << "2. Binary Search (Rentang Biaya)\n";
    cout << "Pilih: ";
    cin >> pilihan;

    if (pilihan == 1)
        pencarianLinear();
    else if (pilihan == 2)
        pencarianBiaya();
    else
        cout << "Pilihan tidak valid!\n";
}

// 4. MANIFEST DAN RIWAYAT TRANSAKSI

void tambahManifest() {
    int id;

    cout << "\nMasukkan ID Paket: ";
    cin >> id;

    if (hashPaket.find(id) == hashPaket.end()) {
        cout << "ID Paket tidak ditemukan!\n";
        return;
    }

    if (find(manifest.begin(), manifest.end(), id)
        != manifest.end()) {
        cout << "Paket sudah ada dalam manifest!\n";
        return;
    }

    manifest.push_back(id);

    cout << "Paket berhasil ditambahkan ke manifest.\n";
}

void hapusManifest() {
    int id;

    cout << "\nMasukkan ID Paket yang ingin dihapus: ";
    cin >> id;

    auto it = find(manifest.begin(), manifest.end(), id);

    if (it != manifest.end()) {
        manifest.erase(it);
        cout << "Paket berhasil dihapus dari manifest.\n";
    }
    else {
        cout << "Paket tidak ditemukan dalam manifest!\n";
    }
}

void tampilManifest() {
    cout << "\n========== MANIFEST ==========\n";

    if (manifest.empty()) {
        cout << "Manifest masih kosong.\n";
        return;
    }

    int total = 0;

    for (int id : manifest) {
        int index = hashPaket[id];

        tampilPaket(paket[index]);
        total += paket[index].biaya;
    }

    cout << "Total Biaya: Rp " << total << endl;
}

void prosesPengiriman() {
    if (manifest.empty()) {
        cout << "Manifest masih kosong!\n";
        return;
    }

    Transaksi* baru = new Transaksi;

    baru->id = nomorTransaksi++;
    baru->totalBiaya = 0;
    baru->daftarPaket = manifest;

    for (int id : manifest) {
        baru->totalBiaya += paket[hashPaket[id]].biaya;
    }

    baru->next = riwayat;
    riwayat = baru;

    hashTransaksi[baru->id] = baru;

    cout << "\nPengiriman berhasil diproses!\n";
    cout << "ID Transaksi: " << baru->id << endl;
    cout << "Jumlah Paket: " << baru->daftarPaket.size() << endl;
    cout << "Total Biaya: Rp " << baru->totalBiaya << endl;

    manifest.clear();
}

void detailTransaksi() {
    int id;

    cout << "\nMasukkan ID Transaksi: ";
    cin >> id;

    if (hashTransaksi.find(id) == hashTransaksi.end()) {
        cout << "Transaksi tidak ditemukan!\n";
        return;
    }

    Transaksi* t = hashTransaksi[id];

    cout << "\n========== DETAIL TRANSAKSI ==========\n";
    cout << "ID Transaksi: " << t->id << endl;

    cout << "\nDaftar Paket:\n";

    for (int idPaket : t->daftarPaket) {
        tampilPaket(paket[hashPaket[idPaket]]);
    }

    cout << "Total Biaya: Rp " << t->totalBiaya << endl;
}

void menuManifest() {
    int pilihan;

    do {
        cout << "\n=== MANIFEST & RIWAYAT ===\n";
        cout << "1. Tambah Paket\n";
        cout << "2. Hapus Paket\n";
        cout << "3. Lihat Manifest\n";
        cout << "4. Proses Pengiriman\n";
        cout << "5. Detail Riwayat Transaksi\n";
        cout << "0. Kembali\n";
        cout << "Pilih: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                tambahManifest();
                break;
            case 2:
                hapusManifest();
                break;
            case 3:
                tampilManifest();
                break;
            case 4:
                prosesPengiriman();
                break;
            case 5:
                detailTransaksi();
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);
}

// 5. GRAPH TRAVERSAL BFS DAN DFS

void BFS(int awal) {
    bool dikunjungi[V] = {false};
    queue<int> q;

    dikunjungi[awal] = true;
    q.push(awal);

    cout << "\nUrutan BFS: ";

    while (!q.empty()) {
        int sekarang = q.front();
        q.pop();

        cout << sekarang << " ";

        for (int i = 0; i < V; i++) {
            if (graph[sekarang][i] != 0 &&
                !dikunjungi[i]) {

                dikunjungi[i] = true;
                q.push(i);
            }
        }
    }

    cout << endl;
}

void DFS(int awal) {
    bool dikunjungi[V] = {false};
    stack<int> s;

    s.push(awal);

    cout << "\nUrutan DFS: ";

    while (!s.empty()) {
        int sekarang = s.top();
        s.pop();

        if (!dikunjungi[sekarang]) {
            dikunjungi[sekarang] = true;
            cout << sekarang << " ";

            for (int i = V - 1; i >= 0; i--) {
                if (graph[sekarang][i] != 0 &&
                    !dikunjungi[i]) {
                    s.push(i);
                }
            }
        }
    }

    cout << endl;
}

void menuTraversal() {
    int awal;

    cout << "\nMasukkan Titik Awal (0-9): ";
    cin >> awal;

    if (awal < 0 || awal >= V) {
        cout << "Titik tidak valid!\n";
        return;
    }

    BFS(awal);
    DFS(awal);
}

// 6. SHORTEST PATH DIJKSTRA

void dijkstra(int awal, int tujuan) {
    int jarak[V];
    int sebelumnya[V];

    bool dikunjungi[V] = {false};

    for (int i = 0; i < V; i++) {
        jarak[i] = INT_MAX;
        sebelumnya[i] = -1;
    }

    jarak[awal] = 0;

    for (int i = 0; i < V; i++) {
        int u = -1;

        for (int j = 0; j < V; j++) {
            if (!dikunjungi[j] &&
                (u == -1 || jarak[j] < jarak[u])) {
                u = j;
            }
        }

        if (u == -1 || jarak[u] == INT_MAX)
            break;

        dikunjungi[u] = true;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] != 0 &&
                !dikunjungi[v] &&
                jarak[u] + graph[u][v] < jarak[v]) {

                jarak[v] = jarak[u] + graph[u][v];
                sebelumnya[v] = u;
            }
        }
    }

    if (jarak[tujuan] == INT_MAX) {
        cout << "Rute tidak ditemukan!\n";
        return;
    }

    vector<int> rute;

    for (int v = tujuan; v != -1; v = sebelumnya[v]) {
        rute.push_back(v);
    }

    reverse(rute.begin(), rute.end());

    cout << "\nRute Terpendek: ";

    for (int kota : rute) {
        cout << kota;

        if (kota != tujuan)
            cout << " -> ";
    }

    cout << "\nTotal Jarak: " << jarak[tujuan] << " km";

    int biaya = jarak[tujuan] * 4000;

    cout << "\nOngkos Kirim: Rp "
         << biaya << endl;
}

void menuShortestPath() {
    int tujuan;

    cout << "\nGudang Pusat: Titik 0\n";
    cout << "Masukkan Kota Tujuan (1-9): ";
    cin >> tujuan;

    if (tujuan < 1 || tujuan >= V) {
        cout << "Tujuan tidak valid!\n";
        return;
    }

    dijkstra(0, tujuan);
}

// 7. MINIMUM SPANNING TREE KRUSKAL

struct Edge {
    int asal;
    int tujuan;
    int bobot;
};

int parent[V];

int findParent(int x) {
    if (parent[x] != x)
        parent[x] = findParent(parent[x]);

    return parent[x];
}

void gabung(int a, int b) {
    int rootA = findParent(a);
    int rootB = findParent(b);

    parent[rootA] = rootB;
}

void minimumSpanningTree() {
    vector<Edge> edges;

    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            if (graph[i][j] != 0) {
                edges.push_back({i, j, graph[i][j]});
            }
        }
    }

    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b) {
             return a.bobot < b.bobot;
         });

    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }

    int totalJarak = 0;
    int jumlahEdge = 0;

    cout << "\n========== MINIMUM SPANNING TREE ==========\n";

    cout << left << setw(12) << "Koneksi"
         << "Jarak (km)\n";

    for (Edge e : edges) {
        if (findParent(e.asal) != findParent(e.tujuan)) {

            gabung(e.asal, e.tujuan);

            cout << e.asal << " - " << e.tujuan
                 << setw(7) << ""
                 << e.bobot << endl;

            totalJarak += e.bobot;
            jumlahEdge++;
        }

        if (jumlahEdge == V - 1)
            break;
    }

    cout << "\nTotal Jarak Minimum: "
         << totalJarak << " km";

    cout << "\nTotal Biaya Operasional: Rp "
         << totalJarak * 4000 << endl;
}

// MENU UTAMA

int main() {

    for (int i = 0; i < JUMLAH; i++) {
        hashPaket[paket[i].id] = i;
    }

    int pilihan;

    do {
        cout << "\n";
        cout << "========================================\n";
        cout << "       FASTTRACK LOGISTICS SYSTEM       \n";
        cout << "========================================\n";
        cout << "1. Urutkan Daftar Paket \n";
        cout << "2. Pencarian Paket Berdasarkan ID \n";
        cout << "3. Pencarian Nama / Kategori / Biaya\n";
        cout << "4. Manifest & Riwayat Transaksi\n";
        cout << "5. Penelusuran Jaringan Cabang \n";
        cout << "6. Hitung Rute Terpendek \n";
        cout << "7. Perencanaan Jalur Distribusi \n";
        cout << "0. Keluar\n";
        cout << "========================================\n";
        cout << "Pilih Menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                sortingPaket();
                break;

            case 2:
                pencarianID();
                break;

            case 3:
                menuSearching();
                break;

            case 4:
                menuManifest();
                break;

            case 5:
                menuTraversal();
                break;

            case 6:
                menuShortestPath();
                break;

            case 7:
                minimumSpanningTree();
                break;

            case 0:
                cout << "Terima kasih telah menggunakan FastTrack Logistics.\n";
                break;

            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);

    while (riwayat != nullptr) {
        Transaksi* hapus = riwayat;
        riwayat = riwayat->next;
        delete hapus;
    }

    return 0;
}
