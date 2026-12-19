#include <iostream>
#include <string>
using namespace std;

string soal;

// PROSEDUR 1: ANALISIS DASAR GRAPH & LEMMA JABAT TANGAN
void LemaJabatTanggan() 
{
    int n, m;
    int graph[100][100] = {0};
    int derajat[100] = {0};

    cout << "=== ANALISIS DASAR GRAPH ===" << endl;
    cout << "Masukkan jumlah simpul: ";
    cin >> n;
    cout << "Masukkan jumlah sisi: ";
    cin >> m;
    bool simple = true;
    // Input sisi graph
    for (int i = 0; i < m; i++) {
        int a, b;
        cout << "Sisi ke-" << i + 1 << " (asal tujuan): ";
        cin >> a >> b;
        // Memeriksa loop
        if (a == b) {
            simple = false;
            derajat[a]++;
            derajat[a]++;
        }
        else {
            graph[a][b]++;
            graph[b][a]++;

            derajat[a]++;
            derajat[b]++;

            // Memeriksa sisi ganda
            if (graph[a][b] > 1) {
                simple = false;
            }
        }
    }
    cout << "\nSoal: " << soal << endl;

    // Menampilkan jenis graph
    cout << "jenis Graph: ";
    if (simple)
        cout << "Simple Graph";
    else
        cout << "Unsimple Graph";

    // Menampilkan derajat setiap simpul
    int total = 0;

    cout << "Derajat Setiap Simpul:" << endl;

    for (int i = 1; i <= n; i++) {
        cout << "Derajat simpul " << i
             << " = " << derajat[i] << endl;

        total += derajat[i];
    }

    // Validasi Lemma Jabat Tangan
    cout << "Total Derajat = " << total << endl;
    cout << "2 x Jumlah Sisi = " << 2 * m << endl;

    if (total == 2 * m) {
        cout << "Lemma Jabat Tangan: VALID";
    }
    else {
        cout << "Lemma Jabat Tangan: TIDAK VALID";
    }

    cout << endl;

}

// PROSEDUR 2: PENGECEKAN BARISAN DERAJAT
void PengecekanBarisanDerajat() {
    int n;
    int derajat[100] = {0};
    int total = 0;
    bool valid = true;

    cout << "== pengecekan barisan derajat ==" << endl;
    cout << "masukan jumlah simpul:";
    cin >> n;
     for (int i = 0; i < n; i++) {
        cout << "Masukan derajat simpul ke-" << i + 1 << ": ";
        cin >> derajat[i];
    
    }

    // Memeriksa nilai derajat
    for (int i = 0; i < n; i++) {
        if (derajat[i] < 0 || derajat[i] >= n) {
            valid = false;
        }
        total += derajat[i];

    }
    // Memeriksa jumlah derajat harus genap
    if (total % 2 != 0) {
       valid = false;
    }

    while (valid) {
        // Mengurutkan derajat terbesar ke terkecil
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                if (derajat[i] < derajat[j]) {
                    int temp = derajat[i];
                    derajat[i] = derajat[j];
                    derajat[j] = temp;
                }
            }
        }

        // Jika semua derajat nol
        if (derajat[0] == 0) {
            valid = true;
            break;
        }

        // Mengambil derajat terbesar
        int d = derajat[0];
        derajat[0] = 0;

        // Memeriksa apakah derajat mencukupi
        if (d > n - 1) {
            valid = false;
            break;
        }

        // Mengurangi derajat simpul berikutnya
        for (int i = 1; i <= d; i++) {
            derajat[i]--;

            if (derajat[i] < 0) {
                valid = false;
                break;
            }
        }
    }


    cout << "\nSoal: " << soal << endl;

    if (valid) {
        cout << "Barisan derajat valid" << endl;
        cout << "dapat membentuk graf sederhana" << endl;
    } else {
        cout << "Barisan derajat tidak valid" << endl;
        cout << "tidak dapat membentuk graf sederhana" << endl;
    }

}

