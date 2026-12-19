#include <iostream>
#include <string>
using namespace std;

// PROSEDUR: menampilkan judul permainan.
void tampilkanJudul() {
    cout << "======================================\n";
    cout << "             DUNGEON QUEST\n";
    cout << "          THE FIVE FLOORS\n";
    cout << "======================================\n\n";
}

// PROSEDUR: menampilkan pilihan karakter.
void tampilkanKarakter(string namaKelas[], int hpKelas[],
                       int attackKelas[], int defenseKelas[]) {
    cout << "Pilih karakter:\n";
    for (int i = 0; i < 3; i++) {
        cout << i + 1 << ". " << namaKelas[i]
             << " | HP: " << hpKelas[i]
             << " | Attack: " << attackKelas[i]
             << " | Defense: " << defenseKelas[i] << '\n';
    }
}

// FUNGSI: menghitung damage dan mengembalikan nilainya.
int hitungDamage(int attack, int defense) {
    int damage = attack - defense;
    if (damage < 1) {
        damage = 1;
    }
    return damage;
}

// PROSEDUR: menampilkan status pemain dan monster.
void tampilkanStatus(string namaPemain, int hp, int hpMaks,
                     int level, int exp, string namaMonster, int hpMusuh) {
    cout << "\n" << namaPemain << " | HP: " << hp << "/" << hpMaks
         << " | Level: " << level << " | EXP: " << exp << '\n';
    cout << namaMonster << " | HP: " << hpMusuh << '\n';
}

