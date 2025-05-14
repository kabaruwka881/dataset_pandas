#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <chrono>
#include <algorithm>

using namespace std;

#define ASIZE 256

struct fio_t {
    string fio;
};

struct address_t {
    string address;
};

struct passport_t {
    string passport;
};

struct data_info {
    fio_t fio;
    address_t address;
    passport_t passport;
    int count_fio = 1;
    int count_addr = 1;
    int count_passport = 1;
};

class Raita {
    int* shift_table;
    string pattern;
    int pattern_size;

    bool equals(const char* str, int fromIndex) const {
        for (int i = 0; i < pattern_size; ++i)
            if (str[fromIndex + i] != pattern[i])
                return false;
        return true;
    }

public:
    Raita(const string& pat) : pattern(pat), pattern_size(pat.length()) {
        shift_table = new int[ASIZE];
        for (int i = 0; i < ASIZE; ++i)
            shift_table[i] = pattern_size;
        for (int i = 0; i < pattern_size - 1; ++i)
            shift_table[(unsigned char)pattern[i]] = pattern_size - i - 1;
    }

    int search(const char* str) const {
        if (pattern == "-1" || pattern.empty() || str == nullptr)
            return 0;

        int str_size = strlen(str);
        if (pattern_size == 1) {
            return count(str, str + str_size, pattern[0]);
        }

        int count = 0;
        char first = pattern[0];
        char middle = pattern[pattern_size / 2];
        char end = pattern[pattern_size - 1];
        int j = 0;

        while (j <= str_size - pattern_size) {
            char last = str[j + pattern_size - 1];
            if (last == end && middle == str[j + pattern_size / 2] && first == str[j]) {
                if (equals(str, j)) {
                    count++;
                }
            }
            j += shift_table[(unsigned char)last];
        }

        return count;
    }

    ~Raita() {
        delete[] shift_table;
    }
};

class Colussi {
    int* h;
    int* next;
    int* shift;
    string pattern;
    int m;
    int nd;

    int preprocess() {
        int* hmax = new int[m + 1];
        int* kmin = new int[m];
        int* rmin = new int[m];
        int* nhd0 = new int[m];

        int i = 1, k = 1;
        while (k <= m) {
            while (i < m && pattern[i] == pattern[i - k]) i++;
            hmax[k] = i;
            int q = k + 1;
            while (q - k >= 0 && hmax[q - k] + k < i) {
                hmax[q] = hmax[q - k] + k;
                q++;
            }
            k = q;
            if (k == i + 1) i = k;
        }

        fill(kmin, kmin + m, 0);
        for (i = m; i >= 1; --i)
            if (hmax[i] < m)
                kmin[hmax[i]] = i;

        int r = 0;
        for (i = m - 1; i >= 0; --i) {
            if (hmax[i + 1] == m)
                r = i + 1;
            rmin[i] = kmin[i] == 0 ? r : 0;
        }

        int s = -1;
        r = m;
        for (i = 0; i < m; ++i) {
            if (kmin[i] == 0)
                h[--r] = i;
            else
                h[++s] = i;
        }
        int nd = s;

        for (i = 0; i <= nd; ++i)
            shift[i] = kmin[h[i]];
        for (i = nd + 1; i < m; ++i)
            shift[i] = rmin[h[i]];
        shift[m] = rmin[0];

        s = 0;
        for (i = 0; i < m; ++i) {
            nhd0[i] = s;
            if (kmin[i] > 0)
                ++s;
        }

        for (i = 0; i <= nd; ++i)
            next[i] = nhd0[h[i] - kmin[h[i]]];
        for (i = nd + 1; i < m; ++i)
            next[i] = nhd0[m - rmin[h[i]]];
        next[m] = nhd0[m - rmin[h[m - 1]]];

        delete[] hmax;
        delete[] kmin;
        delete[] rmin;
        delete[] nhd0;

        return nd;
    }

public:
    Colussi(const string& pat) : pattern(pat), m(pat.length()) {
        h = new int[m];
        next = new int[m + 1];
        shift = new int[m + 1];
        nd = preprocess();
    }