// PROSEDUR 3: MATRIKS KETETANGGAAN & BERSISIAN
void cekKetetanggaanBersisian(){
    int n, e;
    int ketetanggaan[20][20] = {};
    int bersisian[20][190] = {};

    cout << "\n=== 3. MATRIKS KETETANGGAAN & BERSISIAN ===\n";
    cout << "Masukkan jumlah simpul (n): ";
    cin >> n;
    cout << "Masukkan jumlah sisi (e): ";
    cin >> e;

    if (n < 1 || n > 20 || e < 0 || e > n * (n - 1) / 2) {
        cout << "Jumlah simpul atau sisi tidak valid. Silakan masukkan nilai yang benar.\n";
        return;
    }

    //Masukkan sisi dan catat hubungan antar simpul
    for(int i = 0; i < e; i++){
        int u, v;
        cout << "Masukkan sisi ke-" << i + 1 << " (u v): ";
        cin >> u >> v;

        if (u < 0 || u >= n || v < 0 || v >= n || u == v || ketetanggaan[u][v] == 1){
            cout << "Input tidak valid. Silakan masukkan sisi yang benar.\n";
            return;
        }
            ketetanggaan[u][v] = 1;
            ketetanggaan[v][u] = 1;
            bersisian[u][i] = 1;
            bersisian[v][i] = 1;
        }

        cout << "\nSoal: " << soal << endl;

        //Tampilkan Matriks Ketetanggaan (Adjacency Matrix)
        cout << "\nMatriks Ketetanggaan:\n";

        for(int i = 0; i < n; i++){
            for (int j = 0; j < n; j++){
                cout << ketetanggaan[i][j] << "\t";
            }
            cout << endl;
        }

        //Tampilkan Matriks Bersisian (Incidence Matrix)
        cout << "\nMatriks Bersisian:\n";

        for (int i = 0; i < n; i++){
            for (int j = 0; j < e; j++){
                cout << bersisian[i][j] << "\t";
            }
            cout << endl;
        }
    }


// PROSEDUR 4: ADJACENCY LIST
void cekAdjacencyList(){
    int n, e;
    int graph[20][20] = {};
    int jumlahTetangga[20] = {};

    cout << "\n=== 4. ADJACENCY LIST ===\n";
    cout << "Masukkan jumlah simpul: ";
    cin >> n;
    cout << "Masukkan jumlah sisi: ";
    cin >> e;

    for(int i = 0; i < e; i++){
        int u, v;
        cout << "Masukkan sisi ke-" << i + 1 << " (u v): ";
        cin >> u >> v;

        graph[u][jumlahTetangga[u]] = v;
        jumlahTetangga[u]++;

        graph[v][jumlahTetangga[v]] = u;
        jumlahTetangga[v]++;
    }

    cout << "\nSoal: " << soal << endl;
    cout << "\nDaftar Ketetanggaan:\n";
    for(int i = 0; i < n; i++){
        cout << "Simpul " << i << " -> ";

        for(int j = 0; j < jumlahTetangga[i]; j++){
            cout << graph[i][j] << " ";
        }
        cout << endl;
    }
}

// PROSEDUR 5: BFS & DFS
void programBFSDFS() {
    int n, awal;
    int graph[20][20];
    int visited[20];
    int antrian[20];

    cout << "=== PROGRAM BFS DAN DFS ===" << endl;

    cout << "Masukkan jumlah simpul: ";
    cin >> n;

    cout << "\nMasukkan matriks ketetanggaan (" << n << " x " << n << "):" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> graph[i][j];
        }
    }

    cout << "\nMasukkan simpul awal (1-" << n << "): ";
    cin >> awal;
    awal--;

    // Algoritma BFS
    int depan = 0, belakang = 0;

    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    antrian[belakang++] = awal;
    visited[awal] = 1;

    cout << "\nSoal: " << soal << endl;
    cout << "\nHasil penelusuran BFS: ";

    while (depan < belakang) {
        int simpul = antrian[depan++];
        cout << simpul + 1 << " ";

        for (int i = 0; i < n; i++) {
            if (graph[simpul][i] == 1 && visited[i] == 0) {
                antrian[belakang++] = i;
                visited[i] = 1;
            }
        }
    }

    // Algoritma DFS
    int stack[20], posisi[20];
    int top = 0;

    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    stack[top] = awal;
    posisi[top] = 0;
    visited[awal] = 1;

    cout << "\nHasil penelusuran DFS: " << awal + 1 << " ";

    while (top >= 0) {
        int simpul = stack[top];
        int i = posisi[top];

        while (i < n && (graph[simpul][i] == 0 || visited[i] == 1)) {
            i++;
        }

        if (i < n) {
            posisi[top] = i + 1;

            stack[++top] = i;
            posisi[top] = 0;
            visited[i] = 1;

            cout << i + 1 << " ";
        } else {
            top--;
        }
    }

    cout << endl;
}

