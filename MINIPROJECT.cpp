#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    string peminjam;
};

Buku buku[4] = {
    {"01", "judul1", "pengarang1", "penerbit1", "Tersedia"},
    {"02", "judul2", "pengarang2", "penerbit2", "007"},
    {"03", "judul3", "pengarang3", "penerbit3", "Siswa lain"},
    {"04", "judul4", "pengarang4", "penerbit4", "007"}
};

const int JUMLAH_BUKU = 4;
const int BATAS_PINJAMAN = 2;

string idSiswa = "007";

int hitungPinjaman() {
    int jumlah = 0;

    for (int i = 0; i < JUMLAH_BUKU; i++) {
        if (buku[i].peminjam == idSiswa) {
            jumlah++;
        }
    }

    return jumlah;
}

int cariBuku(string id) {
    for (int i = 0; i < JUMLAH_BUKU; i++) {
        if (buku[i].id == id) {
            return i;
        }
    }

    return -1;
}

void tampilkanTabel() {
    cout << "\n";
    cout << left
         << setw(5)  << "ID"
         << setw(12) << "JUDUL"
         << setw(16) << "PENGARANG"
         << setw(16) << "PENERBIT"
         << "TERSEDIA" << endl;

    cout << string(60, '-') << endl;

    for (int i = 0; i < JUMLAH_BUKU; i++) {
        int tersedia = (buku[i].peminjam == "Tersedia") ? 1 : 0;

        cout << left
             << setw(5)  << buku[i].id
             << setw(12) << buku[i].judul
             << setw(16) << buku[i].pengarang
             << setw(16) << buku[i].penerbit
             << tersedia << endl;
    }

    cout << endl;
}

void tampilkanPinjaman() {
    cout << "\nNomor siswa: " << idSiswa << endl;

    int jumlah = hitungPinjaman();

    if (jumlah == 0) {
        cout << "Anda belum meminjam buku.\n";
        return;
    }

    cout << "Daftar buku yang sedang dipinjam:\n";

    for (int i = 0; i < JUMLAH_BUKU; i++) {
        if (buku[i].peminjam == idSiswa) {
            cout << buku[i].id << " - "
                 << buku[i].judul << endl;
        }
    }

    cout << "Jumlah buku yang dipinjam: "
         << jumlah << endl;
}

void pinjamBuku() {
    if (hitungPinjaman() >= BATAS_PINJAMAN) {
        cout << "\nAnda sudah meminjam 2 buku, "
             << "tidak bisa meminjam lagi.\n";
        return;
    }

    string id;

    cout << "\nTulis ID buku yang akan dipinjam:\n";
    cout << "Your input: ";
    cin >> id;

    int indeks = cariBuku(id);

    if (indeks == -1) {
        cout << "Mohon maaf buku " << id
             << " tidak ada di dalam daftar.\n";
        return;
    }

    if (buku[indeks].peminjam != "Tersedia") {
        cout << "Mohon maaf buku sedang dipinjam.\n";
        return;
    }

    buku[indeks].peminjam = idSiswa;

    cout << "Siswa " << idSiswa
         << " telah berhasil meminjam buku "
         << id << endl;
}

void kembalikanBuku() {
    string id;

    cout << "\nTulis ID buku yang akan dikembalikan:\n";
    cout << "Your input: ";
    cin >> id;

    int indeks = cariBuku(id);

    if (indeks == -1) {
        cout << "Mohon maaf buku " << id
             << " tidak ada di dalam daftar.\n";
        return;
    }

    if (buku[indeks].peminjam != idSiswa) {
        cout << "Buku tersebut tidak sedang "
             << "dipinjam oleh Anda.\n";
        return;
    }

    buku[indeks].peminjam = "Tersedia";

    cout << "Siswa " << idSiswa
         << " telah berhasil mengembalikan buku "
         << id << endl;
}

void tampilkanMenu() {
    cout << "\nPilihan menu:\n";
    cout << "1. Lihat tabel ('T')\n";
    cout << "2. Lihat pinjaman saya ('S')\n";
    cout << "3. Pinjam buku ('P')\n";
    cout << "4. Kembalikan buku ('K')\n";
    cout << "5. Keluar ('L')\n";
    cout << "Your input: ";
}

int main() {
    char pilihan;
    bool berjalan = true;

    cout << "Selamat datang di perpustakaan sekolah!\n";

    while (berjalan) {
        tampilkanMenu();

        cin >> pilihan;

        pilihan = toupper(pilihan);

        switch (pilihan) {
            case 'T':
                tampilkanTabel();
                break;

            case 'S':
                tampilkanPinjaman();
                break;

            case 'P':
                pinjamBuku();
                break;

            case 'K':
                kembalikanBuku();
                break;

            case 'L':
                berjalan = false;
                cout << "\nProgram ditutup.\n";
                cout << "Terima kasih.\n";
                break;

            default:
                cout << "\nInput tidak ada di pilihan menu.\n";
                break;
        }
    }

    return 0;
}