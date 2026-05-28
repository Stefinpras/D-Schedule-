#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>

#define maksjadwal 100

struct jadwal {
    char haritanggal[20], maskapai[11], kkeberangkatan[11], ktiba[11], kdterbang[11], kdtiba[11], nterbang[7];
    char jberangkat[6], jtiba[6];
    long harga;
    int jumlahkursi; 
} jt[maksjadwal];

struct account{
    char nam[50],pss[50],no[30],tanggal[50],addres[50],kode[30];
    int saldo, checkinstatus, statusbeli, nomorkursi; 
} acc;

char namm[50];
int dpo;
FILE *newacc;
FILE *f;

void adminlog();
void menuadmin();
void manajemenjadwal();
void ceksaldoadmin();
void inputjadwal();
void hapusjadwal();
int validasiTanggal(char *tanggal);
int validasiWaktu(char *waktu);
void lihatstatuscheckin();
void statuspembayaranadmin();
void user();
void makeacc();
void loginuser();
void usermenu();
void manajemenkeuangan();
void depouser();
void infacc();
void penerbanganuser();
void tampiljadwal(int pause);
void urutjadwal(struct jadwal *data, int jumlah);
void rubahtanggal(char *tanggal, char* rubahtgl);
void belitiket();
int loadjadwal();
void lihattiket();
void checkin();
void tampilan_sambutan();  // deklarasi fungsi sambutan

void divider(){
    printf("====================================================================================\n");
}

void enter() {
    printf("\nPress ENTER to continue..");
    getchar();
}

void slowprint(const char *str, int delay){
    while (*str){
        printf("%c",*str);
        fflush(stdout);
        usleep(delay);
        str++;
    }
    printf("\n");
}


void tampilan_sambutan() {
    printf("\033[1;36m"); 
    printf("  ╔══════════════════════════════════════════════════════════════════╗\n");
    printf("  ║                    DDDDD      SSSSS   CH   EEEEE   DDDDD          ║\n");
    printf("  ║                    D    D    S        H    E       D    D         ║\n");
    printf("  ║                    D    D     SSS     H    EEE     D    D         ║\n");
    printf("  ║                    D    D        S    H    E       D    D         ║\n");
    printf("  ║                    DDDDD     SSSSS    H    EEEEE   DDDDD          ║\n");
    printf("  ║                                                                    ║\n");
    printf("  ║                   ✈️   D ' S C H E D U L E   ✈️                     ║\n");
    printf("  ║              Sistem Manajemen Penerbangan Terintegrasi            ║\n");
    printf("  ╚══════════════════════════════════════════════════════════════════╝\n");
    printf("\033[0m\n"); 
}

int main(){
    system("cls");
    tampilan_sambutan();   
    divider();
    slowprint("Selamat Datang di aplikasi: Dschedule!", 1000);
    slowprint("Anda berada dalam menu: Home Menu", 1000);
    divider();
    printf("\n\n");
    printf("::   Anda dipersilahkan untuk memilih SATU dari DUA opsi berikut ini!   ::\n");
    printf("::                Pastikan peran yang Anda pilih sesuai!                 ::\n");
    printf("\n");
    printf("[1] Admin    :: Flight Operation Officer\n");
    printf("[2] Pengguna :: Customer\n");
    printf("\nPilihan Anda : ");
    int cois;
    scanf("%d",&cois);getchar();
    switch (cois){
    case 1:
        adminlog();
        break;
    case 2:
        user();
        break;
    default:
        printf("ERROR! Input yang diterima tidaklah valid!\n");
        printf("... Silahkan untuk dikondisikan kembali pilihan yang telah tersedia!\n");
        getchar();
        main();
        break;
    }
    return 0;
}

void adminlog(){
    int attempt = 0;
    char usmin[20];
    char pass[30];

    while (attempt < 3){
        system("cls");
        printf("Silakan untuk memasukkan kredensial Anda berikut :\n");
        printf("> Username : ");
        fgets(usmin,sizeof(usmin),stdin);
        usmin[strcspn(usmin,"\n")] = '\0';

        printf("> Password : ");
        fgets(pass,sizeof(pass),stdin);
        pass[strcspn(pass,"\n")] = '\0';

        if (strcmp(usmin, "minmin")==0 && strcmp(pass,"adminganteng")==0){
            printf("\nLogin Berhasil!\n");
            printf("\nTekan tombol [ENTER] untuk melanjutkan...\n");
            getchar();
            menuadmin();
            return;
        } else {
            attempt++;
            printf("\nUsername atau password salah. Kesempatan tersisa %d\n", 3 - attempt);
            system("pause");
        }
    }
    printf("\n");
    printf("Gagal masuk. Batas percobaan login telah mencapai maksimum, silakan coba lagi nanti.\n");
    system("pause");
    main();
}

void menuadmin() {
    int pilihan;
    
    system("cls");
    divider();
    slowprint("Anda berhasil log in sebagai : Admin :: Flight Operation Officer.", 1000);
    divider();
    printf("\n\n");
    printf("Pilihan Menu :\n");
    printf("[1] Manajemen Jadwal Penerbangan\n");
    printf("[2] Cek Saldo Dana Masuk\n");
    printf("[3] Daftar dan Status Pembayaran Customer\n");
    printf("[4] Daftar dan Status Check-In Customer\n");
    printf("[5] Keluar\n");
    printf("\nPilihan Anda: ");
    scanf("%d", &pilihan);
    getchar();

    switch(pilihan) {
        case 1:
            manajemenjadwal();
            break;
        case 2:
            ceksaldoadmin();
            break;
        case 3:
            statuspembayaranadmin();
            break;
        case 4:
            lihatstatuscheckin();
            break;
        case 5:
            main();
            break;
        default:
            printf("ERROR! Input yang diterima tidaklah valid!\n");
            printf("... Silahkan untuk dikondisikan kembali pilihan yang telah tersedia!\n");
            getchar();
            menuadmin();
            break;
    }
}