// PROSEDUR: menampilkan hasil akhir permainan.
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

    // Data karakter disimpan dalam array.
    string namaKelas[3] = {"Warrior", "Archer", "Mage"};
    int hpKelas[3] = {150, 120, 100};
    int attackKelas[3] = {30, 38, 45};
    int defenseKelas[3] = {12, 7, 4};

    // Data monster untuk setiap lantai.
    string namaMonster[JUMLAH_LANTAI] = {
        "Goblin", "Skeleton", "Orc", "Dark Knight", "Dungeon Lord"
    };
    int hpMonster[JUMLAH_LANTAI] = {50, 70, 90, 120, 180};
    int attackMonster[JUMLAH_LANTAI] = {10, 15, 20, 25, 28};
    int defenseMonster[JUMLAH_LANTAI] = {2, 4, 7, 10, 14};
    int hadiahEXP[JUMLAH_LANTAI] = {50, 70, 90, 110, 150};
    int hadiahGold[JUMLAH_LANTAI] = {20, 30, 40, 50, 100};

    string namaPemain;
    int pilihanKelas;
    int hp, hpMaks, attack, defense;
    int level = 1, exp = 0, gold = 0, potion = 2;
    bool gameOver = false;

    tampilkanJudul();

    cout << "Masukkan nama pemain (tanpa spasi): ";
    cin >> namaPemain;

    tampilkanKarakter(namaKelas, hpKelas, attackKelas, defenseKelas);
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
    cout << "Kalahkan lima monster untuk menyelesaikan dungeon.\n";
    cout << "Skill terbuka saat karakter mencapai level tertentu.\n";

    // Perulangan untuk menjelajahi lima lantai.
    for (int lantai = 0; lantai < JUMLAH_LANTAI && !gameOver; lantai++) {
        int hpMusuh = hpMonster[lantai];
        int cooldownPower = 0;
        int cooldownFireball = 0;

        cout << "\n======================================\n";
        cout << "                LANTAI " << lantai + 1 << '\n';
        cout << "======================================\n";
        cout << "Monster: " << namaMonster[lantai] << '\n';

        // Perulangan berlangsung sampai pemain atau monster kalah.
        while (hp > 0 && hpMusuh > 0) {
            int aksi;
            bool bertahan = false;
            bool powerDipakai = false;
            bool fireballDipakai = false;

            tampilkanStatus(namaPemain, hp, hpMaks, level, exp,
                            namaMonster[lantai], hpMusuh);

            cout << "\nPilih aksi:\n";
            cout << "1. Attack\n";
            cout << "2. Use Potion (" << potion << " tersisa)\n";
            cout << "3. Defend\n";

            if (level >= 2) {
                cout << "4. Power Strike (Cooldown: " << cooldownPower
                     << " giliran)\n";
            } else {
                cout << "4. Power Strike (Unlock Level 2)\n";
            }

            if (level >= 3) {
                cout << "5. Fireball (Cooldown: " << cooldownFireball
                     << " giliran)\n";
            } else {
                cout << "5. Fireball (Unlock Level 3)\n";
            }

            cout << "Pilih aksi: ";
            cin >> aksi;

            if (aksi == 1) {
                int damage = hitungDamage(attack, defenseMonster[lantai]);
                hpMusuh -= damage;
                if (hpMusuh < 0) hpMusuh = 0;

                cout << "Kamu menyerang " << namaMonster[lantai]
                     << " sebesar " << damage << " damage.\n";
            } else if (aksi == 2) {
                if (potion > 0 && hp < hpMaks) {
                    hp += 30;
                    if (hp > hpMaks) hp = hpMaks;
                    potion--;
                    cout << "Potion digunakan. HP sekarang: "
                         << hp << "/" << hpMaks << '\n';
                } else {
                    cout << "Potion tidak dapat digunakan.\n";
                    continue;
                }
            } else if (aksi == 3) {
                bertahan = true;
                cout << "Kamu bersiap menahan serangan monster.\n";
            } else if (aksi == 4) {
                if (level < 2) {
                    cout << "Power Strike terbuka pada Level 2.\n";
                    continue;
                } else if (cooldownPower > 0) {
                    cout << "Power Strike belum siap. Tunggu "
                         << cooldownPower << " giliran lagi.\n";
                    continue;
                } else {
                    int damage = hitungDamage(attack * 2,
                                              defenseMonster[lantai]);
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
                    cout << "Fireball belum siap. Tunggu "
                         << cooldownFireball << " giliran lagi.\n";
                    continue;
                } else {
                    int damage = hitungDamage(attack * 2 + 10,
                                              defenseMonster[lantai] / 2);
                    hpMusuh -= damage;
                    if (hpMusuh < 0) hpMusuh = 0;
                    cooldownFireball = 4;
                    fireballDipakai = true;
                    cout << "FIREBALL! Damage: " << damage << '\n';
                }
            } else {
                cout << "Pilihan tidak valid. Coba lagi.\n";
                continue;
            }

            // Monster menyerang jika masih memiliki HP.
            if (hpMusuh > 0) {
                int damageMusuh = hitungDamage(attackMonster[lantai], defense);

                if (bertahan) {
                    damageMusuh = damageMusuh / 2;
                    if (damageMusuh < 1) damageMusuh = 1;
                }

                hp -= damageMusuh;
                if (hp < 0) hp = 0;

                cout << namaMonster[lantai] << " menyerang sebesar "
                     << damageMusuh << " damage.\n";
                cout << "HP kamu tersisa: " << hp << '\n';
            }

            // Cooldown berkurang setelah giliran berikutnya selesai.
            // Skill yang baru dipakai tidak langsung mengurangi cooldown-nya.
            if (cooldownPower > 0 && !powerDipakai) {
                cooldownPower--;
            }
            if (cooldownFireball > 0 && !fireballDipakai) {
                cooldownFireball--;
            }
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

            // Pemain naik level jika EXP sudah memenuhi syarat.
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

                if (level == 2) {
                    cout << "SKILL UNLOCKED: Power Strike!\n";
                } else if (level == 3) {
                    cout << "SKILL UNLOCKED: Fireball!\n";
                }
            }

            cout << "Status: HP " << hp << "/" << hpMaks
                 << " | Level " << level
                 << " | Gold " << gold
                 << " | Potion " << potion << '\n';

            // Shop tersedia setelah lantai 1 sampai 4.
            if (lantai < JUMLAH_LANTAI - 1) {
                int pilihanToko;
                cout << "\n========== DUNGEON SHOP ==========\n";

                while (true) {
                    cout << "Gold: " << gold << '\n';
                    cout << "1. Buy Potion (+1) - 20 Gold\n";
                    cout << "2. Upgrade Weapon (+5 Attack) - 50 Gold\n";
                    cout << "3. Upgrade Armor (+2 Defense) - 50 Gold\n";
                    cout << "4. Leave Shop\n";
                    cout << "Pilih: ";
                    cin >> pilihanToko;

                    if (pilihanToko == 1) {
                        if (gold >= 20) {
                            gold -= 20;
                            potion++;
                            cout << "Berhasil membeli 1 Potion.\n";
                        } else {
                            cout << "Gold tidak cukup.\n";
                        }
                    } else if (pilihanToko == 2) {
                        if (gold >= 50) {
                            gold -= 50;
                            attack += 5;
                            cout << "Senjata di-upgrade! Attack +5.\n";
                        } else {
                            cout << "Gold tidak cukup.\n";
                        }
                    } else if (pilihanToko == 3) {
                        if (gold >= 50) {
                            gold -= 50;
                            defense += 2;
                            cout << "Armor di-upgrade! Defense +2.\n";
                        } else {
                            cout << "Gold tidak cukup.\n";
                        }
                    } else if (pilihanToko == 4) {
                        cout << "Kamu meninggalkan shop.\n";
                        break;
                    } else {
                        cout << "Pilihan toko tidak valid.\n";
                    }
                }
            }
        }
    }

    tampilkanHasil(namaPemain, namaKelas[pilihanKelas], level,
                   hp, hpMaks, exp, gold, potion, gameOver);

    return 0;
}