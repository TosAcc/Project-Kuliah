#include <iostream>
#include <string>
using namespace std;

void tampilkanJudul() {
    cout << "======================================\n";
    cout << "             DUNGEON QUEST\n";
    cout << "          THE FIVE FLOORS\n";
    cout << "======================================\n\n";
}

void tampilkanKarakter() {
    cout << "Pilih karakter:\n";
    cout << "1. Knight | HP: 160 | Attack: 28\n";
    cout << "2. Mage   | HP: 110 | Attack: 40\n";
}

int hitungDamage(int attack) {
    if (attack < 1) return 1;
    return attack;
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

    // Data karakter: indeks 0 = Knight, indeks 1 = Mage.
    string namaKelas[2] = {"Knight", "Mage"};
    int hpKelas[2] = {160, 110};
    int attackKelas[2] = {28, 40};

    // Data monster disimpan sesuai urutan lantai.
    string namaMonster[JUMLAH_LANTAI] = {
        "Goblin", "Skeleton", "Orc", "Dark Knight", "Dungeon Lord"
    };
    int hpMonster[JUMLAH_LANTAI] = {50, 70, 90, 120, 280};
    int attackMonster[JUMLAH_LANTAI] = {10, 15, 20, 25, 28};
    int hadiahEXP[JUMLAH_LANTAI] = {50, 70, 90, 110, 150};
    int hadiahGold[JUMLAH_LANTAI] = {20, 30, 40, 50, 100};

    // Data awal pemain.
    string namaPemain;
    int pilihanKelas;
    int hp, hpMaks, attack;
    int level = 1, exp = 0, gold = 0, potion = 2;
    int cooldownPower = 0, cooldownFireball = 0;
    bool gameOver = false;

    tampilkanJudul();
    cout << "Masukkan nama pemain (tanpa spasi): ";
    cin >> namaPemain;

    // Tampilkan pilihan karakter dengan cout langsung, tanpa perulangan.
    tampilkanKarakter();
    cout << "Pilihan: ";
    cin >> pilihanKelas;

    // Jika pilihan tidak valid, karakter otomatis menjadi Knight.
    if (pilihanKelas < 1 || pilihanKelas > 2) {
        cout << "Pilihan tidak valid. Karakter diatur menjadi Knight.\n";
        pilihanKelas = 1;
    }

    int indeksKelas = pilihanKelas - 1;
    hpMaks = hpKelas[indeksKelas];
    hp = hpMaks;
    attack = attackKelas[indeksKelas];

    cout << "\nSelamat datang, " << namaPemain << "!\n";
    cout << "Kalahkan lima monster untuk menyelesaikan dungeon.\n";

    // Perulangan utama: pemain melewati lantai 1 sampai lantai 5.
    // Cooldown diletakkan di luar perulangan ini agar tidak reset saat naik lantai.
    for (int lantai = 0; lantai < JUMLAH_LANTAI && !gameOver; lantai++) {
        int hpMusuh = hpMonster[lantai];

        cout << "\n======================================\n";
        cout << "                LANTAI " << lantai + 1 << '\n';
        cout << "======================================\n";
        cout << "Monster: " << namaMonster[lantai] << '\n';

        // Perulangan pertarungan berhenti jika HP pemain atau monster habis.
        while (hp > 0 && hpMusuh > 0) {
            int aksi;
            bool powerDipakai = false;
            bool fireballDipakai = false;
            bool guardAktif = false;

            tampilkanStatus(namaPemain, hp, hpMaks, level, exp,
                            namaMonster[lantai], hpMusuh);

            cout << "\nPilih aksi:\n";
            cout << "1. Attack\n";
            cout << "2. Use Potion (" << potion << " tersisa)\n";
            cout << "3. Shop (Gold: " << gold << ")\n";

            cout << "4. Power Strike";
            if (level < 2) cout << " (Unlock Level 2)";
            else cout << " - Cooldown: " << cooldownPower << " giliran";
            cout << '\n';

            cout << "5. Fireball";
            if (level < 3) cout << " (Unlock Level 3)";
            else cout << " - Cooldown: " << cooldownFireball << " giliran";
            cout << '\n';

            cout << "6. Guard (kurangi 40% damage serangan berikutnya)\n";
            cout << "Pilih aksi: ";
            cin >> aksi;

            // Aksi 1: serangan biasa.
            if (aksi == 1) {
                int damage = hitungDamage(attack);
                hpMusuh -= damage;
                if (hpMusuh < 0) hpMusuh = 0;
                cout << "Kamu menyerang " << namaMonster[lantai]
                     << " sebesar " << damage << " damage.\n";
            }
            // Aksi 2: potion memulihkan 30 HP. Penggunaan gagal tidak menghabiskan giliran.
            else if (aksi == 2) {
                if (potion > 0 && hp < hpMaks) {
                    hp += 30;
                    if (hp > hpMaks) hp = hpMaks;
                    potion--;
                    cout << "Potion digunakan. HP: " << hp << "/" << hpMaks << '\n';
                } else {
                    cout << "Potion tidak dapat digunakan.\n";
                    continue;
                }
            }
            // Aksi 3: Shop tidak menghabiskan giliran dan tidak mengurangi cooldown.
            else if (aksi == 3) {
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
                } else if (pilihanToko != 4) {
                    cout << "Pilihan Shop tidak valid.\n";
                }
                continue;
            }
            // Aksi 4: Power Strike terbuka pada level 2 dengan cooldown 3 giliran.
            else if (aksi == 4) {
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
            }
            // Aksi 5: Fireball terbuka pada level 3 dengan cooldown 4 giliran.
            else if (aksi == 5) {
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
            }
            // Aksi 6: Guard mengurangi 40% damage dari serangan monster berikutnya.
            else if (aksi == 6) {
                guardAktif = true;
                cout << "Guard aktif! Damage serangan berikutnya berkurang 40%.\n";
            }
            // Input aksi di luar pilihan tidak menghabiskan giliran.
            else {
                cout << "Pilihan tidak valid.\n";
                continue;
            }

            // Monster membalas jika masih memiliki HP.
            if (hpMusuh > 0) {
                int damageMusuh = hitungDamage(attackMonster[lantai]);
                if (guardAktif) damageMusuh = damageMusuh * 60 / 100;
                if (damageMusuh < 1) damageMusuh = 1;

                hp -= damageMusuh;
                if (hp < 0) hp = 0;
                cout << namaMonster[lantai] << " menyerang sebesar "
                     << damageMusuh << " damage.\n";
            }

            // Cooldown berkurang setelah giliran valid selesai.
            // Skill yang baru dipakai tidak langsung mengurangi cooldown-nya sendiri.
            if (cooldownPower > 0 && !powerDipakai) cooldownPower--;
            if (cooldownFireball > 0 && !fireballDipakai) cooldownFireball--;
        }

        // Setelah pertarungan, tentukan apakah pemain kalah atau menang.
        if (hp <= 0) {
            gameOver = true;
            cout << "\nKamu dikalahkan oleh " << namaMonster[lantai] << ".\n";
        } else {
            cout << "\n" << namaMonster[lantai] << " berhasil dikalahkan!\n";
            exp += hadiahEXP[lantai];
            gold += hadiahGold[lantai];
            cout << "EXP +" << hadiahEXP[lantai]
                 << " | Gold +" << hadiahGold[lantai] << '\n';

            // Dengan hadiah EXP saat ini, setiap lantai maksimal memberi satu level.
            if (level < 5 && exp >= level * 50) {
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

    // Tampilkan ringkasan setelah pemain menang atau kalah.
    tampilkanHasil(namaPemain, namaKelas[indeksKelas], level,
                   hp, hpMaks, exp, gold, potion, gameOver);

    return 0;
}