void manajemenjadwal() {
    int pilihan;

    system("cls");
    printf("[1] Input jadwal penerbangan\n");
    printf("[2] Hapus jadwal penerbangan\n");
    printf("[3] Kembali ke Menu Utama\n");
    printf("\nPilihan Anda: ");
    scanf("%d", &pilihan);
    getchar();

    switch(pilihan){
        case 1:
            inputjadwal();
            break;
        case 2:
            hapusjadwal();
            break;
        case 3:
            menuadmin();
            break;
        default:
        printf("ERROR! Input yang diterima tidaklah valid!\n");
        printf("... Silahkan untuk dikondisikan kembali pilihan yang telah tersedia!\n");
        getchar();
        manajemenjadwal();
        break;
    }
}

void inputjadwal(){
    char input[5];
    int i = 0;

    FILE *data = fopen("Jadwal.txt", "a");
    
    while(i < maksjadwal) {
    system("cls");
    printf("Silakan untuk memasukkan Jadwal dengan format berikut:\n");
            printf("[1]  Hari/Tanggal                    (Hari, DD/MM/YYYY)\n");
            printf("[2]  Nama Maskapai                   (maks 10 karakter)\n");
            printf("[3]  Kode Penerbangan                (wajib 6 karakter)\n");           
            printf("[4]  Kota Keberangkatan              (maks. 10 karakter)\n");
            printf("[5]  Kota Tujuan                     (maks. 10 karakter)\n");
            printf("[6]  Kode Bandara Keberangkatan      (wajib 3 karakter)\n");
            printf("[7]  Kode Bandara Tujuan             (wajib 3 karakter)\n");
            printf("[8]  Waktu Berangkat                 (HH.MM)\n");
            printf("[9]  Waktu Tiba                      (HH.MM)\n");
            printf("[10] Harga Tiket\n");
            printf("[11] Jumlah Kursi\n");

            do {
                printf("\nHari/Tanggal : ");
                gets(jt[i].haritanggal);
                if (!validasiTanggal(jt[i].haritanggal)) {
                    printf("\nFormat tanggal tidak valid. Harus Hari, DD/MM/YYYY.\n");
                }
            } while (!validasiTanggal(jt[i].haritanggal));
            
            do {
                printf("Nama Maskapai : ");
                gets(jt[i].maskapai);
                if (strlen(jt[i].maskapai) > 10) {
                    printf("\nNama terlalu panjang, maksimal 10 karakter...\n");
                }
            } while (strlen(jt[i].maskapai) > 10);
            
            do {
                printf("Kode Penerbangan : ");
                gets(jt[i].nterbang);
                if (strlen(jt[i].nterbang) != 6) {
                    printf("\nKode Penerbangan harus terdiri dari 6 karakter...\n");
                }
            } while (strlen(jt[i].nterbang) != 6);
            
            do {
                printf("Kota Keberangkatan : ");
                gets(jt[i].kkeberangkatan);
                if (strlen(jt[i].kkeberangkatan) > 10) {
                    printf("\nNama Kota terlalu panjang, maksimal 10 karakter...\n");
                }
            } while (strlen(jt[i].kkeberangkatan) > 10);

            do {
                printf("Kota Tujuan : ");
                gets(jt[i].ktiba);
                if (strlen(jt[i].ktiba) > 10) {
                    printf("\nNama Kota terlalu panjang, maksimal 10 karakter...\n\n");
                }
            } while (strlen(jt[i].ktiba) > 10);
            
            do {
                printf("Kode Bandara Keberangkatan : ");
                gets(jt[i].kdterbang);
                if (strlen(jt[i].kdterbang) != 3) {
                    printf("\nKode Bandara harus terdiri dari 3 karakter...\n");
                }
            } while (strlen(jt[i].kdterbang) != 3);
            
            do {
                printf("Kode Bandara Tujuan : ");
                gets(jt[i].kdtiba);
                if (strlen(jt[i].kdtiba) != 3) {
                    printf("\nKode Bandara harus terdiri dari 3 karakter...\n");
                }
            } while (strlen(jt[i].kdtiba) != 3);
            
            do {
                printf("Waktu Berangkat : ");
                gets(jt[i].jberangkat);
                if (!validasiWaktu(jt[i].jberangkat)) {
                    printf("\nFormat Waktu tidak valid. Harus HH.MM.\n");
                }
            } while (!validasiWaktu(jt[i].jberangkat));

            do {
                printf("Waktu Tiba : ");
                gets(jt[i].jtiba);
                if (!validasiWaktu(jt[i].jtiba)) {
                    printf("\nFormat Waktu tidak valid. Harus HH.MM.\n");
                }
            } while (!validasiWaktu(jt[i].jtiba));

           do {
            printf("Harga Tiket: ");
            if (scanf("%ld", &jt[i].harga) != 1 || jt[i].harga <= 0) {
                printf("\nHarga harus angka dan tidak boleh kosong...\n");
                while (getchar() != '\n');
            } else {
                while (getchar() != '\n'); 
                break;
            }
        } while (1);

            do {
            printf("Jumlah Kursi: ");
            if (scanf("%d", &jt[i].jumlahkursi) != 1 || jt[i].jumlahkursi <= 0) {
                printf("\nJumlah kursi harus berupa angka dan lebih dari 0...\n");
                while (getchar() != '\n');
            } else {
                while (getchar() != '\n'); 
                break;
            }
        } while (1);

            fprintf(data, "%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%ld\n%d\n", 
            jt[i].haritanggal, jt[i].maskapai, jt[i].nterbang, jt[i].kkeberangkatan, jt[i].ktiba,
            jt[i].kdterbang, jt[i].kdtiba, jt[i].jberangkat, jt[i].jtiba, jt[i].harga, jt[i].jumlahkursi);
            
            printf("\nJadwal berhasil Diinputkan!\n");
            
             while (1) {
            printf("\nIngin memasukkan jadwal lain? (Y/N) : ");
            gets(input);

            if (input[0] == 'Y' || input[0] == 'y') {
                i++;
                break;
            } else if (input[0] == 'N' || input[0] == 'n') {
                fclose(data);
                manajemenjadwal();
                return;
            } else {
                printf("\nPilihan tidak valid. Harap masukkan Y atau N.\n");
            }
        }
    }

    fclose(data);
}

