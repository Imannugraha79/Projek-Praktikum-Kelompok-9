//Sistem Otomatisasi Antrian di Klinik

#include <iostream> 
#include <string>   
#include <limits>   

using namespace std; 

const int MAKS_ANTRIAN = 5;
string daftarNama[MAKS_ANTRIAN];
int head = 0; 
int tail = 0; 

void tampilMenu();
bool isPenuh();
bool isKosong();
void tambahAntrian(string namaPasien);
string panggilAntrian();
void tampilkanAntrian();

int main() { 
    
    char pilihan;
    string namaBaru;
    
    do {
        tampilMenu(); 
        cout << "Pilih aksi (1/2/3/4): ";
        cin >> pilihan; 
        switch (pilihan) {
            case '1':
                if (isPenuh()) {
                    cout << "ANTRIAN PENUH! Mohon tunggu sebentar." << endl;
                } else {
                    cout << "Masukkan nama pasien: ";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    getline(cin, namaBaru);
                    tambahAntrian(namaBaru);
                }
                break;
                
            case '2':
                if (isKosong()) {
                    cout << "ANTRIAN KOSONG. Tidak ada pasien untuk dipanggil." << endl;
                } else {
                    string pasienDipanggil = panggilAntrian(); 
                    cout << "\n>>> Pasien **" << pasienDipanggil << "** silakan masuk. <<<" << endl;
                }
                break;
                
            case '3':
                tampilkanAntrian();
                break;
                
            case '4':
                cout << "Terima kasih. Program selesai." << endl;
                break;
                
            default:
                cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
                break;
        }
        cout << "------------------------------------------" << endl;
    } while (pilihan != '4');

    return 0;
}

void tampilMenu() {
    cout << "\n===== SISTEM ANTRIAN KLINIK =====" << endl;
    cout << "1. Tambah Antrian Baru" << endl;
    cout << "2. Panggil Pasien (Proses Antrian)" << endl;
    cout << "3. Tampilkan Status Antrian" << endl;
    cout << "4. Keluar" << endl;
}

bool isPenuh() {
    return tail == MAKS_ANTRIAN; 
}

bool isKosong() {
    return head == tail; 
}

void tambahAntrian(string namaPasien) {
    if (!isPenuh()) {
        daftarNama[tail] = namaPasien; 
        tail++; 
        cout << "Pasien " << namaPasien << " berhasil masuk antrian (Nomor: " << tail << ")." << endl;
    }
}

string panggilAntrian() {
    string namaPasien = daftarNama[head];
    
    for (int i = head; i < tail - 1; i++) {
        daftarNama[i] = daftarNama[i + 1]; 
    }

    tail--; 
    return namaPasien;
}

void tampilkanAntrian() {
    cout << "\n--- STATUS ANTRIAN (Total: " << tail - head << ") ---" << endl;
    if (isKosong()) {
        cout << "Antrian saat ini KOSONG." << endl;
    } else {
        for (int i = head; i < tail; i++) {
            cout << "No. " << i + 1 << ": " << daftarNama[i] << endl;
        }
    }
}
