#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>
using namespace std;

    int nomorID = 1;

struct Konser {
    string nama, artis, tanggal, lokasi;
    int harga[3];
    int stok[3];
};

struct Pembelian {
    string kodePemesanan, namaPembeli, namaKonser, kategori, status;
    int totalHarga;
};
    Pembelian queuePembelian[100];

    int frontPembelian = 0;
    int rearPembelian = -1; 

struct Node {
    Konser data;
    Node* next;
};

struct KategoriTiket {
    string nama;
    KategoriTiket* left;
    KategoriTiket* right;
};

Node* head = NULL;
KategoriTiket* root = NULL;

string kategori[3] = {
    "VIP",
    "Regular",
    "Standing"
};

string artis[4] = {

    "Coldplay","BTS","NCT Dream","The Weeknd"
};

string genre[4] = {

    "Pop Rock","K-Pop","Dance Pop","R&B"
};

int relasiGenre[4][4] = {

    {1,0,1,0},
    {0,1,1,0},
    {0,1,1,0},
    {0,0,1,1}
};

string riwayatCancel[100];

int topCancel = -1;

void tambahKonserAwal() {

    Konser konserAwal[4] = {

        {
            "Coldplay Live Jakarta","Coldplay","12 Juni 2026","GBK Jakarta",
            {3000000,1500000,800000},
            {50,100,150}
        },

        {
            "NCT Dream Tour","NCT Dream","20 Juli 2026","ICE BSD",
            {2500000,1200000,700000},
            {40,90,120}
        },

        {
            "BTS World Tour ARIRANG","BTS","26-27 Desember 2026","GBK Jakarta",
            {4500000,3650000,2800000},
            {50,80,200}
        },

        {
            "The Weeknd - After Hours Til Dawn","The Weeknd","26-27 September 2026","JIS Jakarta",
            {12700000,7500000,3300000},
            {100,150,200}
        }
    };

    for (int i = 0; i < 4; i++) {

        Node* baru = new Node;

        baru->data = konserAwal[i];
        baru->next = NULL;

        if (head == NULL) {

            head = baru;
        }

        else {

            Node* temp = head;

            while (temp->next != NULL) {

                temp = temp->next;
            }

            temp->next = baru;
        }
    }
}

void tampilKonser() {

    if (head == NULL) {

        cout << "\nBelum ada konser!\n";
        return;
    }

    Node* temp = head;

    int nomor = 1;

    cout << "\n====================================================";
    cout << "\n                 DAFTAR KONSER";
    cout << "\n====================================================";

    while (temp != NULL) {

        cout << "\n\n[" << nomor << "] "
             << temp->data.nama;

        cout << "\n----------------------------------------------------";

        cout << "\nArtis     : "
             << temp->data.artis;

        cout << "\nTanggal   : "
             << temp->data.tanggal;

        cout << "\nLokasi    : "
             << temp->data.lokasi;

        cout << "\n\nKategori Tiket :";

        for (int j = 0; j < 3; j++) {

            cout << "\n- "
                 << left << setw(10)
                 << kategori[j]

                 << " Rp"
                 << setw(10)
                 << temp->data.harga[j]

                 << " Stok : "
                 << temp->data.stok[j];
        }

        nomor++;
        temp = temp->next;
    }

    cout << endl;
}

void urutkanKonser() {

    if (head == NULL) {

        cout << "\nData konser kosong!\n";
        return;
    }

    for (Node* i = head; i != NULL; i = i->next) {

        for (Node* j = i->next; j != NULL; j = j->next) {

            if (i->data.harga[2] > j->data.harga[2]) {

                swap(i->data, j->data);
            }
        }
    }

    cout << "\n          KONSER DARI HARGA TERMURAH";
    

    tampilKonser();
}

void tampilGenreArtis() {

    cout << "\n====================================================";
    cout << "\n                 GENRE ARTIS";
    cout << "\n====================================================";

    for (int i = 0; i < 4; i++) {

        cout << "\n"
             << artis[i]
             << " genre musik : ";

        for (int j = 0; j < 4; j++) {

            if (relasiGenre[i][j] == 1) {

                cout << "\n- "
                     << genre[j];
            }
        }

        cout << endl;
    }
}

void buatKategori() {

    root = new KategoriTiket;

    root->nama = "VIP";
    root->left = NULL;
    root->right = NULL;

    root->left = new KategoriTiket;

    root->left->nama = "Regular";
    root->left->left = NULL;
    root->left->right = NULL;

    root->right = new KategoriTiket;

    root->right->nama = "Standing";
    root->right->left = NULL;
    root->right->right = NULL;
}