void hapusjadwal() {
    char dihapus[8], input[5];

    FILE *cek = fopen("Jadwal.txt", "r");
    if (cek == NULL || fgetc(cek) == EOF) {
        system("cls");
        printf("\nBelum ada jadwal yang tersimpan.");
        system("pause");
        fclose(cek); 
        manajemenjadwal();
        return;
    }
     fclose(cek); 

    while (1) {
        int found = 0;
        
        system("cls");
        tampiljadwal(0);

        FILE *data = fopen("Jadwal.txt", "r");
        FILE *ganti = fopen("JadwalGanti.txt", "w");

        printf("\nSilakan input kode penerbangan yang ingin dihapus: ");
        gets(dihapus);

        struct jadwal jt;
        while (fscanf(data, " %[^\n]\n", jt.haritanggal) == 1 &&
               fscanf(data, " %[^\n]\n", jt.maskapai) == 1 &&
               fscanf(data, " %[^\n]\n", jt.nterbang) == 1 &&
               fscanf(data, " %[^\n]\n", jt.kkeberangkatan) == 1 &&
               fscanf(data, " %[^\n]\n", jt.ktiba) == 1 &&
               fscanf(data, " %[^\n]\n", jt.kdterbang) == 1 &&
               fscanf(data, " %[^\n]\n", jt.kdtiba) == 1 &&
               fscanf(data, " %[^\n]\n", jt.jberangkat) == 1 &&
               fscanf(data, " %[^\n]\n", jt.jtiba) == 1 &&
               fscanf(data, " %ld\n", &jt.harga) == 1 &&
               fscanf(data, " %d\n", &jt.jumlahkursi) == 1) {

            if (strcmp(jt.nterbang, dihapus) != 0) {
                fprintf(ganti, "%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%ld\n%d\n",
                    jt.haritanggal, jt.maskapai, jt.nterbang, jt.kkeberangkatan, jt.ktiba,
                    jt.kdterbang, jt.kdtiba, jt.jberangkat, jt.jtiba, jt.harga, jt.jumlahkursi);
            } else {
                found = 1;
            }
        }

        fclose(data);
        fclose(ganti);

        remove("Jadwal.txt");
        rename("JadwalGanti.txt", "Jadwal.txt");

        if (found) {
            printf("\nPesawat dengan kode penerbangan %s berhasil dihapus!\n", dihapus);
        } else {
            printf("\nPesawat dengan kode penerbangan %s tidak ditemukan!\n", dihapus);
        }

        while (1) {
            printf("Ingin menghapus jadwal lain (Y/N)? ");
            gets(input);

            if (input[0] == 'Y' || input[0] == 'y') {
                break;  
            } else if (input[0] == 'N' || input[0] == 'n') {
                manajemenjadwal();
                return; 
            } else {
                printf("Pilihan tidak valid! Silakan masukkan Y atau N.\n");
            }
        }
    }
}

int validasiTanggal(char *tanggal) {
    char *koma = strstr(tanggal, ", ");
    if (koma == NULL) 
    return 0;

    char *tgl = koma + 2;
    if (strlen(tgl) != 10) 
    return 0;
    if (tgl[2] != '/' || tgl[5] != '/') 
    return 0;

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) 
        continue; 
        if (!isdigit(tgl[i]))
        return 0;
    }
    return 1;
}

int validasiWaktu(char *waktu) {
    if (strlen(waktu) != 5 || waktu[2] != '.') {
        return 0;
    }

    for (int i = 0; i < 5; i++) {
        if (i == 2) continue;
        if (!isdigit(waktu[i])) return 0;
    }
    return 1;
}

void ceksaldoadmin() {
    FILE *trx = fopen("transaksi.txt", "r");
    long totalPendapatan = 0;
    int jumlahTransaksi = 0;
    char nama[50], tanggal[50], kode[10], keberangkatan[50], kedatangan[50], hargaStr[20], kursiStr[10], pemisah[10];
    long harga;
    char kembali[10];
    
    system("cls");
    divider();
    printf("LAPORAN KEUANGAN ADMIN - DANA MASUK\n");
    divider();
    
    if (trx == NULL) {
        printf("Belum ada transaksi yang tercatat.\n");
        printf("Total Dana Masuk: Rp0\n");
        printf("Jumlah Transaksi: 0\n");
        enter();
        menuadmin();
        return;
    }
    
    printf("Detail Transaksi Masuk :\n");
    printf("===================================================================================\n");
    printf("| %-3s | %-12s | %-8s | %-15s | %-20s | %-12s |\n", 
           "No", "Nama", "Kode", "Tanggal", "Rute", "Harga");
    printf("===================================================================================\n");
    
    int no = 1;
    
    while (fgets(nama, sizeof(nama), trx)) {
        nama[strcspn(nama, "\n")] = '\0';

        if (fgets(tanggal, sizeof(tanggal), trx) &&
            fgets(kode, sizeof(kode), trx) &&
            fgets(keberangkatan, sizeof(keberangkatan), trx) &&
            fgets(kedatangan, sizeof(kedatangan), trx) &&
            fgets(hargaStr, sizeof(hargaStr), trx) &&
            fgets(kursiStr, sizeof(kursiStr), trx) &&
            fgets(pemisah, sizeof(pemisah), trx)) {

            tanggal[strcspn(tanggal, "\n")] = '\0';
            kode[strcspn(kode, "\n")] = '\0';
            keberangkatan[strcspn(keberangkatan, "\n")] = '\0';
            kedatangan[strcspn(kedatangan, "\n")] = '\0';
            hargaStr[strcspn(hargaStr, "\n")] = '\0';
            kursiStr[strcspn(kursiStr, "\n")] = '\0';
            pemisah[strcspn(pemisah, "\n")] = '\0';

            if (strspn(hargaStr, "0123456789") != strlen(hargaStr)) {
                continue; 
            }

            harga = atol(hargaStr);
            totalPendapatan += harga;
            jumlahTransaksi++;

            char rute[100];
            snprintf(rute, sizeof(rute), "%s - %s", keberangkatan, kedatangan);

            printf("| %-3d | %-12s | %-8s | %-15s | %-20s | Rp%-10ld |\n",
                   no++, nama, kode, tanggal, rute, harga);
        }
    }
    
    fclose(trx);
    
    printf("===================================================================================\n");
    printf("\nRINGKASAN KEUANGAN:\n");
    printf("- Total Dana Masuk    : Rp%ld\n", totalPendapatan);
    printf("- Jumlah Transaksi    : %d tiket\n", jumlahTransaksi);
    
    if (jumlahTransaksi > 0) {
        printf("- Rata-rata Harga     : Rp%ld\n", totalPendapatan / jumlahTransaksi);
    }

    divider();

    do {
        printf("Ketik [0] untuk kembali ke menu admin: ");
        fgets(kembali, sizeof(kembali), stdin);
        kembali[strcspn(kembali, "\n")] = '\0';
        
        if (strcmp(kembali, "0") != 0) {
            printf("Input tidak valid. Silakan masukkan 0.\n");
        }
    } while (strcmp(kembali, "0") != 0);

    menuadmin();
}

