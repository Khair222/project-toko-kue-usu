#include <stdio.h>
#include <stdbool.h>
#include <Windows.h>

#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004

// Fungsi untuk menghitung volume kue
int hitungVolume(int p, int l, int t) {
    return p * l * t;
}

// Fungsi untuk menghitung luas permukaan kue
int hitungLuas(int p, int l, int t) {
    return 2 * (p * l + p * t + l * t);
}


void ukuranKue(int *p, int *l, int *t, float faktor) {
    *p = (int)(86 * faktor);
    *l = (int)(61 * faktor);
    *t = (int)(51 * faktor);
}

// Fungsi untuk slicing kue
void slicingKue(int p, int l, int t, int jumlahPotong) {
    int panjangPerPotong = p / jumlahPotong;

    printf("\nSlicing kue menjadi %d potongan:\n", jumlahPotong);
    printf("Ukuran setiap potongan: %d x %d x %d\n", panjangPerPotong, l, t);

    int volumePerPotong = hitungVolume(panjangPerPotong, l, t);
    int luasPerPotong = hitungLuas(panjangPerPotong, l, t);

    printf("Volume setiap potongan: %d\n", volumePerPotong);
    printf("Luas permukaan setiap potongan: %d\n", luasPerPotong);
}


void enableAnsiEscape() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (hOut == INVALID_HANDLE_VALUE) return;
    if (!GetConsoleMode(hOut, &dwMode)) return;
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

int main() {
    enableAnsiEscape();
    char beliLagi = 'y';

    while (beliLagi == 'y' || beliLagi == 'Y') {
        system("cls");

        // Tampilan header toko
        printf("\033[1;32m======= SELAMAT DATANG DI TOKO KUE USU =======\033[0m\n\n");

        // Daftar kue
        char *namaKue[] = {"Bolu Super Mini", "Bolu Mini", "Bolu Orisinil", "Bolu Besar", "Bolu Raksa"};
        int harga[] = {15000, 25000, 50000, 100000, 200000};
        float faktorUkuran[] = {0.25, 0.5, 1.0, 2.0, 4.0};
        int jumlahBeli[5] = {0};

        printf("Daftar Harga:\n");
        printf("No | Nama Kue           | Harga\n");
        printf("--------------------------------------\n");
        for (int i = 0; i < 5; i++) {
            printf("%d  | %-18s | Rp %6d\n", i + 1, namaKue[i], harga[i]);
        }

        // Input uang pengguna
        int uang;
        printf("\nMasukkan jumlah uang kamu (Rp): ");
        scanf("%d", &uang);

        if (uang < harga[0]) {
            printf("Maaf, uang kamu tidak cukup untuk membeli kue apa pun.\n");
            return 0;
        }

        int totalHarga = 0;
        bool selesai = false;

        while (!selesai) {
            printf("\nKue yang bisa dibeli:\n");
            int pilihanKue[5];
            int jumlahPilihan = 0;

            for (int i = 0; i < 5; i++) {
                if (uang - totalHarga >= harga[i]) {
                    printf("%d. %s (Rp %d)\n", jumlahPilihan + 1, namaKue[i], harga[i]);
                    pilihanKue[jumlahPilihan++] = i;
                }
            }

            if (jumlahPilihan == 0) {
                printf("Uang tidak cukup untuk beli kue lagi.\n");
                break;
            }

            int pilihan;
            do {
                printf("Pilih nomor kue (1-%d): ", jumlahPilihan);
                scanf("%d", &pilihan);
            } while (pilihan < 1 || pilihan > jumlahPilihan);

            int indexKue = pilihanKue[pilihan - 1];
            int hargaKue = harga[indexKue];

            int jumlah;
            do {
                printf("Masukkan jumlah '%s' yang ingin dibeli: ", namaKue[indexKue]);
                scanf("%d", &jumlah);
            } while (jumlah < 1 || (totalHarga + hargaKue * jumlah) > uang);

            jumlahBeli[indexKue] += jumlah;
            totalHarga += hargaKue * jumlah;

        
            int p, l, t;
            ukuranKue(&p, &l, &t, faktorUkuran[indexKue]);

            printf("\nUkuran kue '%s': %d x %d x %d\n", namaKue[indexKue], p, l, t);
            printf("Volume: %d\n", hitungVolume(p, l, t));
            printf("Luas permukaan: %d\n", hitungLuas(p, l, t));

            char slicing;
            printf("Ingin slicing kue? (y/n): ");
            getchar(); 
            scanf("%c", &slicing);

            if (slicing == 'y' || slicing == 'Y') {
                int potong;
                do {
                    printf("Masukkan jumlah potong (1-10): ");
                    scanf("%d", &potong);
                } while (potong < 1 || potong > 10);

                slicingKue(p, l, t, potong);
            }

            char lanjut;
            printf("Ingin beli kue lain? (y/n): ");
            getchar();
            scanf("%c", &lanjut);

            if (lanjut == 'n' || lanjut == 'N') {
                selesai = true;
            }
        }

        // Tampilkan struk pembelian
        printf("\n======= RINCIAN PEMBELIAN =======\n");
        for (int i = 0; i < 5; i++) {
            if (jumlahBeli[i] > 0) {
                printf("%s x %d = Rp %d\n", namaKue[i], jumlahBeli[i], jumlahBeli[i] * harga[i]);
            }
        }
        printf("----------------------------------\n");
        printf("Total belanja: Rp %d\n", totalHarga);
        printf("Sisa uang    : Rp %d\n", uang - totalHarga);
        printf("==================================\n");

        printf("\nIngin belanja lagi? (y/n): ");
        getchar();
        scanf("%c", &beliLagi);
    }


    printf("\n\033[1;35mTerima kasih telah berbelanja di Toko Kue USU!\033[0m\n");
    printf("\033[1;36mSemoga harimu manis seperti kue kami! 🍰\033[0m\n");
    return 0;
}
