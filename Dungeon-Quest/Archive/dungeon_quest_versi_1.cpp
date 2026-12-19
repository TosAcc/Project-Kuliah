#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>

using namespace std;

// ============================================================
// DUNGEON QUEST - Text Based RPG
// Materi: input/output, loop, percabangan, fungsi/prosedur,
// array, identifier, operator, dan tipe data.
// Tidak menggunakan class, vector, database, atau library grafis.
// ============================================================

const int JUMLAH_KELAS = 3;
const int JUMLAH_LANTAI = 5;
const int JUMLAH_POTION = 2;

// Data kelas karakter disimpan dalam array.
const string namaKelas[JUMLAH_KELAS] = {
    "Warrior", "Archer", "Mage"
};
const int hpDasar[JUMLAH_KELAS] = {160, 125, 105};
const int attackDasar[JUMLAH_KELAS] = {28, 34, 42};
const int defenseDasar[JUMLAH_KELAS] = {12, 7, 4};

// Data monster untuk setiap lantai.
const string namaMonster[JUMLAH_LANTAI] = {
    "Goblin", "Skeleton", "Orc", "Dark Knight", "Dungeon Lord"
};
const int hpMonster[JUMLAH_LANTAI] = {55, 80, 120, 170, 260};
const int attackMonster[JUMLAH_LANTAI] = {14, 18, 22, 27, 24};
const int defenseMonster[JUMLAH_LANTAI] = {4, 7, 10, 13, 16};
const int rewardEXP[JUMLAH_LANTAI] = {50, 75, 100, 125, 200};
const int rewardGold[JUMLAH_LANTAI] = {25, 35, 45, 60, 100};

// Data potion disimpan dalam array.
const string namaPotion[JUMLAH_POTION] = {
    "Small Potion", "Large Potion"
};
const int efekPotion[JUMLAH_POTION] = {35, 70};
const int hargaPotion[JUMLAH_POTION] = {25, 45};

// Data pemain.
string namaPemain;
string kelasPemain;
int hpMaks = 0;
int hpPemain = 0;
int attackPemain = 0;
int defensePemain = 0;
int levelPemain = 1;
int expPemain = 0;
int goldPemain = 0;
int jumlahPotion[JUMLAH_POTION] = {0, 0};
int totalKemenangan = 0;