void lihatstatuscheckin() {
    system("cls");
    FILE *accfile = fopen("accdata.dat", "rb"); 
    if (accfile == NULL) {
        printf("File belum tersedia!\n");
        system("pause");
        menuadmin();
        return;
    }

    int found = 0;
    struct account acc;

    namm[strcspn(namm, "\n")] = '\0';

    printf("=== LIHAT TIKET DAN STATUS CHECK-IN ===\n\n");
    printf("==========================================================================\n");
    printf("| %-20s | %-10s | %-10s | %-10s | %-15s |\n", 
           "Nama", "Kode", "Tanggal", "Kursi", "Status Check-In");
    printf("==========================================================================\n");

    while (fread(&acc, sizeof(struct account), 1, accfile)) {
        if (acc.statusbeli == 1) {
            printf("| %-20s | %-10s | %-10s | %-10d | %-15s |\n", 
                   acc.nam, acc.kode, acc.tanggal, acc.nomorkursi, 
                   acc.checkinstatus == 1 ? "Sudah Check-In" : "Belum Check-In");
            found = 1;
        }
    }

    if (!found) {
        printf("| %-69s |\n", "Anda belum membeli tiket atau tidak ditemukan.");
    }

    printf("==========================================================================\n");

    fclose(accfile);
    enter();
    menuadmin();
}

void statuspembayaranadmin() {
    system("cls");

    FILE *file = fopen("accdata.dat", "rb");
    if (file == NULL) {
        printf("File belum tersedia!\n");
        system("pause");
        menuadmin();
        return;
    }

    printf("\n%-3s %-15s %-10s %-15s %-8s %-13s %-13s %-6s %-6s %-6s\n", 
        "No", "Nama", "No. HP", "Tanggal", "Saldo", 
        "Status Beli", "Status Checkin", "Kursi", "Kode", "Alamat");

    int no = 1;
    while (fread(&acc, sizeof(acc), 1, file)) {
        printf("%-3d %-15s %-10s %-15s %-8d %-13s %-15s %-6d %-6s %-10s\n",
            no++, acc.nam, acc.no, acc.tanggal, acc.saldo,
            acc.statusbeli == 1 ? "Sudah" : "Belum",
            acc.checkinstatus == 1 ? "Sudah" : "Belum",
            acc.nomorkursi,
            acc.kode,
            acc.addres);
    }

    fclose(file);
    system("pause");
    menuadmin();
}

void user(){
    int ccois;

    system("cls");
    divider();
    slowprint("Selamat Datang di aplikasi: Dschedule!", 1000);
    slowprint("Anda berada dalam lobi : User :: Customer.", 1000);
    divider();
    printf("\n\n");
    printf("Anda dipersilakan untuk memilih satu dari tiga opsi berikut:\n");
    printf("[1] Registrasi  (Sign-up)\n");
    printf("[2] Masuk       (Sign-in/Login)\n");
    printf("[3] Keluar\n");
    printf("\nPilihan Anda : ");
    scanf("%d", &ccois);
    getchar();
    switch (ccois)
    {
    case 1:
        makeacc();
        break;

    case 2:
        loginuser();
        break;
    case 3:
        main();
        break;
    default:
        printf("ERROR! Input yang diterima tidaklah valid!\n");
        printf("... Silahkan untuk dikondisikan kembali pilihan yang telah tersedia!\n");
        getchar();
        user();
        break;
    }

}

void makeacc(){
    int cccois;

    system("cls");
    printf("Silakan untuk memasukkan LIMA (5) kredensial baru Anda seperti berikut:\n");
    printf("[1] Nama Pengguna\n");
    printf("[2] Kata Sandi\n");
    printf("[3] No. Telepon\n");
    printf("[4] Tempat/Tanggal Lahir\n");
    printf("[5] Alamat\n\n");

    struct account acc;
    newacc = fopen("accdata.dat","ab");

    printf("> Nama Pengguna : ");
    fgets(acc.nam,sizeof(acc.nam),stdin);
    acc.nam[strcspn(acc.nam,"\n")] = '\0';

    printf("> Kata Sandi : ");
    fgets(acc.pss,sizeof(acc.pss),stdin);
    acc.pss[strcspn(acc.pss,"\n")] = '\0';

    printf("> No. Telepon : ");
    fgets(acc.no,sizeof(acc.no),stdin);
    acc.no[strcspn(acc.no,"\n")] = '\0';

    printf("> Tempat/Tanggal Lahir : ");
    fgets(acc.tanggal,sizeof(acc.tanggal),stdin);
    acc.tanggal[strcspn(acc.tanggal,"\n")] = '\0';

    printf("> Alamat : ");
    fgets(acc.addres,sizeof(acc.addres),stdin);
    acc.addres[strcspn(acc.addres,"\n")] = '\0';

    acc.saldo = 0;
    acc.checkinstatus = 0;

    system("cls");
    printf("\n");
    printf("Berikut LIMA (5) kredensial baru Anda\n");
    printf("[1] Nama Pengguna        : %s\n",acc.nam);
    printf("[2] Kata Sandi           : %s\n",acc.pss);
    printf("[3] No. Telepon          : %s\n",acc.no);
    printf("[4] Tempat/Tanggal Lahir : %s\n",acc.tanggal);
    printf("[5] Alamat               : %s\n\n",acc.addres);

    printf("Apakah data tersebut Valid? (1: Ya/2: Tidak)\n");
    printf("Pilihan Anda : ");
    scanf("%d",&cccois);getchar();
    switch (cccois)
    {
    case 1:
        printf("\nData berhasil disimpan!\n");
        fwrite(&acc,sizeof(struct account),1,newacc);
        fclose(newacc);
        system("pause");
        user();
        break;
    case 2:
        printf("\nGagal menyimpan data..\n");
        fclose(newacc);
        user();
        break;
    
    default:
        printf("\nGagal menyimpan data..\n");
        fclose(newacc);
        makeacc();
        break;
    }
}

