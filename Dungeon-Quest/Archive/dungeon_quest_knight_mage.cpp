#include <iostream>
#include <string>
using namespace std;

void tampilkanJudul() {
    cout << "======================================\n";
    cout << "             DUNGEON QUEST\n";
    cout << "          THE FIVE FLOORS\n";
    cout << "======================================\n\n";
}

void tampilkanKarakter(string namaKelas[], int hpKelas[], int attackKelas[]) {
    cout << "Pilih karakter:\n";
    for (int i = 0; i < 2; i++) {
        cout << i + 1 << ". " << namaKelas[i]
             << " | HP: " << hpKelas[i]
             << " | Attack: " << attackKelas[i] << '\n';
    }
}

int hitungDamage(int attack) {
    return attack < 1 ? 1 : attack;
}

void tampilkanStatus(string namaPemain, int hp, int hpMaks, int level,
                     int exp, string namaMonster, int hpMusuh) {
    cout << "\n" << namaPemain << " | HP: " << hp << "/" << hpMaks
         << " | Level: " << level << " | EXP: " << exp << '\n';
    cout << namaMonster << " | HP: " << hpMusuh << '\n';
}

void tampilkanHasil(string namaPemain, string namaKelas, int level,
                    int hp, int hpMaks, int exp, int gold, int potion,
                    bool gameOver) {
    cout << "\n======================================\n";
    if (gameOver) {
        cout << "              GAME OVER\n";
    } else {
        cout << "               YOU WIN!\n";
        cout << "Kamu berhasil mengalahkan Dungeon Lord!\n";
    }
    cout << "           HASIL PERMAINAN\n";
    cout << "======================================\n";
    cout << "Nama      : " << namaPemain << '\n';
    cout << "Karakter  : " << namaKelas << '\n';
    cout << "Level     : " << level << '\n';
    cout << "HP        : " << hp << "/" << hpMaks << '\n';
    cout << "EXP       : " << exp << '\n';
    cout << "Gold      : " << gold << '\n';
    cout << "Potion    : " << potion << '\n';
}