void tampilKategori(KategoriTiket* node, int level = 0) {

    if (node != NULL) {

        for (int i = 0; i < level; i++) {

            cout << "   ";
        }

        if (level == 0) {

            cout << "Kategori Utama : ";
        }

        else {

            cout << "|-- ";
        }

        cout << node->nama << endl;

        tampilKategori(node->left, level + 1);

        tampilKategori(node->right, level + 1);
    }
}

void pesanTiket() {

    tampilKonser();
    
    stringstream ss;
    ss << "TKB" << nomorID++;

    string id = ss.str();
    string nama;

    int pilihKonser;
    int pilihKategori;
    int jumlah;
    int bayar;

    cout << "\n====================================================";
    cout << "\n                  PESAN TIKET";
    cout << "\n====================================================\n";

    cin.ignore();
    
    cout << "ID Pemesan   : " << id;
    cout << "\nNama Pemesan : ";
    getline(cin, nama);

    cout << "\nPilih Konser : ";
    cin >> pilihKonser;

    cout << "\n1. VIP";
    cout << "\n2. Regular";
    cout << "\n3. Standing";

    cout << "\nKategori : ";
    cin >> pilihKategori;

    cout << "Jumlah tiket : ";
    cin >> jumlah;

    cout << "\n1. QRIS";
    cout << "\n2. Bank Transfer";

    cout << "\nPilih pembayaran : ";
    cin >> bayar;

    Node* temp = head;

    int nomor = 1;

    while (temp != NULL && nomor < pilihKonser) {

        temp = temp->next;
        nomor++;
    }

    if (temp == NULL) {

        cout << "\nKonser tidak ditemukan!\n";
        return;
    }

    pilihKategori--;

    if (jumlah > temp->data.stok[pilihKategori]) {

        cout << "\nStok tiket tidak cukup!\n";
        return;
    }

    temp->data.stok[pilihKategori] -= jumlah;

    int total =
    temp->data.harga[pilihKategori] * jumlah;
    
    rearPembelian++;

    queuePembelian[rearPembelian].namaPembeli = nama;
    queuePembelian[rearPembelian].namaKonser = temp->data.nama;
    queuePembelian[rearPembelian].kategori = kategori[pilihKategori];
    queuePembelian[rearPembelian].totalHarga =total;
    queuePembelian[rearPembelian].status = "Sukses";
    queuePembelian[rearPembelian].kodePemesanan = id;

    cout << "\n====================================================";
    cout << "\n                STRUK PEMESANAN";
    cout << "\n====================================================";

    cout << "\nID Pemesanan : " << id;

    cout << "\nNama Pemesan : " << nama;

    cout << "\n\n---------------- DETAIL KONSER ----------------";

    cout << "\nNama Konser  : "
         << temp->data.nama;

    cout << "\nKategori     : "
         << kategori[pilihKategori];

    cout << "\nJumlah Tiket : "
         << jumlah;

    cout << "\n\n---------------- PEMBAYARAN -------------------";

    cout << "\nMetode Bayar : "
         << (bayar == 1 ? "QRIS" : "Bank Transfer");

    cout << "\nTotal Bayar  : Rp"
         << total;
    cout << "\n\nTERIMA KASIH TELAH MEMESAN <3\n";
}

void cancelTiket() {
    cin.ignore();

    string nama;
    int hari;

    cout << "\n========== CANCEL TIKET ==========\n";

    cout << "Nama Pemesan : ";
    getline(cin, nama);
    
    cout << "Hari setelah pembayaran : ";
    cin >> hari;
    
    if (hari>3) {
    	cout << "Refund gagal!\n";
    
    return;
	}

    topCancel++;
    riwayatCancel[topCancel] = nama;
    
    for (int i = 0; i <= rearPembelian; i++) {

    if (queuePembelian[i].namaPembeli == nama) {

        queuePembelian[i].status = "Dibatalkan";
        break;
    }
} cout << "Refund berhasil\n";
}

void tambahKonser() {

    Node* baru = new Node;

    cin.ignore();

    cout << "\n========== TAMBAH DATA KONSER ==========\n";

    cout << "Nama Konser : ";
    getline(cin, baru->data.nama);

    cout << "Artis : ";
    getline(cin, baru->data.artis);

    cout << "Tanggal : ";
    getline(cin, baru->data.tanggal);

    cout << "Lokasi : ";
    getline(cin, baru->data.lokasi);

    for (int i = 0; i < 3; i++) {

        cout << "Harga "
             << kategori[i]
             << " : ";

        cin >> baru->data.harga[i];

        cout << "Stok "
             << kategori[i]
             << " : ";

        cin >> baru->data.stok[i];
    }

    baru->next = NULL;

    if (head == NULL) {

        head = baru;
    }

    else {

        Node* temp = head;

        while (temp->next != NULL) {

            temp = temp->next;
        }

        temp->next = baru;
    }

    cout << "\nKonser berhasil ditambahkan!\n";
}