void loginuser(){
    int attempt = 0;
    int found;
    struct account acc;
    char psi[50];

    while (attempt < 3){
        found = 0;
        system("cls");
        printf("Silakan untuk memasukkan kredensial Anda berikut :\n");
        printf("> Nama Pengguna : ");
        fgets(namm,sizeof(namm),stdin);
        namm[strcspn(namm,"\n")] = '\0';

        printf("> Kata Sandi : ");
        fgets(psi,sizeof(psi),stdin);
        psi[strcspn(psi,"\n")] = '\0';

        f = fopen("accdata.dat","rb");

        while (fread(&acc,sizeof(struct account),1,f)){
            if (strcmp(namm,acc.nam)==00 && strcmp(psi,acc.pss)==0){
                found = 1;
                printf("\nLogin Berhasil! Selamat datang di menu, pengguna %s\n", namm);
                fclose(f);
                system("pause");
                usermenu();
                return;
            }       
        }
        if (!found){
            attempt++;
            printf("\nNama atau Kata Sandi salah. Kesempatan tersisa %d\n", 3 - attempt);
            fclose(f);
            system("pause");
        } 
    }
    printf("\n");
    fclose(f);
    printf("Gagal masuk. Batas percobaan login telah mencapai maksimum, silakan coba lagi nanti.\n");
    system("pause");
    user();
}

void usermenu() {
    int pilihan;
    
    system("cls");
    divider();
    slowprint("Anda berhasil log in sebagai : Pengguna :: Customer.", 1000);
    divider();
    printf("\n\n");
    printf("Pilihan Menu :\n");
    printf("[1] Manajemen Keuangan\n");
    printf("[2] Manajemen Penerbangan\n");
    printf("[3] Check-In Penerbangan\n");
    printf("[4] Keluar\n");
    printf("\nPilihan Anda: ");
    scanf("%d", &pilihan);
    getchar();

    switch(pilihan) {
        case 1:
            manajemenkeuangan();
            break;
        case 2:
            penerbanganuser();
            break;
        case 3:
            checkin();
            break;
        case 4:
            main();
            break;
        default:
            printf("ERROR! Input yang diterima tidaklah valid!\n");
            printf("... Silahkan untuk dikondisikan kembali pilihan yang telah tersedia!\n");
            getchar();
            usermenu();
            break;
    }
}

void manajemenkeuangan() {
    int pilihan;

    system("cls");
    printf("[1] Lihat Saldo\n");
    printf("[2] Top Up Saldo\n");
    printf("[3] Kembali ke Menu Utama\n");
    printf("\nPilihan Anda: ");
    scanf("%d", &pilihan);
    getchar();

    switch(pilihan){
        case 1:
            infacc();
            break;
        case 2:
            depouser();
            break;
        case 3:
            usermenu();
            break;
        default:
        printf("ERROR! Input yang diterima tidaklah valid!\n");
        printf("... Silahkan untuk dikondisikan kembali pilihan yang telah tersedia!\n");
        getchar();
        manajemenkeuangan();
        break;
    }
}

void infacc() {
    char input[10];
    struct account temp;
    int ditemukan = 0;

    system("cls");
    f = fopen("accdata.dat", "rb");

    if (f == NULL) {
        printf("Data tidak ditemukan..\n");
        system("pause");
        manajemenkeuangan();
        return;
    }

    while (fread(&temp, sizeof(struct account), 1, f)) {
        if (strcmp(temp.nam, namm) == 0) {
            acc = temp;
            ditemukan = 1;
            printf("Halo pengguna %s!\n", acc.nam);
            printf("\nBerikut sisa saldo anda:\n");
            printf(">> Saldo: Rp%d\n", acc.saldo);

            do {
                printf("\nIngin Top Up saldo anda? (Y/N): ");
                fgets(input, sizeof(input), stdin);

                if (input[0] == 'Y' || input[0] == 'y') {
                    fclose(f);
                    depouser();
                    return;
                } else if (input[0] == 'N' || input[0] == 'n') {
                    fclose(f);
                    manajemenkeuangan();
                    return;
                } else {
                    printf("\nPilihan tidak valid! Silakan masukkan Y atau N.\n");
                }
            } while (1);
        }
    }
    fclose(f);

    if (!ditemukan) {
        printf("Akun tidak ditemukan...\n");
    }
    system("pause");
    manajemenkeuangan();
}

void depouser() {
    char input[20];
    int pcois;
    struct account acc;

    system("cls");
    while (1) {
        printf("Silakan masukan besaran saldo yang ingin anda top up\n");
        printf(">> Deposit Amount : ");
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d", &dpo) == 1 && dpo > 0) {
            break;
        } else {
            printf("Input tidak valid! Masukkan nominal angka yang benar.\n\n");
        }
    }
    while (1) {
        system("cls");
        printf("Nominal saldo yang ingin anda Top Up sebesar Rp%d ?\n", dpo);
        printf("1. Ya\n2. Tidak\n\n");
        printf("Pilihan Anda : ");
        fgets(input, sizeof(input), stdin);

        if (sscanf(input, "%d", &pcois) == 1) {
            if (pcois == 1) {
                newacc = fopen("accdata.dat", "r+b");
                if (newacc == NULL) {
                    printf("Top up saldo gagal.. File tidak dapat dibuka.\n");
                    system("pause");
                    usermenu();
                    return;
                }

                while (fread(&acc, sizeof(struct account), 1, newacc)) {
                    if (strcmp(acc.nam, namm) == 0) {
                        acc.saldo += dpo;
                        fseek(newacc, -(long)sizeof(struct account), SEEK_CUR);
                        fwrite(&acc, sizeof(struct account), 1, newacc);
                        printf("\nPengisian saldo sebesar Rp%d telah berhasil!\n", dpo);
                        break;
                    }
                }

                fclose(newacc);
                system("pause");
                manajemenkeuangan();
                return;

            } else if (pcois == 2) {
                printf("\nTop up saldo dibatalkan.\n");
                system("pause");
                manajemenkeuangan();
                return;
            }
        }
        printf("Pilihan tidak valid! Masukkan 1 untuk Ya atau 2 untuk Tidak.\n\n");
    }
}

