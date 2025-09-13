#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;

// Fungsi untuk menghitung mean
double mean(const vector<int>& data) {
    double sum = 0;
    for (int val : data) sum += val;
    return sum / data.size();
}

// Fungsi untuk menghitung median
double median(vector<int> data) {
    sort(data.begin(), data.end());
    int n = data.size();
    if (n % 2 == 0)
        return (data[n/2 - 1] + data[n/2]) / 2.0;
    else
        return data[n/2];
}

// Fungsi untuk menghitung modus
vector<int> modus(const vector<int>& data) {
    map<int,int> freq;
    for (int val : data) freq[val]++;
    
    int max_freq = 0;
    for (auto &p : freq) {
        if (p.second > max_freq) max_freq = p.second;
    }
    
    vector<int> modes;
    for (auto &p : freq) {
        if (p.second == max_freq) modes.push_back(p.first);
    }
    return modes;
}

// Fungsi untuk menghitung kuartil
double kuartil(vector<int> data, double q) {
    sort(data.begin(), data.end());
    double pos = q * (data.size() + 1);
    int idx = (int)pos;
    double frac = pos - idx;
    
    if (idx <= 0) return data[0];
    if (idx >= data.size()) return data.back();
    
    return data[idx-1] + frac * (data[idx] - data[idx-1]);
}

int main() {
    int n;
    cout << "Masukkan jumlah data: ";
    cin >> n;
    
    vector<int> data(n);
    cout << "Masukkan data:\n";
    for (int i = 0; i < n; i++) cin >> data[i];

    int pilihan;
    do {
        cout << "\n=== MENU PERHITUNGAN STATISTIK ===\n";
        cout << "1. Hitung Mean\n";
        cout << "2. Hitung Median\n";
        cout << "3. Hitung Modus\n";
        cout << "4. Hitung Kuartil (Q1, Q2, Q3)\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        
        switch(pilihan) {
            case 1:
                cout << "Mean = " << mean(data) << endl;
                break;
            case 2:
                cout << "Median = " << median(data) << endl;
                break;
            case 3: {
                vector<int> modes = modus(data);
                cout << "Modus = ";
                for (int m : modes) cout << m << " ";
                cout << endl;
                break;
            }
            case 4:
                cout << "Q1 = " << kuartil(data, 0.25) << endl;
                cout << "Q2 (Median) = " << kuartil(data, 0.50) << endl;
                cout << "Q3 = " << kuartil(data, 0.75) << endl;
                break;
            case 0:
                cout << "Terima kasih, program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);
    
    return 0;
}

