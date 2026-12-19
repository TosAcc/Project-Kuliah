#include <iostream>
#include <string>
using namespace std;

// Fungsi untuk menentukan damage serangan.
int hitungDamage(int attack) {
    return attack;
}

// Prosedur untuk menampilkan status pemain dan monster.
void tampilkanStatus(string namaPemain, int hp, int hpMaks, int attack,
                     int level, int gold, int potion,
                     string namaMonster, int hpMusuh) {
    cout << "\n" << namaPemain << " | HP: " << hp << "/" << hpMaks
         << " | ATK: " << attack << " | Level: " << level << '\n';
    cout << "Gold: " << gold << " | Potion: " << potion << '\n';
    cout << namaMonster << " | HP: " << hpMusuh << '\n';
}

int main() {
    const int JUMLAH_LANTAI = 5;

    // Data karakter: 0 = Knight, 1 = Mage.
    string namaKelas[2] = {"Knight", "Mage"};
    int hpKelas[2] = {160, 110};
    int attackKelas[2] = {28, 40};

    // Data monster sesuai urutan lantai.
    string namaMonster[JUMLAH_LANTAI] = {
        "Goblin", "Skeleton", "Orc", "Dark Knight", "Dungeon Lord"
    };
    int hpMonster[JUMLAH_LANTAI] = {50, 70, 90, 120, 280};
    int attackMonster[JUMLAH_LANTAI] = {10, 15, 20, 25, 28};
    int hadiahGold[JUMLAH_LANTAI] = {20, 30, 40, 50, 100};

    // Data awal pemain.
    string namaPemain;
    int pilihanKelas;
    int hp, hpMaks, attack;
    int level = 1, gold = 0, potion = 2;
    int cooldownPower = 0, cooldownFireball = 0;

    cout << "================================\n";
    cout << "          DUNGEON QUEST\n";
    cout << "================================\n";
    cout << "Nama pemain: ";
    cin >> namaPemain;

    cout << "\nPilih karakter:\n";
    cout << "1. Knight | HP: 160 | Attack: 28\n";
    cout << "2. Mage   | HP: 110 | Attack: 40\n";
    cout << "Pilihan: ";
    cin >> pilihanKelas;

    // Pilihan tidak valid akan menggunakan Knight.
    if (pilihanKelas < 1 || pilihanKelas > 2) {
        pilihanKelas = 1;
    }

    int indeksKelas = pilihanKelas - 1;
    hpMaks = hpKelas[indeksKelas];
    hp = hpMaks;
    attack = attackKelas[indeksKelas];

    // Perulangan lima lantai dungeon.
    for (int lantai = 0; lantai < JUMLAH_LANTAI && hp > 0; lantai++) {
        int hpMusuh = hpMonster[lantai];

        // Setiap lantai baru menaikkan level dan atribut pemain.
        if (lantai > 0) {
            level++;
            hpMaks += 20;
            hp += 20;
            attack += 5;
            cout << "\nLevel naik menjadi " << level << ".\n";
        }

        cout << "\n========== LANTAI " << lantai + 1 << " ==========\n";
        cout << "Monster: " << namaMonster[lantai] << '\n';

        // Pertarungan berlangsung sampai HP salah satu pihak habis.
        while (hp > 0 && hpMusuh > 0) {
            int aksi;
            bool powerDipakai = false;
            bool fireballDipakai = false;
            bool guardAktif = false;

            tampilkanStatus(namaPemain, hp, hpMaks, attack, level,
                            gold, potion, namaMonster[lantai], hpMusuh);

            cout << "\nPilih aksi:\n";
            cout << "1. Attack\n";
            cout << "2. Use Potion\n";
            cout << "3. Shop\n";

            cout << "4. Power Strike";
            if (level < 2) cout << " (Unlock Level 2)";
            else cout << " (Cooldown: " << cooldownPower << ")";
            cout << '\n';

            cout << "5. Fireball";
            if (level < 3) cout << " (Unlock Level 3)";
            else cout << " (Cooldown: " << cooldownFireball << ")";
            cout << '\n';

            cout << "6. Guard (kurangi 40% damage berikutnya)\n";
            cout << "Pilihan: ";
            cin >> aksi;

            // 1. Serangan biasa.
            if (aksi == 1) {
                int damage = hitungDamage(attack);
                hpMusuh -= damage;
                if (hpMusuh < 0) hpMusuh = 0;
                cout << "Damage: " << damage << '\n';
            }
            // 2. Potion memulihkan 40 HP.
            else if (aksi == 2) {
                if (potion > 0 && hp < hpMaks) {
                    hp += 40;
                    if (hp > hpMaks) hp = hpMaks;
                    potion--;
                    cout << "Potion digunakan.\n";
                } else {
                    cout << "Potion tidak dapat digunakan.\n";
                    continue;
                }
            }
            // 3. Shop tidak menghabiskan giliran.
            else if (aksi == 3) {
                int pilihanToko;

                cout << "\n========== SHOP ==========\n";
                cout << "1. Potion (+1) - 20 Gold\n";
                cout << "2. Weapon I (+5 Attack) - 50 Gold\n";
                cout << "3. Weapon II (+10 Attack) - 75 Gold\n";
                cout << "4. Kembali\n";
                cout << "Pilihan: ";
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
                    cout << "Pilihan tidak valid.\n";
                }
                continue;
            }
            // 4. Power Strike terbuka pada level 2, cooldown 3 giliran.
            else if (aksi == 4) {
                if (level < 2) {
                    cout << "Skill terbuka pada level 2.\n";
                    continue;
                }
                if (cooldownPower > 0) {
                    cout << "Power Strike belum siap.\n";
                    continue;
                }

                int damage = hitungDamage(attack * 2);
                hpMusuh -= damage;
                if (hpMusuh < 0) hpMusuh = 0;
                cooldownPower = 3;
                powerDipakai = true;
                cout << "Power Strike! Damage: " << damage << '\n';
            }
            // 5. Fireball terbuka pada level 3, cooldown 4 giliran.
            else if (aksi == 5) {
                if (level < 3) {
                    cout << "Skill terbuka pada level 3.\n";
                    continue;
                }
                if (cooldownFireball > 0) {
                    cout << "Fireball belum siap.\n";
                    continue;
                }

                int damage = hitungDamage(attack * 2 + 10);
                hpMusuh -= damage;
                if (hpMusuh < 0) hpMusuh = 0;
                cooldownFireball = 4;
                fireballDipakai = true;
                cout << "Fireball! Damage: " << damage << '\n';
            }
            // 6. Guard mengurangi 40% damage serangan monster berikutnya.
            else if (aksi == 6) {
                guardAktif = true;
                cout << "Guard aktif.\n";
            }
            // Pilihan tidak valid tidak menghabiskan giliran.
            else {
                cout << "Pilihan tidak valid.\n";
                continue;
            }

            // Monster menyerang jika masih memiliki HP.
            if (hpMusuh > 0) {
                int damageMusuh = hitungDamage(attackMonster[lantai]);

                if (guardAktif) {
                    damageMusuh = damageMusuh * 60 / 100;
                }
                if (damageMusuh < 1) damageMusuh = 1;

                hp -= damageMusuh;
                if (hp < 0) hp = 0;
                cout << "Serangan monster: " << damageMusuh << " damage.\n";
            }

            // Cooldown berkurang setelah giliran valid selesai.
            if (cooldownPower > 0 && !powerDipakai) cooldownPower--;
            if (cooldownFireball > 0 && !fireballDipakai) cooldownFireball--;
        }

        // Hadiah gold diberikan jika monster berhasil dikalahkan.
        if (hp > 0) {
            gold += hadiahGold[lantai];
            cout << namaMonster[lantai] << " dikalahkan.\n";
        }
    }

    // Menampilkan hasil akhir permainan.
    cout << "\n================================\n";
    if (hp <= 0) {
        cout << "             GAME OVER\n";
    } else {
        cout << "              YOU WIN!\n";
    }
    cout << "================================\n";
    cout << "Nama     : " << namaPemain << '\n';
    cout << "Karakter : " << namaKelas[indeksKelas] << '\n';
    cout << "Level    : " << level << '\n';
    cout << "HP       : " << hp << "/" << hpMaks << '\n';
    cout << "Attack   : " << attack << '\n';
    cout << "Gold     : " << gold << '\n';
    cout << "Potion   : " << potion << '\n';

    return 0;
}