// PROSEDUR 6: TOPOLOGICAL SORT
void cekTopologicalSort(){
    int n, e;
    int graph[20][20] = {};
    int inDegree[20] = {};
    int queue[20] = {};
    int hasil[20];

    cout << "\n=== 6. TOPOLOGICAL SORT ===\n";
    cout << "Masukkan jumlah simpul: ";
    cin >> n;
    cout << "Masukkan jumlah sisi: ";
    cin >> e;

    // Memasukkan sisi berarah dari simpul u ke simpul v.
    for (int i = 0; i < e; i++) {
        int u, v;
        cout << "Sisi ke-" << i + 1 << " (u v): ";
        cin >> u >> v;

        graph[u][v] = 1;
        inDegree[v]++;
    }

    // Memasukkan semua simpul dengan indegree 0 ke dalam queue.
    int depan = 0, belakang = 0;
    for (int i = 0; i < n; i++) {
        if (inDegree[i] == 0) {
            queue[belakang++] = i;
        }
    }

    // Memproses simpul dan mengurangi indegree tetangganya.
    int jumlahHasil = 0;
    while (depan < belakang) {
        int sekarang = queue[depan++];
        hasil[jumlahHasil++] = sekarang;

        for (int i = 0; i < n; i++) {
            if (graph[sekarang][i] == 1) {
                inDegree[i]--;

                if (inDegree[i] == 0) {
                    queue[belakang++] = i;
                }
            }
        }
    }

    // Jika tidak semua simpul diproses, graph memiliki siklus.
    cout << "\nSoal: " << soal << endl;
    if (jumlahHasil != n) {
        cout << "Graph memiliki siklus!\n";
    } else {
        cout << "\nHasil Topological Sort: ";
        for (int i = 0; i < jumlahHasil; i++) {
            cout << hasil[i] << " ";
        }
        cout << endl;
    }
}

// PROSEDUR 7: ISOMORFISME GRAPH
void cekIsomorfismeGraph() {
    int n;
    int A[10][10] = {};
    int B[10][10] = {};
    int pemetaan[10];
    int digunakan[10] = {};
    bool isomorfis = true;

    cout << "\n=== 7. CEK ISOMORFISME GRAPH ===\n";
    cout << "Masukkan jumlah simpul (maksimal 10): ";
    cin >> n;

    // Input matriks ketetanggaan Graph A.
    cout << "\nMasukkan matriks Graph A (" << n << " x " << n << "):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> A[i][j];
        }
    }

    // Input matriks ketetanggaan Graph B.
    cout << "\nMasukkan matriks Graph B (" << n << " x " << n << "):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> B[i][j];
        }
    }

    // Input pasangan simpul Graph A ke Graph B.
    cout << "Masukkan pemetaan setiap simpul Graph A ke Graph B (0 sampai " << n - 1 << "):\n";
    for (int i = 0; i < n; i++) {
        cout << "Simpul " << i << " dipetakan ke: ";
        cin >> pemetaan[i];
    }

    // Memeriksa apakah setiap simpul Graph B digunakan satu kali.
    for (int i = 0; i < n; i++) {
        if (digunakan[pemetaan[i]] == 1) {
            isomorfis = false;
        } else {
            digunakan[pemetaan[i]] = 1;
        }
    }

    // Memeriksa apakah hubungan antarsimpul tetap sama.
    if (isomorfis) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (A[i][j] != B[pemetaan[i]][pemetaan[j]]) {
                    isomorfis = false;
                }
            }
        }
    }

    cout << "\nSoal: " << soal << endl;
    if (isomorfis) {
        cout << "Kedua graph ISOMORFIS berdasarkan pemetaan yang dimasukkan.\n";
    } else {
        cout << "Pemetaan yang dimasukkan TIDAK menghasilkan isomorfisme.\n";
    }
}