// Membaca angka dan memvalidasi rentang input.
// Fungsi ini juga membersihkan sisa karakter pada baris input.
int inputAngka(const string &pesan, int batasBawah, int batasAtas) {
    int nilai;

    while (true) {
        cout << pesan;

        if (cin >> nilai) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (nilai >= batasBawah && nilai <= batasAtas) {
                return nilai;
            }
        } else {
            if (cin.eof()) {
                cout << "\nInput berakhir. Program ditutup.\n";
                exit(0);
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Input tidak valid. Masukkan angka "
             << batasBawah << " sampai " << batasAtas << ".\n";
    }
}

void garis() {
    cout << "==================================================\n";
}

void tampilkanJudul() {
    garis();
    cout << "                 DUNGEON QUEST\n";
    cout << "             THE FIVE FLOORS\n";
    garis();
}

void tampilkanPanduan() {
    tampilkanJudul();
    cout << "PANDUAN PERMAINAN\n\n";
    cout << "1. Selesaikan lima lantai dungeon.\n";
    cout << "2. Kalahkan monster untuk mendapatkan EXP dan gold.\n";
    cout << "3. Gunakan potion untuk memulihkan HP.\n";
    cout << "4. Gunakan aksi Defend untuk mengurangi serangan musuh berikutnya.\n";
    cout << "5. Belilah potion di toko setelah menyelesaikan lantai 1-4.\n";
    cout << "6. Kalahkan Dungeon Lord di lantai 5 untuk menang.\n\n";
    cout << "AKSI SAAT BERTARUNG\n";
    cout << "1. Attack       : menyerang monster.\n";
    cout << "2. Use Potion   : menggunakan potion.\n";
    cout << "3. Defend       : mengurangi damage serangan monster berikutnya.\n";
    cout << "\nCatatan: aksi yang tidak valid atau potion yang tidak dapat digunakan\n";
    cout << "tidak akan membuat monster mendapatkan giliran menyerang.\n";
    garis();
}

void resetDataPemain() {
    hpMaks = 0;
    hpPemain = 0;
    attackPemain = 0;
    defensePemain = 0;
    levelPemain = 1;
    expPemain = 0;
    goldPemain = 35;
    jumlahPotion[0] = 2;
    jumlahPotion[1] = 1;
    totalKemenangan = 0;
}

void pilihKarakter() {
    tampilkanJudul();
    cout << "PILIH KARAKTER\n\n";

    for (int i = 0; i < JUMLAH_KELAS; i++) {
        cout << i + 1 << ". " << namaKelas[i]
             << " | HP: " << hpDasar[i]
             << " | Attack: " << attackDasar[i]
             << " | Defense: " << defenseDasar[i] << '\n';
    }

    int pilihan = inputAngka("\nPilih kelas (1-3): ", 1, JUMLAH_KELAS);
    int indeks = pilihan - 1;

    kelasPemain = namaKelas[indeks];
    hpMaks = hpDasar[indeks];
    hpPemain = hpMaks;
    attackPemain = attackDasar[indeks];
    defensePemain = defenseDasar[indeks];

    cout << "\nKamu memilih " << kelasPemain << ".\n";
}

void tampilkanStatus() {
    garis();
    cout << "                 CHARACTER STATUS\n";
    garis();
    cout << "Nama       : " << namaPemain << '\n';
    cout << "Kelas      : " << kelasPemain << '\n';
    cout << "Level      : " << levelPemain << '\n';
    cout << "HP         : " << hpPemain << "/" << hpMaks << '\n';
    cout << "Attack     : " << attackPemain << '\n';
    cout << "Defense    : " << defensePemain << '\n';
    cout << "EXP        : " << expPemain;

    if (levelPemain < 5) {
        cout << "/" << levelPemain * 50;
    } else {
        cout << " (MAX LEVEL)";
    }

    cout << '\n';
    cout << "Gold       : " << goldPemain << '\n';
    cout << "Kemenangan : " << totalKemenangan << '\n';
    garis();
}

void tampilkanInventory() {
    garis();
    cout << "                    INVENTORY\n";
    garis();

    for (int i = 0; i < JUMLAH_POTION; i++) {
        cout << i + 1 << ". " << namaPotion[i]
             << " | Jumlah: " << jumlahPotion[i]
             << " | Memulihkan: " << efekPotion[i] << " HP\n";
    }

    garis();
}

// Mengembalikan true jika potion benar-benar berhasil digunakan.
bool gunakanPotion() {
    tampilkanInventory();
    cout << "0. Kembali ke pertarungan\n";

    int pilihan = inputAngka("Pilih potion (0-2): ", 0, JUMLAH_POTION);

    if (pilihan == 0) {
        cout << "Kamu membatalkan penggunaan potion.\n";
        return false;
    }

    int indeks = pilihan - 1;

    if (jumlahPotion[indeks] <= 0) {
        cout << "Potion tersebut habis. Giliran tidak digunakan.\n";
        return false;
    }

    if (hpPemain >= hpMaks) {
        cout << "HP masih penuh. Potion tidak digunakan.\n";
        return false;
    }

    int hpSebelum = hpPemain;
    hpPemain += efekPotion[indeks];

    if (hpPemain > hpMaks) {
        hpPemain = hpMaks;
    }

    jumlahPotion[indeks]--;

    cout << "\nKamu menggunakan " << namaPotion[indeks] << ".\n";
    cout << "HP pulih sebanyak " << hpPemain - hpSebelum << ".\n";
    cout << "HP sekarang: " << hpPemain << "/" << hpMaks << "\n";

    return true;
}

void serangMonster(int &hpMusuh, int defenseMusuh) {
    int damage = attackPemain - defenseMusuh;

    if (damage < 1) {
        damage = 1;
    }

    hpMusuh -= damage;

    if (hpMusuh < 0) {
        hpMusuh = 0;
    }

    cout << "\n" << namaPemain << " menyerang monster!\n";
    cout << "Damage: " << damage << '\n';
    cout << "HP monster tersisa: " << hpMusuh << '\n';
}

void monsterMenyerang(int attackMusuh, bool sedangBertahan) {
    int damage = attackMusuh - defensePemain;

    if (damage < 1) {
        damage = 1;
    }

    if (sedangBertahan) {
        damage /= 2;

        if (damage < 1) {
            damage = 1;
        }

        cout << "\nPertahanan berhasil mengurangi serangan monster!\n";
    }

    hpPemain -= damage;

    if (hpPemain < 0) {
        hpPemain = 0;
    }

    cout << "Monster menyerang balik!\n";
    cout << "Damage diterima: " << damage << '\n';
    cout << "HP pemain tersisa: " << hpPemain << "/" << hpMaks << '\n';
}

void cekLevelUp() {
    while (levelPemain < 5 && expPemain >= levelPemain * 50) {
        int kebutuhanEXP = levelPemain * 50;
        expPemain -= kebutuhanEXP;
        levelPemain++;

        hpMaks += 20;
        attackPemain += 4;
        defensePemain += 2;
        hpPemain += 20;

        if (hpPemain > hpMaks) {
            hpPemain = hpMaks;
        }

        cout << "\n==========================================\n";
        cout << "              LEVEL UP!\n";
        cout << "==========================================\n";
        cout << "Level sekarang : " << levelPemain << '\n';
        cout << "Max HP         : " << hpMaks << " (+20)\n";
        cout << "Attack         : " << attackPemain << " (+4)\n";
        cout << "Defense        : " << defensePemain << " (+2)\n";
        cout << "HP dipulihkan  : 20\n";
        cout << "==========================================\n";
    }
}

void berikanHadiah(int indeksMonster) {
    cout << "\nMonster berhasil dikalahkan!\n";

    expPemain += rewardEXP[indeksMonster];
    goldPemain += rewardGold[indeksMonster];
    totalKemenangan++;

    cout << "EXP diperoleh : " << rewardEXP[indeksMonster] << '\n';
    cout << "Gold diperoleh: " << rewardGold[indeksMonster] << '\n';
    cout << "Total Gold    : " << goldPemain << '\n';

    cekLevelUp();
}

// Mengembalikan true jika monster berhasil dikalahkan.
bool mulaiBattle(int indeksMonster) {
    int hpMusuh = hpMonster[indeksMonster];
    bool menang = false;

    garis();
    cout << "                 BATTLE START\n";
    garis();
    cout << "Lawan: " << namaMonster[indeksMonster] << '\n';
    cout << "HP Monster: " << hpMusuh << '\n';
    cout << "Attack Monster: " << attackMonster[indeksMonster] << '\n';
    cout << "Defense Monster: " << defenseMonster[indeksMonster] << '\n';

    while (hpPemain > 0 && hpMusuh > 0) {
        garis();
        cout << "Pemain : " << namaPemain
             << " | HP: " << hpPemain << "/" << hpMaks << '\n';
        cout << "Musuh  : " << namaMonster[indeksMonster]
             << " | HP: " << hpMusuh << '\n';
        garis();
        cout << "1. Attack\n";
        cout << "2. Use Potion\n";
        cout << "3. Defend\n";

        int aksi = inputAngka("Pilih aksi (1-3): ", 1, 3);
        bool aksiBerhasil = true;
        bool sedangBertahan = false;

        switch (aksi) {
            case 1:
                serangMonster(hpMusuh, defenseMonster[indeksMonster]);
                break;

            case 2:
                aksiBerhasil = gunakanPotion();
                break;

            case 3:
                sedangBertahan = true;
                cout << "\nKamu bersiap bertahan dari serangan berikutnya.\n";
                break;
        }

        // Aksi yang gagal/tidak jadi dilakukan tidak menghabiskan giliran.
        if (!aksiBerhasil) {
            continue;
        }

        // Monster tidak menyerang jika sudah kalah.
        if (hpMusuh > 0) {
            monsterMenyerang(attackMonster[indeksMonster], sedangBertahan);
        }
    }

    if (hpPemain <= 0) {
        cout << "\nHP pemain habis. Kamu dikalahkan oleh "
             << namaMonster[indeksMonster] << ".\n";
        return false;
    }

    if (hpMusuh <= 0) {
        menang = true;
        berikanHadiah(indeksMonster);
    }

    return menang;
}

void toko() {
    int pilihan;

    do {
        garis();
        cout << "                    DUNGEON SHOP\n";
        garis();
        cout << "Gold kamu: " << goldPemain << '\n';
        cout << "1. Small Potion | Heal " << efekPotion[0]
             << " HP | Harga " << hargaPotion[0] << " Gold\n";
        cout << "2. Large Potion | Heal " << efekPotion[1]
             << " HP | Harga " << hargaPotion[1] << " Gold\n";
        cout << "3. Lihat Inventory\n";
        cout << "4. Keluar dari toko\n";

        pilihan = inputAngka("Pilih menu (1-4): ", 1, 4);

        if (pilihan == 1 || pilihan == 2) {
            int indeks = pilihan - 1;
            int jumlahBeli = inputAngka("Jumlah yang ingin dibeli (1-10): ", 1, 10);
            int totalHarga = jumlahBeli * hargaPotion[indeks];

            if (goldPemain >= totalHarga) {
                goldPemain -= totalHarga;
                jumlahPotion[indeks] += jumlahBeli;

                cout << "Pembelian berhasil!\n";
                cout << "Potion ditambahkan: " << jumlahBeli << '\n';
                cout << "Sisa gold: " << goldPemain << '\n';
            } else {
                cout << "Gold tidak mencukupi.\n";
                cout << "Dibutuhkan: " << totalHarga << " Gold.\n";
            }
        } else if (pilihan == 3) {
            tampilkanInventory();
        }

    } while (pilihan != 4);
}

void mulaiPermainan() {
    resetDataPemain();

    tampilkanJudul();
    cout << "Masukkan nama petualang: ";
    getline(cin, namaPemain);

    if (namaPemain.empty()) {
        namaPemain = "Petualang";
    }

    pilihKarakter();

    cout << "\nPetualangan dimulai, " << namaPemain << "!\n";

    for (int lantai = 0; lantai < JUMLAH_LANTAI; lantai++) {
        garis();
        cout << "                  DUNGEON FLOOR " << lantai + 1 << '\n';
        garis();

        if (lantai == JUMLAH_LANTAI - 1) {
            cout << "BOSS STAGE: Kamu berhadapan dengan Dungeon Lord!\n";
        } else {
            cout << "Kamu memasuki lantai " << lantai + 1 << ".\n";
        }

        cout << "Monster yang muncul: " << namaMonster[lantai] << "\n\n";

        bool berhasil = mulaiBattle(lantai);

        if (!berhasil) {
            garis();
            cout << "                  GAME OVER\n";
            garis();
            cout << "Petualangan " << namaPemain << " berakhir di lantai "
                 << lantai + 1 << ".\n";
            tampilkanStatus();
            return;
        }

        if (lantai < JUMLAH_LANTAI - 1) {
            cout << "\nKamu berhasil melewati lantai " << lantai + 1 << ".\n";
            tampilkanStatus();
            toko();
        }
    }

    garis();
    cout << "                CONGRATULATIONS!\n";
    cout << "                  YOU WIN!\n";
    garis();
    cout << "Kamu berhasil mengalahkan Dungeon Lord!\n";
    cout << "Seluruh lantai dungeon berhasil diselesaikan.\n";
    tampilkanStatus();
}

void menuUtama() {
    int pilihan;

    do {
        tampilkanJudul();
        cout << "1. New Game\n";
        cout << "2. How to Play\n";
        cout << "3. Exit\n";

        pilihan = inputAngka("\nPilih menu (1-3): ", 1, 3);

        switch (pilihan) {
            case 1:
                mulaiPermainan();
                break;

            case 2:
                tampilkanPanduan();
                break;

            case 3:
                cout << "\nTerima kasih sudah bermain Dungeon Quest!\n";
                break;
        }

        if (pilihan != 3) {
            cout << "\nTekan Enter untuk kembali ke menu utama...";
            cin.get();
        }

    } while (pilihan != 3);
}

int main() {
    menuUtama();
    return 0;
}