void penerbanganuser() {
    int pilihan;

    system("cls");
    printf("[1] Lihat Jadwal Penerbangan\n");
    printf("[2] Beli Tiket\n");
    printf("[3] Invoice Ticket\n");
    printf("[4] Kembali ke Menu Utama\n");
    printf("\nPilihan Anda: ");
    scanf("%d", &pilihan);
    getchar();

    switch(pilihan){
        case 1:
            tampiljadwal(1);
            break;
        case 2:
            belitiket();
            break;
        case 3:
            lihattiket();
            break;
        case 4:
            usermenu();
            break;
        default:
        printf("ERROR! Input yang diterima tidaklah valid!\n");
        printf("... Silahkan untuk dikondisikan kembali pilihan yang telah tersedia!\n");
        getchar();
        manajemenkeuangan();
        break;
    }
}

void tampiljadwal(int pause) {
    int n = 0;
    char tglakhir[20] = "";
    system("cls");

    FILE *data = fopen("Jadwal.txt", "r");
    if (!data) {
        printf("\nGagal membuka file...\n");
        system("pause");
        penerbanganuser();
        return;
    }

    while (!feof(data) && n < maksjadwal) {
        fscanf(data, "%[^\n]\n", jt[n].haritanggal);
        fscanf(data, "%[^\n]\n", jt[n].maskapai);
        fscanf(data, "%[^\n]\n", jt[n].nterbang);
        fscanf(data, "%[^\n]\n", jt[n].kkeberangkatan);
        fscanf(data, "%[^\n]\n", jt[n].ktiba);
        fscanf(data, "%[^\n]\n", jt[n].kdterbang);
        fscanf(data, "%[^\n]\n", jt[n].kdtiba);
        fscanf(data, "%[^\n]\n", jt[n].jberangkat);
        fscanf(data, "%[^\n]\n", jt[n].jtiba);
        fscanf(data, "%ld\n", &jt[n].harga);
        fscanf(data, "%d\n", &jt[n].jumlahkursi); 
        n++;
    }
    fclose(data);

    if (n == 0) {
        printf("Belum ada jadwal tersedia...\n");
        system("pause");
        penerbanganuser();
        return;
    }

    urutjadwal(jt, n);

    for (int i = 0; i < n; i++) {
        if (strcmp(tglakhir, jt[i].haritanggal) != 0) {
            printf("\n%s\n", jt[i].haritanggal);
            printf("----------------------------------------------------------------------------------------------------------\n");
            printf("| %-13s | %-17s | %-13s | %-10s | %-16s |\n", "Rute", "Tujuan", "Brkt - Tiba", "Kursi", "Kode Penerbangan");
            printf("----------------------------------------------------------------------------------------------------------\n");
            strcpy(tglakhir, jt[i].haritanggal);
        }

        printf("| %-6s-%-6s | %-9s - %-9s | %-5s - %-5s | %4d kursi | %-16s |\n",
               jt[i].kdterbang, jt[i].kdtiba,
               jt[i].kkeberangkatan, jt[i].ktiba,
               jt[i].jberangkat, jt[i].jtiba,
               jt[i].jumlahkursi,
               jt[i].nterbang);
    }

    if (pause) {
        system("pause");
        penerbanganuser();
    }
}

void rubahtanggal(char *tanggal, char* rubahtgl) {
    int d, m, y;
    char* koma = strchr(tanggal, ',');
    
    if(koma && strlen(koma) >= 11){
        sscanf(koma + 2, "%d/%d/%d", &d, &m, &y);
        sprintf(rubahtgl, "%04d%02d%02d", y, m, d);
    } else {
        strcpy(rubahtgl, "99999999");
    }
}