int main() {
    const int JUMLAH_LANTAI = 5;

    string namaKelas[2] = {"Knight", "Mage"};
    int hpKelas[2] = {160, 110};
    int attackKelas[2] = {28, 40};

    string namaMonster[JUMLAH_LANTAI] = {
        "Goblin", "Skeleton", "Orc", "Dark Knight", "Dungeon Lord"
    };
    int hpMonster[JUMLAH_LANTAI] = {50, 70, 90, 120, 280};
    int attackMonster[JUMLAH_LANTAI] = {10, 15, 20, 25, 28};
    int hadiahEXP[JUMLAH_LANTAI] = {50, 70, 90, 110, 150};
    int hadiahGold[JUMLAH_LANTAI] = {20, 30, 40, 50, 100};

    string namaPemain;
    int pilihanKelas;
    int hp, hpMaks, attack;
    int level = 1, exp = 0, gold = 0, potion = 2;
    int cooldownPower = 0, cooldownFireball = 0;
    bool gameOver = false;

    tampilkanJudul();
    cout << "Masukkan nama pemain (tanpa spasi): ";
    cin >> namaPemain;

    tampilkanKarakter(namaKelas, hpKelas, attackKelas);
    cout << "Pilihan: ";
    cin >> pilihanKelas;
    if (pilihanKelas < 1 || pilihanKelas > 2) pilihanKelas = 1;

    pilihanKelas--;
    hpMaks = hpKelas[pilihanKelas];
    hp = hpMaks;
    attack = attackKelas[pilihanKelas];

    cout << "\nSelamat datang, " << namaPemain << "!\n";
    cout << "Kalahkan lima monster untuk menyelesaikan dungeon.\n";

    // Cooldown tetap tersimpan ketika pemain berpindah lantai.
    for (int lantai = 0; lantai < JUMLAH_LANTAI && !gameOver; lantai++) {
        int hpMusuh = hpMonster[lantai];

        cout << "\n======================================\n";
        cout << "                LANTAI " << lantai + 1 << '\n';
        cout << "======================================\n";
        cout << "Monster: " << namaMonster[lantai] << '\n';

        while (hp > 0 && hpMusuh > 0) {
            int aksi;
            bool powerDipakai = false, fireballDipakai = false;
            bool guardAktif = false;

            tampilkanStatus(namaPemain, hp, hpMaks, level, exp,
                            namaMonster[lantai], hpMusuh);

            cout << "\nPilih aksi:\n";
            cout << "1. Attack\n";
            cout << "2. Use Potion (" << potion << " tersisa)\n";
            cout << "3. Shop (Gold: " << gold << ")\n";
            cout << (level >= 2 ? "4. Power Strike" : "4. Power Strike (Unlock Level 2)");
            if (level >= 2) cout << " - Cooldown: " << cooldownPower << " giliran";
            cout << '\n';
            cout << (level >= 3 ? "5. Fireball" : "5. Fireball (Unlock Level 3)");
            if (level >= 3) cout << " - Cooldown: " << cooldownFireball << " giliran";
            cout << '\n';
            cout << "6. Guard (kurangi 40% damage serangan berikutnya)\n";
            cout << "Pilih aksi: ";
            cin >> aksi;

            if (aksi == 1) {
                int damage = hitungDamage(attack);
                hpMusuh -= damage;
                if (hpMusuh < 0) hpMusuh = 0;
                cout << "Kamu menyerang " << namaMonster[lantai]
                     << " sebesar " << damage << " damage.\n";
            } else if (aksi == 2) {
                if (potion > 0 && hp < hpMaks) {
                    hp += 30;
                    if (hp > hpMaks) hp = hpMaks;
                    potion--;
                    cout << "Potion digunakan. HP: " << hp << "/" << hpMaks << '\n';
                } else {
                    cout << "Potion tidak dapat digunakan.\n";
                    continue;
                }
            } else if (aksi == 3) {
                int pilihanToko;
                cout << "\n========== SHOP ==========\n";
                cout << "1. Potion (+1) - 20 Gold\n";
                cout << "2. Upgrade Weapon I (+5 Attack) - 50 Gold\n";
                cout << "3. Upgrade Weapon II (+10 Attack) - 75 Gold\n";
                cout << "4. Kembali ke aksi\n";
                cout << "Pilih: ";
                cin >> pilihanToko;

                if (pilihanToko == 1 && gold >= 20) {
                    gold -= 20;
                    potion++;
                } else if (pilihanToko == 2 && gold >= 50) {
                    gold -= 50;
                    attack += 5;
                } else if (pilihanToko == 3 && gold >= 75) {
                    gold -= 75;
                    attack += 10;
                } else if (pilihanToko >= 1 && pilihanToko <= 3) {
                    cout << "Gold tidak cukup.\n";
                }
                continue; // Shop tidak menghabiskan giliran.
            } else if (aksi == 4) {
                if (level < 2) {
                    cout << "Power Strike terbuka pada Level 2.\n";
                    continue;
                } else if (cooldownPower > 0) {
                    cout << "Power Strike belum siap.\n";
                    continue;
                } else {
                    int damage = hitungDamage(attack * 2);
                    hpMusuh -= damage;
                    if (hpMusuh < 0) hpMusuh = 0;
                    cooldownPower = 3;
                    powerDipakai = true;
                    cout << "POWER STRIKE! Damage: " << damage << '\n';
                }
            } else if (aksi == 5) {
                if (level < 3) {
                    cout << "Fireball terbuka pada Level 3.\n";
                    continue;
                } else if (cooldownFireball > 0) {
                    cout << "Fireball belum siap.\n";
                    continue;
                } else {
                    int damage = hitungDamage(attack * 2 + 10);
                    hpMusuh -= damage;
                    if (hpMusuh < 0) hpMusuh = 0;
                    cooldownFireball = 4;
                    fireballDipakai = true;
                    cout << "FIREBALL! Damage: " << damage << '\n';
                }
            } else if (aksi == 6) {
                guardAktif = true;
                cout << "Guard aktif! Damage serangan berikutnya berkurang 40%.\n";
            } else {
                cout << "Pilihan tidak valid.\n";
                continue;
            }

            if (hpMusuh > 0) {
                int damageMusuh = hitungDamage(attackMonster[lantai]);
                if (guardAktif) damageMusuh = damageMusuh * 60 / 100;
                if (damageMusuh < 1) damageMusuh = 1;
                hp -= damageMusuh;
                if (hp < 0) hp = 0;
                cout << namaMonster[lantai] << " menyerang sebesar "
                     << damageMusuh << " damage.\n";
            }

            if (cooldownPower > 0 && !powerDipakai) cooldownPower--;
            if (cooldownFireball > 0 && !fireballDipakai) cooldownFireball--;
        }

        if (hp <= 0) {
            gameOver = true;
            cout << "\nKamu dikalahkan oleh " << namaMonster[lantai] << ".\n";
        } else {
            cout << "\n" << namaMonster[lantai] << " berhasil dikalahkan!\n";
            exp += hadiahEXP[lantai];
            gold += hadiahGold[lantai];
            cout << "EXP +" << hadiahEXP[lantai]
                 << " | Gold +" << hadiahGold[lantai] << '\n';

            while (level < 5 && exp >= level * 50) {
                exp -= level * 50;
                level++;
                hpMaks += 20;
                hp += 20;
                attack += 5;
                if (hp > hpMaks) hp = hpMaks;

                cout << "LEVEL UP! Level sekarang: " << level << '\n';
                cout << "HP Maks +20, Attack +5.\n";
                if (level == 2) cout << "SKILL UNLOCKED: Power Strike!\n";
                if (level == 3) cout << "SKILL UNLOCKED: Fireball!\n";
            }
        }
    }

    tampilkanHasil(namaPemain, namaKelas[pilihanKelas], level,
                   hp, hpMaks, exp, gold, potion, gameOver);
    return 0;
}