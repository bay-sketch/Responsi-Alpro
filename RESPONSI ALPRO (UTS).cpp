#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Buku {
    string kodeBuku;
    string judulBuku;
    string penulis;
    int stokBuku;
};

const int MaxBuku = 100;
Buku daftarBuku[MaxBuku];
int jumlahBuku = 0;

int hitungTotalStokRekursif(int index) {
    if (index >= jumlahBuku) {
        return 0;
    }
    return daftarBuku[index].stokBuku + hitungTotalStokRekursif(index + 1);
}

void muatDataDariFile() {
    ifstream file("buku.txt");
    if (file.is_open()) {
        while (jumlahBuku < MaxBuku && file >> daftarBuku[jumlahBuku].kodeBuku) {
            file.ignore(); 
            getline(file, daftarBuku[jumlahBuku].judulBuku);
            getline(file, daftarBuku[jumlahBuku].penulis);
            file >> daftarBuku[jumlahBuku].stokBuku;
            file.ignore(); 
            jumlahBuku++;
        }
        file.close();
    }
}

void simpanDataKeFile() {
    ofstream file("buku.txt");
    if (file.is_open()) {
        for (int i = 0; i < jumlahBuku; i++) {
            file << daftarBuku[i].kodeBuku << "\n";
            file << daftarBuku[i].judulBuku << "\n";
            file << daftarBuku[i].penulis << "\n";
            file << daftarBuku[i].stokBuku << "\n";
        }
        file.close();
        cout << "Data berhasil disimpan ke file buku.txt!\n";
    } else {
        cout << "Gagal menyimpan data ke file.\n";
    }
}

int main() {
    const string USERNAME = "BayuRiskiPatoni"; 
    const string PASSWORD = "2500018198"; 

    string username, password;
    bool loginBerhasil = false;

    cout << "=====================\n";
    do {
        cout << "Masukan Username: ";
        cin >> username;
        cout << "Masukan Password: ";
        cin >> password;

        if (username == USERNAME && password == PASSWORD) {
            cout << "Login Berhasil!\n\n";
            loginBerhasil = true;
        } else {
            cout << "Username atau Password salah! Silakan coba lagi.\n\n";
        }
    } while (!loginBerhasil);

    muatDataDariFile();

    int pilihanMenu;
    do {
        cout << "====== MENU UTAMA ======\n";
        cout << "1. Tambah Buku\n";
        cout << "2. Hapus Buku\n";
        cout << "3. Lihat Buku\n";
        cout << "4. Keluar\n";
        cout << "Pilih menu (1-4): ";
        cin >> pilihanMenu;
        cout << "------------------------\n";

        switch (pilihanMenu) {
            case 1: {
                if (jumlahBuku >= MaxBuku) {
                    cout << "Kapasitas penyimpanan buku penuh!\n\n";
                    break;
                }
                
                cout << "Masukkan Kode Buku  : ";
                cin >> daftarBuku[jumlahBuku].kodeBuku;
                cin.ignore(); 
                cout << "Masukkan Judul Buku : ";
                getline(cin, daftarBuku[jumlahBuku].judulBuku);
                cout << "Masukkan Penulis    : ";
                getline(cin, daftarBuku[jumlahBuku].penulis);
                cout << "Masukkan Stok Buku  : ";
                cin >> daftarBuku[jumlahBuku].stokBuku;

                jumlahBuku++;
                cout << "Buku berhasil ditambahkan!\n\n";
                break;
            }
            case 2: {
                if (jumlahBuku == 0) {
                    cout << "Belum ada data buku.\n\n";
                    break;
                }

                string kodeHapus;
                cout << "Masukkan Kode Buku yang akan dihapus: ";
                cin >> kodeHapus;

                int indexKetemu = -1;
                for (int i = 0; i < jumlahBuku; i++) {
                    if (daftarBuku[i].kodeBuku == kodeHapus) {
                        indexKetemu = i;
                        break;
                    }
                }

                if (indexKetemu != -1) {
                    for (int i = indexKetemu; i < jumlahBuku - 1; i++) {
                        daftarBuku[i] = daftarBuku[i + 1];
                    }
                    jumlahBuku--;
                    cout << "Buku dengan kode " << kodeHapus << " berhasil dihapus.\n\n";
                } else {
                    cout << "Kode buku tidak ditemukan.\n\n";
                }
                break;
            }
            case 3: {
                if (jumlahBuku == 0) {
                    cout << "Belum ada data buku di perpustakaan.\n\n";
                    break;
                }

                cout << "=== DAFTAR SEMUA BUKU ===\n";
                for (int i = 0; i < jumlahBuku; i++) {
                    cout << "Buku ke-" << (i + 1) << endl;
                    cout << "Kode   : " << daftarBuku[i].kodeBuku << endl;
                    cout << "Judul  : " << daftarBuku[i].judulBuku << endl;
                    cout << "Penulis: " << daftarBuku[i].penulis << endl;
                    cout << "Stok   : " << daftarBuku[i].stokBuku << endl;
                    cout << "------------------------\n";
                }

                int totalStok = hitungTotalStokRekursif(0);
                cout << "Total Seluruh Stok Buku di Perpustakaan: " << totalStok << " eksemplar.\n\n";
                break;
            }
            case 4:
                simpanDataKeFile();
                cout << "Terima kasih!\n";
                break;
            
            default:
                cout << "Pilihan tidak valid! masukkan angka 1-4.\n\n";
                break;
        }
    } while (pilihanMenu != 4);

    return 0;
}