void hapusKonser() {

    if (head == NULL) {

        cout << "\nData konser kosong!\n";
        return;
    }

    cin.ignore();

    string cari;

    cout << "\n========== HAPUS DATA KONSER ==========\n";

    cout << "Nama konser : ";
    getline(cin, cari);

    Node* temp = head;
    Node* prev = NULL;

    while (temp != NULL &&
           temp->data.nama != cari) {

        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {

        cout << "\nKonser tidak ditemukan!\n";
        return;
    }

    if (prev == NULL) {

        head = head->next;
    }

    else {

        prev->next = temp->next;
    }

    delete temp;

    cout << "\nKonser berhasil dihapus!\n";
}

void tampilDataPembelian() {

    if (rearPembelian < frontPembelian) {

        cout << "\nBelum ada data pembelian!\n";
        return;
    }

    cout << "\n========== DATA PEMBELIAN ==========\n";

    for (int i = frontPembelian;
         i <= rearPembelian;
         i++) {
        cout << "\nID Pembeli   : " 
	         << queuePembelian[i].kodePemesanan;

        cout << "\nNama Pembeli : "
             << queuePembelian[i].namaPembeli;

        cout << "\nNama Konser  : "
             << queuePembelian[i].namaKonser;

        cout << "\nKategori     : "
             << queuePembelian[i].kategori;

        cout << "\nTotal Harga  : Rp"
             << queuePembelian[i].totalHarga;
             
        cout << "\nStatus       : "
             << queuePembelian[i].status;

        cout << "\n-----------------------------------";
    }

    cout << endl;
}

void menuAdmin() {

    string password;

    int pilih;

    cin.ignore();

    cout << "\n========== MENU ADMIN ==========\n";

    cout << "Password : ";
    getline(cin, password);

    if (password != "sayang") {

        cout << "\nPassword salah!\n";
        return;
    }

    do {

        cout << "\n========== MENU ADMIN ==========\n";

        cout << "1. Tambah Data Konser\n";
        cout << "2. Hapus Data Konser\n";
        cout << "3. Data Pembelian\n";
        cout << "4. Riwayat Cancel\n";
        cout << "5. Keluar\n";

        cout << "\nPilih menu : ";
        cin >> pilih;
   
    switch(pilih) {

case 1:
    tambahKonser();
    break;

case 2:
    hapusKonser();
    break;

case 3:
    tampilDataPembelian();
    break;

case 4:

    if (topCancel == -1) {

        cout << "\nBelum ada cancel tiket!\n";
    }

    else {

        cout << "\n========== RIWAYAT CANCEL ==========\n";

        for (int i = topCancel; i >= 0; i--) {

            cout << i + 1
                 << ". "
                 << riwayatCancel[i]
                 << endl;
        }
    }

    break;

case 5:
    cout << "\nKeluar dari menu admin...\n";
    break;

default:
    cout << "\nMenu tidak tersedia!\n";
}

} while(pilih != 5);
}

int main() {

    tambahKonserAwal();

    buatKategori();

    int menu;

    do {

        cout << "\n====================================================";
        cout << "\n        MENU SISTEM PEMESANAN TIKET KONSER";
        cout << "\n====================================================";

        cout << "\n1. Tampilkan Konser";
        cout << "\n2. Urutkan Konser";
        cout << "\n3. Genre Artis";
        cout << "\n4. Pesan Tiket";
        cout << "\n5. Cancel Tiket";
        cout << "\n6. Struktur Kategori Tiket";
        cout << "\n7. Menu Admin";
        cout << "\n8. Exit";

        cout << "\n\nPilih menu : ";
        cin >> menu;

        switch(menu) {

            case 1:
                tampilKonser();
                break;

            case 2:
                urutkanKonser();
                break;

            case 3:
                tampilGenreArtis();
                break;

            case 4:
                pesanTiket();
                break;

            case 5:
                cancelTiket();
                break;

            case 6:

                cout << "\n====================================================";
                cout << "\n          STRUKTUR KATEGORI TIKET";
                cout << "\n====================================================\n";

                tampilKategori(root);

                break;

            case 7:
                menuAdmin();
                break;

            case 8:
                cout << "\nProgram selesai!\n";
                break;

            default:
                cout << "\nMenu tidak tersedia!\n";
        }

    } while(menu != 8);

    return 0;
}