    int search(const char* str) const {
        if (pattern == "-1")
            return 0;

        int n = strlen(str);
        int i = 0, j = 0, last = -1, count = 0;

        while (j <= n - m) {
            while (i < m && last < j + h[i] && pattern[h[i]] == str[j + h[i]])
                ++i;

            if (i >= m || last >= j + h[i])
                ++count, i = m;

            if (i > nd)
                last = j + m - 1;

            j += shift[i];
            i = next[i];
        }

        return count;
    }

    ~Colussi() {
        delete[] h;
        delete[] next;
        delete[] shift;
    }
};

data_info get_pattern() {
    data_info info;
    cout << "If you don't wanna enter some pattern, type '-1'" << endl;

    cout << "Enter the pattern fio for searching: ";
    cin >> info.fio.fio;
    if (info.fio.fio == "-1") info.count_fio = 0;
    else {
        cout << "Enter the number of matches: ";
        cin >> info.count_fio;
    }

    cout << "Enter the pattern address for searching: ";
    cin >> info.address.address;
    if (info.address.address == "-1") info.count_addr = 0;
    else {
        cout << "Enter the number of matches: ";
        cin >> info.count_addr;
    }

    cout << "Enter the pattern passport for searching: ";
    cin >> info.passport.passport;
    if (info.passport.passport == "-1") info.count_passport = 0;
    else {
        cout << "Enter the number of matches: ";
        cin >> info.count_passport;
    }

    return info;
}
void process_by_field(ifstream& in_file, ofstream& out_file, int lines, const data_info& pattern, Raita& raitaFio, Raita& raitaAddr, Raita& raitaPass,
                      Colussi& colFio, Colussi& colAddr, Colussi& colPass, bool isFlag) {
    string this_line;
    int i = 0;
    data_info info;

    while (getline(in_file, this_line) && i != lines) {
        istringstream ss(this_line); string word;
        ss >> info.fio.fio;
        for (int j = 0; j < 2; ++j) {
            ss >> word;
            info.fio.fio += " " + word;
        }
        ss >> info.address.address;
        string passport1, passport2;
        ss >> passport1 >> passport2;
        info.passport.passport = passport1 + " " + passport2;

        if (!isFlag) {
            if (raitaFio.search(info.fio.fio.c_str()) == pattern.count_fio &&
                raitaAddr.search(info.address.address.c_str()) == pattern.count_addr &&
                raitaPass.search(info.passport.passport.c_str()) == pattern.count_passport) {
                out_file << this_line << "\n";
            }
        } else {
            if (colFio.search(info.fio.fio.c_str()) == pattern.count_fio &&
                colAddr.search(info.address.address.c_str()) == pattern.count_addr &&
                colPass.search(info.passport.passport.c_str()) == pattern.count_passport) {
                out_file << this_line << "\n";
            }
        }

        i++;
    }
}

int main() {
    int lines;
    ifstream in_file("input.txt");
    ofstream colossi_file("output_colussi.txt"), raita_file("output_raita.txt");
    string this_line;
    data_info info;

    cout << "Enter the number of lines in the file: ";
    cin >> lines;

    info = get_pattern();

    Raita raitaFio(info.fio.fio);
    Raita raitaAddr(info.address.address);
    Raita raitaPass(info.passport.passport);

    Colussi colFio(info.fio.fio);
    Colussi colAddr(info.address.address);
    Colussi colPass(info.passport.passport);

    auto start = chrono::high_resolution_clock::now();
    process_by_field(in_file, raita_file, lines, info, raitaFio, raitaAddr, raitaPass, colFio, colAddr, colPass, false);
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    cout << "RAITA time: " << duration << " ms." << endl;
    raita_file << "Total searching time: " << duration << " ms.";

    in_file.clear();
    in_file.seekg(0, ios::beg);

    start = chrono::high_resolution_clock::now();
    process_by_field(in_file, colossi_file, lines, info, raitaFio, raitaAddr, raitaPass, colFio, colAddr, colPass, true);
    end = chrono::high_resolution_clock::now();
    duration = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    cout << "COLUSSI time: " << duration << " ms." << endl;
    colossi_file << "Total searching time: " << duration << " ms.";

    raita_file.close();
    colossi_file.close();
    in_file.close();

    return 0;
}