
#include <iostream>

using namespace std;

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


    if (valid) {
        cout << "Barisan derajat valid" << endl;
        cout << "dapat membentuk graf sederhana" << endl;
    } else {
        cout << "Barisan derajat tidak valid" << endl;
        cout << "tidak dapat membentuk graf sederhana" << endl;
    }

}
int main() {
    PengecekanBarisanDerajat();
}