// PROSEDUR 8: GRAPH PLANAR & RUMUS EULER
void cekPlanarEuler() {
    int n, eCount;

    cout << "\n=== 8. GRAPH PLANAR & RUMUS EULER ===\n";
    cout << "Masukkan jumlah simpul: ";
    cin >> n;
    cout << "Masukkan jumlah sisi: ";
    cin >> eCount;

    int f = eCount - n + 2;

    cout << "\nSoal: " << soal << endl;
    cout << "Jumlah Simpul (n) = " << n << "\n";
    cout << "Jumlah Sisi (e) = " << eCount << "\n";
    cout << "Estimasi Jumlah Muka/Region (f = e - n + 2) = " << f << "\n";

    // Syarat e <= 3n-6 berlaku untuk graph planar sederhana dengan n >= 3.
    if (n >= 3 && eCount <= 3 * n - 6) {
        cout << "Batas e <= 3n-6 TERPENUHI (memenuhi syarat planar).\n";
    } else {
        cout << "Batas planar e <= 3n-6 TIDAK TERPENUHI atau tidak berlaku untuk n < 3.\n";
        if (n >= 3) {
            cout << "Graph sederhana tersebut bukan graph planar.\n";
        }
    }
}

// PROSEDUR 9: LINTASAN DAN SIRKUIT EULER
void cekEulerPathCircuit() {
    int n, e;
    int graph[20][20] = {};
    int derajat[20] = {};
    int visited[20] = {};
    int antrian[20];

    cout << "\n=== 9. SIRKUIT EULER ===\n";
    cout << "Masukkan jumlah simpul: ";
    cin >> n;
    cout << "Masukkan jumlah sisi: ";
    cin >> e;

    // Input sisi graph tak berarah dan hitung derajat setiap simpul.
    for (int i = 0; i < e; i++) {
        int u, v;
        cout << "Sisi ke-" << i + 1 << " (u v): ";
        cin >> u >> v;

        graph[u][v] = 1;
        graph[v][u] = 1;
        derajat[u]++;
        derajat[v]++;
    }

    // Menentukan simpul awal yang memiliki sisi.
    int awal = 0;
    while (awal < n && derajat[awal] == 0) {
        awal++;
    }

    cout << "\nSoal: " << soal << endl;
    if (awal == n) {
        cout << "Graph tidak memiliki sisi, sehingga tidak memiliki sirkuit Euler.\n";
        return;
    }

    // Memeriksa keterhubungan menggunakan BFS.
    int depan = 0, belakang = 0;
    antrian[belakang++] = awal;
    visited[awal] = 1;

    while (depan < belakang) {
        int simpul = antrian[depan++];

        for (int i = 0; i < n; i++) {
            if (graph[simpul][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                antrian[belakang++] = i;
            }
        }
    }

    // Memastikan semua simpul yang memiliki sisi dapat dicapai.
    bool terhubung = true;
    for (int i = 0; i < n; i++) {
        if (derajat[i] > 0 && visited[i] == 0) {
            terhubung = false;
        }
    }

    // Menghitung simpul yang memiliki derajat ganjil.
    int jumlahGanjil = 0;
    for (int i = 0; i < n; i++) {
        if (derajat[i] % 2 != 0) {
            jumlahGanjil++;
        }
    }

    // Sirkuit Euler ada jika graph terhubung dan semua derajatnya genap.
    if (terhubung && jumlahGanjil == 0) {
        cout << "Graph memiliki SIRKUIT EULER.\n";
    } else {
        cout << "Graph tidak memiliki SIRKUIT EULER.\n";
    }
}

// PROSEDUR 10: SIRKUIT HAMILTON
void cekHamiltonPathCircuit() {
    int n;
    int graph[20][20] = {};
    int urutan[20];
    int visited[20] = {};
    bool hamilton = true;

    cout << "\n=== 10. SIRKUIT HAMILTON ===\n";
    cout << "Masukkan jumlah simpul: ";
    cin >> n;

    // Sirkuit Hamilton pada graph sederhana memerlukan minimal tiga simpul.
    if (n < 3) {
        hamilton = false;
    }

    // Input matriks ketetanggaan graph tak berarah.
    cout << "Masukkan matriks ketetanggaan (" << n << " x " << n << "):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> graph[i][j];
        }
    }

    // Input urutan simpul yang akan diperiksa sebagai sirkuit Hamilton.
    cout << "Masukkan urutan " << n << " simpul (0 sampai " << n - 1 << "):\n";
    for (int i = 0; i < n; i++) {
        cin >> urutan[i];
    }

    // Memeriksa agar setiap simpul hanya dikunjungi satu kali.
    for (int i = 0; i < n; i++) {
        if (visited[urutan[i]] == 1) {
            hamilton = false;
        } else {
            visited[urutan[i]] = 1;
        }
    }

    // Memeriksa hubungan setiap simpul dengan simpul berikutnya.
    if (hamilton) {
        for (int i = 0; i < n - 1; i++) {
            if (graph[urutan[i]][urutan[i + 1]] == 0) {
                hamilton = false;
            }
        }
    }

    // Memeriksa apakah simpul terakhir terhubung kembali ke simpul pertama.
    if (hamilton && graph[urutan[n - 1]][urutan[0]] == 0) {
        hamilton = false;
    }

    cout << "\nSoal: " << soal << endl;
    if (hamilton) {
        cout << "Urutan tersebut membentuk SIRKUIT HAMILTON.\n";
    } else {
        cout << "Urutan tersebut BUKAN SIRKUIT HAMILTON.\n";
    }
}


