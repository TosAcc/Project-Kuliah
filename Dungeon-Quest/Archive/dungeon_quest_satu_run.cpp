#include <iostream>
#include <string>
using namespace std;

int main() {
    const int JUMLAH_LANTAI = 5;

    // Data karakter disimpan dalam array.
    string namaKelas[3] = {"Warrior", "Archer", "Mage"};
    int hpKelas[3] = {150, 120, 100};
    int attackKelas[3] = {30, 38, 45};
    int defenseKelas[3] = {12, 7, 4};

    // Data monster setiap lantai.
    string namaMonster[JUMLAH_LANTAI] = {
        "Goblin", "Skeleton", "Orc", "Dark Knight", "Dungeon Lord"
    };
    int hpMonster[JUMLAH_LANTAI] = {50, 70, 90, 120, 180};
    int attackMonster[JUMLAH_LANTAI] = {10, 15, 20, 25, 28};
    int defenseMonster[JUMLAH_LANTAI] = {2, 4, 7, 10, 14};
    int hadiahEXP[JUMLAH_LANTAI] = {50, 70, 90, 110, 150};
    int hadiahGold[JUMLAH_LANTAI] = {20, 30, 40, 50, 100};

    string namaPemain;
    int pilihanKelas, hp, hpMaks, attack, defense;
    int level = 1, exp = 0, gold = 0, potion = 4;
    bool gameOver = false;

    cout << "======================================\n";
    cout << "             DUNGEON QUEST\n";
    cout << "          THE FIVE FLOORS\n";
    cout << "======================================\n\n";

    cout << "Masukkan nama pemain: ";
    cin >> namaPemain;

    cout << "\nPilih karakter:\n";
    for (int i = 0; i < 3; i++) {
        cout << i + 1 << ". " << namaKelas[i]
             << " | HP: " << hpKelas[i]
             << " | Attack: " << attackKelas[i]
             << " | Defense: " << defenseKelas[i] << '\n';
    }

    cout << "Pilihan: ";
    cin >> pilihanKelas;

    if (pilihanKelas < 1 || pilihanKelas > 3) {
        pilihanKelas = 1;
        cout << "Pilihan tidak tersedia. Karakter menjadi Warrior.\n";
    }

    pilihanKelas--;
    hpMaks = hpKelas[pilihanKelas];
    hp = hpMaks;
    attack = attackKelas[pilihanKelas];
    defense = defenseKelas[pilihanKelas];

    cout << "\nSelamat datang, " << namaPemain << "!\n";
    cout << "Karakter: " << namaKelas[pilihanKelas] << '\n';
    cout << "Kamu harus mengalahkan lima monster untuk menyelesaikan dungeon.\n";

    // Perulangan untuk menjelajahi lima lantai dungeon.
    for (int lantai = 0; lantai < JUMLAH_LANTAI && !gameOver; lantai++) {
        int hpMusuh = hpMonster[lantai];

        cout << "\n======================================\n";
        cout << "             LANTAI " << lantai + 1 << '\n';
        cout << "======================================\n";
        cout << "Monster: " << namaMonster[lantai] << '\n';

        // Perulangan pertarungan sampai salah satu pihak kalah.
        while (hp > 0 && hpMusuh > 0) {
            int aksi;
            bool bertahan = false;

            cout << "\n" << namaPemain << " | HP: " << hp << "/" << hpMaks
                 << " | Level: " << level << " | EXP: " << exp << '\n';
            cout << namaMonster[lantai] << " | HP: " << hpMusuh << '\n';
            cout << "1. Attack\n";
            cout << "2. Use Potion (" << potion << " tersisa)\n";
            cout << "3. Defend\n";
            cout << "Pilih aksi: ";
            cin >> aksi;

            if (aksi == 1) {
                int damage = attack - defenseMonster[lantai];
                if (damage < 1) damage = 1;

                hpMusuh -= damage;
                if (hpMusuh < 0) hpMusuh = 0;

                cout << "\nKamu menyerang " << namaMonster[lantai]
                     << " sebesar " << damage << " damage.\n";
            } else if (aksi == 2) {
                if (potion > 0 && hp < hpMaks) {
                    hp += 30;
                    if (hp > hpMaks) hp = hpMaks;
                    potion--;
                    cout << "Potion digunakan. HP sekarang: " << hp << "/"
                         << hpMaks << '\n';
                } else {
                    cout << "Potion tidak dapat digunakan.\n";
                    continue;
                }
            } else if (aksi == 3) {
                bertahan = true;
                cout << "Kamu bersiap menahan serangan monster.\n";
            } else {
                cout << "Pilihan tidak valid. Coba lagi.\n";
                continue;
            }

            // Monster menyerang jika masih hidup.
            if (hpMusuh > 0) {
                int damageMusuh = attackMonster[lantai] - defense;
                if (damageMusuh < 1) damageMusuh = 1;

                if (bertahan) {
                    damageMusuh /= 2;
                    if (damageMusuh < 1) damageMusuh = 1;
                }

                hp -= damageMusuh;
                if (hp < 0) hp = 0;

                cout << namaMonster[lantai] << " menyerang sebesar "
                     << damageMusuh << " damage.\n";
                cout << "HP kamu tersisa: " << hp << '\n';
            }
        }

        if (hp <= 0) {
            gameOver = true;
            cout << "\nGAME OVER! Kamu dikalahkan oleh "
                 << namaMonster[lantai] << ".\n";
        } else {
            cout << "\n" << namaMonster[lantai] << " berhasil dikalahkan!\n";
            exp += hadiahEXP[lantai];
            gold += hadiahGold[lantai];
            cout << "EXP +" << hadiahEXP[lantai]
                 << " | Gold +" << hadiahGold[lantai] << '\n';

            // Pemain dapat naik level jika EXP mencukupi.
            while (level < 5 && exp >= level * 50) {
                exp -= level * 50;
                level++;
                hpMaks += 20;
                hp += 20;
                attack += 5;
                defense += 2;
                if (hp > hpMaks) hp = hpMaks;

                cout << "LEVEL UP! Level sekarang: " << level << '\n';
                cout << "HP Maks +20, Attack +5, Defense +2.\n";
            }

            cout << "Status: HP " << hp << "/" << hpMaks
                 << " | Level " << level
                 << " | Gold " << gold
                 << " | Potion " << potion << '\n';
        }
    }

    cout << "\n======================================\n";
    if (!gameOver) {
        cout << "              YOU WIN!\n";
        cout << "Kamu berhasil mengalahkan Dungeon Lord!\n";
    }
    cout << "           HASIL PERMAINAN\n";
    cout << "======================================\n";
    cout << "Nama      : " << namaPemain << '\n';
    cout << "Karakter  : " << namaKelas[pilihanKelas] << '\n';
    cout << "Level     : " << level << '\n';
    cout << "HP        : " << hp << "/" << hpMaks << '\n';
    cout << "EXP       : " << exp << '\n';
    cout << "Gold      : " << gold << '\n';
    cout << "Potion    : " << potion << '\n';

    return 0;
}