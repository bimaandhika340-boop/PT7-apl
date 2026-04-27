#include <iostream>
#include <stdexcept>
using namespace std;

// USER DEFINED EXCEPTION
class InputTidakValid : public exception {
public:
    const char* what() const throw() {
        return "Input tidak valid!";
    }
};

// Struct
struct User {
    string username; 
    string password; 
};

struct Sepatu {
    string nama;
    int harga;
    int stok;
};

// REKURSIF TAMPIL
void tampil(Sepatu *data, int n, int i = 0) {
    if (i >= n) return;

    cout << i + 1 << ". " 
         << data[i].nama << " | Rp" 
         << data[i].harga << " | Stok: " 
         << data[i].stok << endl;

    tampil(data, n, i + 1);
}

// LOGIN
void login(User *u) {
    string user, pass;
    int coba = 3;

    while (coba--) {
        try {
            cout << "\nLogin\n";
            cout << "Username: "; cin >> user;
            cout << "Password: "; cin >> pass;

            if (user != u->username || pass != u->password) {
                throw InputTidakValid();
            }

            cout << "Berhasil login!\n";
            return;

        } catch (exception &e) {
            cout << "Error: " << e.what() 
                 << " | Sisa: " << coba << endl;
        }
    }
    exit(0);
}

// CRUD
void tambah(Sepatu *data, int *jml) {
    try {
        cout << "\nTambah Sepatu\n";
        cout << "Nama : "; cin >> data[*jml].nama;
        cout << "Harga: "; cin >> data[*jml].harga;
        cout << "Stok : "; cin >> data[*jml].stok;

        if (data[*jml].harga < 0 || data[*jml].stok < 0) {
            throw InputTidakValid();
        }

        (*jml)++;
    } catch (exception &e) {
        cout << "Error: " << e.what() << endl;
    }
}

void lihat(Sepatu *data, int jml) {
    try {
        if (jml == 0) {
            throw runtime_error("Data kosong");
        }
        tampil(data, jml);
    } catch (exception &e) {
        cout << "Error: " << e.what() << endl;
    }
}

void ubah(Sepatu *data, int jml) {
    try {
        int pilih;
        lihat(data, jml);

        cout << "Pilih nomor: ";
        cin >> pilih;

        if (pilih <= 0 || pilih > jml) {
            throw InputTidakValid();
        }

        cout << "Nama baru : "; cin >> data[pilih-1].nama;
        cout << "Harga baru: "; cin >> data[pilih-1].harga;
        cout << "Stok baru : "; cin >> data[pilih-1].stok;

    } catch (exception &e) {
        cout << "Error: " << e.what() << endl;
    }
}

void hapus(Sepatu *data, int *jml) {
    try {
        int pilih;
        lihat(data, *jml);

        cout << "Pilih nomor: ";
        cin >> pilih;

        if (pilih <= 0 || pilih > *jml) {
            throw InputTidakValid();
        }

        for (int i = pilih - 1; i < *jml - 1; i++) {
            data[i] = data[i+1];
        }
        (*jml)--;

    } catch (exception &e) {
        cout << "Error: " << e.what() << endl;
    }
}

// SORTING (tidak perlu exception)
void bubbleSortHarga(Sepatu *data, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (data[j].harga > data[j+1].harga) {
                swap(data[j], data[j+1]);
            }
        }
    }
    cout << "Sorting harga ASCENDING\n";
}

void selectionSortNama(Sepatu *data, int n) {
    for (int i = 0; i < n-1; i++) {
        int max = i;
        for (int j = i+1; j < n; j++) {
            if (data[j].nama > data[max].nama) {
                max = j;
            }
        }
        swap(data[i], data[max]);
    }
    cout << "Sorting nama DESCENDING\n";
}

void insertionSortStok(Sepatu *data, int n) {
    for (int i = 1; i < n; i++) {
        Sepatu key = data[i];
        int j = i - 1;

        while (j >= 0 && data[j].stok < key.stok) {
            data[j+1] = data[j];
            j--;
        }
        data[j+1] = key;
    }
    cout << "Sorting stok DESCENDING\n";
}

// SEARCHING
void cariNama(Sepatu *data, int n) {
    try {
        string key;
        cout << "Masukkan nama sepatu: ";
        cin >> key;

        bool ketemu = false;
        for (int i = 0; i < n; i++) {
            if (data[i].nama == key) {
                cout << "Ditemukan:\n";
                cout << data[i].nama << " | Rp" 
                     << data[i].harga << " | Stok: " 
                     << data[i].stok << endl;
                ketemu = true;
            }
        }

        if (!ketemu) {
            throw runtime_error("Data tidak ditemukan");
        }

    } catch (exception &e) {
        cout << "Error: " << e.what() << endl;
    }
}

void cariHarga(Sepatu *data, int n) {
    try {
        int key;
        cout << "Masukkan harga: ";
        cin >> key;

        int kiri = 0, kanan = n - 1;
        bool ketemu = false;

        while (kiri <= kanan) {
            int tengah = (kiri + kanan) / 2;

            if (data[tengah].harga == key) {
                cout << "Ditemukan:\n";
                cout << data[tengah].nama << " | Rp" 
                     << data[tengah].harga << " | Stok: " 
                     << data[tengah].stok << endl;
                ketemu = true;
                break;
            } else if (data[tengah].harga < key) {
                kiri = tengah + 1;
            } else {
                kanan = tengah - 1;
            }
        }

        if (!ketemu) {
            throw runtime_error("Data tidak ditemukan");
        }

    } catch (exception &e) {
        cout << "Error: " << e.what() << endl;
    }
}

// MAIN
int main() {
    try {
        User user = {"Andhika", "116"};
        login(&user);

        Sepatu data[100];
        int jumlah = 0, pilih;

        do {
            cout << "\nMenu\n";
            cout << "1. Tambah\n2. Lihat\n3. Ubah\n4. Hapus\n";
            cout << "5. Sort Harga (ASC)\n";
            cout << "6. Sort Nama (DESC)\n";
            cout << "7. Sort Stok (DESC)\n";
            cout << "8. Cari Nama\n";
            cout << "9. Cari Harga\n";
            cout << "10. Keluar\n";
            cout << "Pilih: ";
            cin >> pilih;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                throw InputTidakValid();
            }

            switch (pilih) {
                case 1: tambah(data, &jumlah); break;
                case 2: lihat(data, jumlah); break;
                case 3: ubah(data, jumlah); break;
                case 4: hapus(data, &jumlah); break;
                case 5: bubbleSortHarga(data, jumlah); break;
                case 6: selectionSortNama(data, jumlah); break;
                case 7: insertionSortStok(data, jumlah); break;
                case 8: cariNama(data, jumlah); break;
                case 9: 
                    bubbleSortHarga(data, jumlah);
                    cariHarga(data, jumlah); 
                    break;
            }

        } while (pilih != 10);

    } catch (exception &e) {
        cout << "Fatal Error: " << e.what() << endl;
    }

    return 0;
}