void urutjadwal(struct jadwal *data, int jumlah) {
    char tanggal1[10], tanggal2[10];

    for(int i=0; i<jumlah-1; i++){
        for(int j=i+1; j<jumlah; j++){
            rubahtanggal(data[i].haritanggal, tanggal1);
            rubahtanggal(data[j].haritanggal, tanggal2);
            if(strcmp(tanggal1, tanggal2) > 0){
                struct jadwal temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }
}

void belitiket() {
    char kode[10], konfirmasi;
    int i, found = 0;

    system("cls");
    int totaljadwal = loadjadwal();
    tampiljadwal(0);

    printf("\nMasukkan kode penerbangan yang ingin dibeli: ");
    scanf("%s", kode);

    for (i = 0; i < totaljadwal; i++) {
        if (strcmp(kode, jt[i].nterbang) == 0) {
            found = 1;

            FILE *accf = fopen("accdata.dat", "rb");
            int akunDitemukan = 0;
            while (fread(&acc, sizeof(struct account), 1, accf)) {
                if (strcmp(acc.nam, namm) == 0) {
                    akunDitemukan = 1;
                    break;
                }
            }
            fclose(accf);

            if (!akunDitemukan) {
                printf("Akun tidak ditemukan.\n");
                system("pause");
                penerbanganuser();
                return;
            }

            system("cls");
            printf("\nBerikut detail tiket yang Anda pilih:\n");
            printf("Tanggal       : %s\n", jt[i].haritanggal);
            printf("Maskapai      : %s\n", jt[i].maskapai);
            printf("Rute          : %s - %s (%s)\n", jt[i].kdterbang, jt[i].kdtiba, jt[i].nterbang);
            printf("Keberangkatan : %s (%s)\n", jt[i].kkeberangkatan, jt[i].jberangkat);
            printf("Kedatangan    : %s (%s)\n", jt[i].ktiba, jt[i].jtiba);
            printf("Harga         : Rp%ld\n", jt[i].harga);
            printf("Saldo Anda    : Rp%d\n", acc.saldo);

            do {
                printf("\nApakah Anda yakin ingin membeli tiket ini (Y/N)? ");
                getchar();
                konfirmasi = getchar();
                while (getchar() != '\n');
                if (konfirmasi != 'Y' && konfirmasi != 'y' && konfirmasi != 'N' && konfirmasi != 'n') {
                    printf("Input tidak valid. Silakan masukkan Y atau N.\n");
                }
            } while (konfirmasi != 'Y' && konfirmasi != 'y' && konfirmasi != 'N' && konfirmasi != 'n');

            if (konfirmasi == 'N' || konfirmasi == 'n') {
                printf("Pembelian dibatalkan..\n");
                system("pause");
                usermenu();
                return;
            }

            if (jt[i].jumlahkursi <= 0) {
                printf("Maaf, tiket sudah habis.\n");
                system("pause");
                penerbanganuser();
                return;
            }

            if (acc.saldo < jt[i].harga) {
                printf("\nSaldo Anda tidak mencukupi. Lakukan Top-Up!\n");
                enter();
                manajemenkeuangan();
                return;
            }

            FILE *update = fopen("Jadwal.txt", "r");
            FILE *temp = fopen("tempJadwal.txt", "w");
            struct jadwal tempJadwal;

            if (update == NULL || temp == NULL) {
                printf("Gagal membuka file jadwal.\n");
                system("pause");
                penerbanganuser();
                return;
            }

            while (!feof(update)) {
                if (fscanf(update, " %[^\n]\n%[^\n]\n%[^\n]\n%[^\n]\n%[^\n]\n%[^\n]\n%[^\n]\n%[^\n]\n%[^\n]\n%ld\n%d\n",
                    tempJadwal.haritanggal, tempJadwal.maskapai, tempJadwal.nterbang, tempJadwal.kkeberangkatan,
                    tempJadwal.ktiba, tempJadwal.kdterbang, tempJadwal.kdtiba, tempJadwal.jberangkat,
                    tempJadwal.jtiba, &tempJadwal.harga, &tempJadwal.jumlahkursi) == 11) {

                    if (strcmp(tempJadwal.nterbang, kode) == 0 && tempJadwal.jumlahkursi > 0) {
                        tempJadwal.jumlahkursi -= 1;
                        acc.nomorkursi = tempJadwal.jumlahkursi + 1;
                    }

                    fprintf(temp, "%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%ld\n%d\n",
                        tempJadwal.haritanggal, tempJadwal.maskapai, tempJadwal.nterbang, tempJadwal.kkeberangkatan,
                        tempJadwal.ktiba, tempJadwal.kdterbang, tempJadwal.kdtiba, tempJadwal.jberangkat,
                        tempJadwal.jtiba, tempJadwal.harga, tempJadwal.jumlahkursi);
                }
            }

            fclose(update);
            fclose(temp);
            remove("Jadwal.txt");
            rename("tempJadwal.txt", "Jadwal.txt");

            acc.saldo -= jt[i].harga;
            strcpy(acc.tanggal, jt[i].haritanggal);
            strcpy(acc.kode, jt[i].nterbang);
            acc.statusbeli = 1;

            FILE *dataAcc = fopen("accdata.dat", "rb");
            FILE *tempDataAcc = fopen("tempaccdata.dat", "wb");
            struct account dataTemp;

            while (fread(&dataTemp, sizeof(struct account), 1, dataAcc)) {
                if (strcmp(dataTemp.nam, acc.nam) == 0) {
                    dataTemp = acc;
                }
                fwrite(&dataTemp, sizeof(struct account), 1, tempDataAcc);
            }
            fclose(dataAcc);
            fclose(tempDataAcc);
            remove("accdata.dat");
            rename("tempaccdata.dat", "accdata.dat");

            FILE *trx = fopen("transaksi.txt", "a");
            if (trx != NULL) {
                fprintf(trx, "%s\n%s\n%s\n%s\n%s\n%ld\n%d\n---\n", acc.nam, acc.tanggal, acc.kode,
                    jt[i].kkeberangkatan, jt[i].ktiba, jt[i].harga, acc.nomorkursi);
                fclose(trx);
            } else {
                printf("Gagal menyimpan transaksi.\n");
            }

            system("cls");
            printf("\nPembelian tiket berhasil.\n");
            printf("Nama Penumpang : %s\n", acc.nam);
            printf("Kode Tiket     : %s\n", acc.kode);
            printf("Rute           : %s ke %s\n", jt[i].kkeberangkatan, jt[i].ktiba);
            printf("Tanggal        : %s\n", acc.tanggal);
            printf("Jam Berangkat  : %s - %s\n", jt[i].jberangkat, jt[i].jtiba);
            printf("Nomor Kursi    : %d\n", acc.nomorkursi);
            printf("Sisa Saldo     : %d\n", acc.saldo);
            enter();
            penerbanganuser();
            return;
        }
    }

    if (!found) {
        printf("Kode penerbangan tidak ditemukan.\n");
        system("pause");
        penerbanganuser();
    }
}

int loadjadwal() {
    FILE *data = fopen("Jadwal.txt", "r");
    if (!data) {
        printf("\nGagal membuka file Jadwal.txt...\n");
        return 0;
    }
    int n = 0;
    while (!feof(data) && n < maksjadwal) {
        fscanf(data, "%[^\n]\n", jt[n].haritanggal);
        fscanf(data, "%[^\n]\n", jt[n].maskapai);
        fscanf(data, "%[^\n]\n", jt[n].nterbang);
        fscanf(data, "%[^\n]\n", jt[n].kkeberangkatan);
        fscanf(data, "%[^\n]\n", jt[n].ktiba);
        fscanf(data, "%[^\n]\n", jt[n].kdterbang);
        fscanf(data, "%[^\n]\n", jt[n].kdtiba);
        fscanf(data, "%[^\n]\n", jt[n].jberangkat);
        fscanf(data, "%[^\n]\n", jt[n].jtiba);
        fscanf(data, "%ld\n", &jt[n].harga);
        fscanf(data, "%d\n", &jt[n].jumlahkursi);
        n++;
    }
    fclose(data);
    return n;
}

void lihattiket() {
    FILE *trx = fopen("transaksi.txt", "r");
    if (trx == NULL) {
        printf("Data transaksi tidak ditemukan!\n");
        system("pause");
        return;
    }

    char baris[100];
    char nama[50], tanggal[30], kode[20], asal[30], tujuan[30], harga[30];
    int nomorkursi, found = 0;

    system("cls");
    while (fgets(baris, sizeof(baris), trx)) {
        strcpy(nama, baris);
        nama[strcspn(nama, "\n")] = '\0';

        fgets(tanggal, sizeof(tanggal), trx);
        fgets(kode, sizeof(kode), trx);
        fgets(asal, sizeof(asal), trx);
        fgets(tujuan, sizeof(tujuan), trx);
        fgets(harga, sizeof(harga), trx);
        fscanf(trx, "%d\n", &nomorkursi);
        fgets(baris, sizeof(baris), trx);

        tanggal[strcspn(tanggal, "\n")] = '\0';
        kode[strcspn(kode, "\n")] = '\0';
        asal[strcspn(asal, "\n")] = '\0';
        tujuan[strcspn(tujuan, "\n")] = '\0';
        harga[strcspn(harga, "\n")] = '\0';

        printf("\nTiket Ditemukan\n");
        if (strcmp(nama, namm) == 0) {
            found = 1;
            printf("Nama            : %s\n", nama);
            printf("Tanggal         : %s\n", tanggal);
            printf("Rute            : %s - %s\n", asal, tujuan);
            printf("Kode Penerbangan: %s\n", kode);
            printf("Harga Tiket     : %s\n", harga);
            printf("Nomor Kursi     : %d\n", nomorkursi);

            FILE *accf = fopen("accdata.dat", "rb");
            struct account acc;
            int status = 0;
            while (fread(&acc, sizeof(acc), 1, accf)) {
                if (strcmp(acc.nam, namm) == 0) {
                    status = acc.checkinstatus;
                    break;
                }
            }
            fclose(accf);

            printf("Status Check-in : %s\n", status == 1 ? "Sudah Check-in" : "Belum Check-in");
        }
    }

    fclose(trx);
    if (!found) {
        printf("Anda belum membeli tiket.\n");
    }

    enter();
    penerbanganuser();
}

void checkin() {
    char buffer[256];
    int found = 0;
    struct account acc;
    char tanggal[30], keberangkatan[30], kedatangan[30], kdt[30], kembali[10];
    char harga[30], nomorkursi[10], delimiter[10];
    char namatrx[50];

    system("cls");
    printf("Masukkan kode penerbangan untuk check-in: ");
    fgets(acc.kode, sizeof(acc.kode), stdin);
    acc.kode[strcspn(acc.kode, "\n")] = '\0';

    FILE *trx = fopen("transaksi.txt", "r");
    if (trx == NULL) {
        printf("Data transaksi tidak ditemukan!\n");
        system("pause");
        return;
    }

    while (fgets(buffer, sizeof(buffer), trx)) {
        strcpy(namatrx, buffer);
        namatrx[strcspn(namatrx, "\n")] = '\0';

        fgets(tanggal, sizeof(tanggal), trx);
        fgets(kdt, sizeof(kdt), trx);
        fgets(keberangkatan, sizeof(keberangkatan), trx);
        fgets(kedatangan, sizeof(kedatangan), trx);
        fgets(harga, sizeof(harga), trx);
        fgets(nomorkursi, sizeof(nomorkursi), trx);
        fgets(delimiter, sizeof(delimiter), trx);

        tanggal[strcspn(tanggal, "\n")] = '\0';
        kdt[strcspn(kdt, "\n")] = '\0';
        keberangkatan[strcspn(keberangkatan, "\n")] = '\0';
        kedatangan[strcspn(kedatangan, "\n")] = '\0';
        nomorkursi[strcspn(nomorkursi, "\n")] = '\0';

        if (strcmp(namatrx, namm) == 0 && strcmp(kdt, acc.kode) == 0) {
            found = 1;
            break;
        }
    }
    fclose(trx);

    if (!found) {
        printf("Data transaksi tidak ditemukan...\n");
        system("pause");
        return;
    }

    FILE *accfile = fopen("accdata.dat", "r+b");
    if (accfile == NULL) {
        printf("Gagal membuka data akun!\n");
        system("pause");
        return;
    }

    while (fread(&acc, sizeof(struct account), 1, accfile)) {
        if (strcmp(acc.nam, namm) == 0) {
            acc.checkinstatus = 1;
            acc.nomorkursi = atoi(nomorkursi);
            strcpy(acc.tanggal, tanggal);     
            strcpy(acc.kode, kdt);            
            fseek(accfile, -(long)sizeof(struct account), SEEK_CUR);
            fwrite(&acc, sizeof(struct account), 1, accfile);
            break;
        }
    }
    fclose(accfile);

    system("cls");
    printf("\nCheck-in berhasil!\n\n");
    printf("Data akun Anda:\n");
    printf("Nama Pengguna        : %s\n", acc.nam);
    printf("No. Telepon          : %s\n", acc.no);
    printf("Tempat/Tanggal Lahir : %s\n", acc.tanggal);
    printf("Alamat               : %s\n", acc.addres);
    printf("Rute Penerbangan     : %s - %s\n", keberangkatan, kedatangan);
    printf("Kode Penerbangan     : %s\n", acc.kode);
    printf("Nomor Kursi          : %d\n", acc.nomorkursi);
    printf("Status Check-in      : Sudah check-in\n");

    do {
        printf("\nKetik [0] untuk kembali\n");
        fgets(kembali, sizeof(kembali), stdin);
        kembali[strcspn(kembali, "\n")] = '\0';

        if (strcmp(kembali, "0") != 0) {
            printf("Input tidak valid. Silakan coba lagi.\n");
        }
    } while (strcmp(kembali, "0") != 0);

    usermenu();
}