int main() {
    // MENU UTAMA
    int pilihan;
    do {
        cout<<"masukan soal: ";
        getline(cin,soal);
        cout<<"\n";
        
        cout << "\n==============================================\n";
        cout << "       PROJECT ANALISIS GRAPH - KELOMPOK 1\n";
        cout << "==============================================\n";
        cout << "1. Analisis Dasar Graph & Lemma Jabat Tangan\n";
        cout << "2. Pengecekan Barisan Derajat\n";
        cout << "3. Matriks Ketetanggaan & Bersisian\n";
        cout << "4. Adjacency List\n";
        cout << "5. BFS dan DFS\n";
        cout << "6. Topological Sort\n";
        cout << "7. Isomorfisme Graph\n";
        cout << "8. Graph Planar & Rumus Euler\n";
        cout << "9. Lintasan dan Sirkuit Euler\n";
        cout << "10. Lintasan dan Sirkuit Hamilton\n";
        cout << "0. Keluar\n";
        cout << "Pilih prosedur: ";
        cin >> pilihan;
        cout << "\nSoal: " << soal << endl;

        switch (pilihan) {
            case 1:
                LemaJabatTanggan();
                break;
            case 2:
                PengecekanBarisanDerajat();
                break;
            case 3:
                cekKetetanggaanBersisian();
                break;
            case 4:
                cekAdjacencyList();
                break;
            case 5:
                programBFSDFS();
                break;
            case 6:
                cekTopologicalSort();
                break;
            case 7:
                cekIsomorfismeGraph();
                break;
            case 8:
                cekPlanarEuler();
                break;
            case 9:
                cekEulerPathCircuit();
                break;
            case 10:
                cekHamiltonPathCircuit();
                break;
            case 0:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak tersedia.\n";
        }
        cin.ignore(10000, '\n');
    } while (pilihan != 0);
    return 0;
}