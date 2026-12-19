# C++ Projects Collection

Kumpulan source code C++ untuk latihan dan proyek perkuliahan.

## Struktur

- `Dungeon-Quest/`: proyek game RPG terminal Dungeon Quest. Folder `archive/` menyimpan iterasi dan revisi sebelumnya; `final/` menyimpan versi akhir yang dipilih untuk dijadikan acuan.
- `Graph-Project/`: program analisis graph, termasuk input sisi, deteksi loop, dan pengolahan derajat simpul.
- `MADIS/`: proyek C++ kelompok untuk mata kuliah Matematika Diskret.
- `Math-Utilities/`: program pengecekan barisan.

## Kompilasi

Pastikan compiler GCC/G++ tersedia, kemudian jalankan dari folder proyek yang sesuai:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic nama_file.cpp -o program
```

Di Windows:

```powershell
.\program.exe
```

Di Linux/macOS:

```bash
./program
```

## Catatan arsip

- Semua source file yang dimasukkan telah diperiksa dengan pemeriksaan sintaks C++17.
- Sebagian file merupakan iterasi historis dari proyek yang sama; file-file tersebut dipertahankan untuk dokumentasi perkembangan.
- `Dungeon_Quest_244_Baris.cpp` dan `dungeon_quest_tanpa_max_hp.cpp` identik.
- `Project_Graph.cpp` dan `Project_Graph_Menu.cpp` identik.
