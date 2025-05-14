#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>

using namespace std;

const int ASIZE = 256;

struct fio_info {
    string fio;
};

struct address_info {
    string address;
};
struct passport_info {
    string passport;
};

struct data_info {
    fio_info fio;
    address_info address;
    passport_info passport;

    int count_fio;
    int count_addr;
    int count_passport;
};

static int PreColussi(const char* pattern, int* h, int* next, int* shift) {
    int m = strlen(pattern);

    int* hmax = new int[m + 1];
    int* kmin = new int[m];
    int* rmin = new int[m];
    int* nhd0 = new int[m];


    // buildHmax
    int i = 1, k = 1;
    while (k <= m) {
        while (i < m && pattern[i] == pattern[i - k])
            i++;
        hmax[k] = i;
        int q = k + 1;
        while (q - k >= 0 && hmax[q - k] + k < i) {
            hmax[q] = hmax[q - k] + k;
            q++;
        }
        k = q;
        if (k == i + 1)
            i = k;
    }

    // buildKmin
    for (i = 0; i < m; ++i)
        kmin[i] = 0;
    for (i = m; i >= 1; --i)
        if (hmax[i] < m)
            kmin[hmax[i]] = i;

    // buildRmin
    int r = 0;
    for (i = m - 1; i >= 0; --i) {
        if (hmax[i + 1] == m)
            r = i + 1;
        if (kmin[i] == 0)
            rmin[i] = r;
        else
            rmin[i] = 0;
    }

    // build h
    int s = -1;
    r = m;
    for (i = 0; i < m; ++i) {
        if (kmin[i] == 0)
            h[--r] = i;
        else
            h[++s] = i;
    }
    int nd = s;

    // build shift
    for (i = 0; i <= nd; ++i)
        shift[i] = kmin[h[i]];
    for (i = nd + 1; i < m; ++i)
        shift[i] = rmin[h[i]];
    shift[m] = rmin[0];

    // build nhd0
    s = 0;
    for (i = 0; i < m; ++i) {
        nhd0[i] = s;
        if (kmin[i] > 0)
            ++s;
    }

    // build next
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



int COLUSSI(const char* str, const char* pattern, int nd, int* h, int* next, int* shift) {
    if (string(pattern) == "-1")
        return 0;

    int n = strlen(str);
    int m = strlen(pattern);
    //int* h = new int[m];
    //int* next = new int[m + 1];
    //int* shift = new int[m + 1];

    // int nd = PreColussi(pattern, h, next, shift);

    int i = 0, j = 0, last = -1, count = 0;

    while (j <= n - m) {
        while (i < m && last < j + h[i] && pattern[h[i]] == str[j + h[i]])
            ++i;

        if (i >= m || last >= j + h[i]) {
            ++count;
            i = m;
        }

        if (i > nd)
            last = j + m - 1;

        j += shift[i];
        i = next[i];
    }

    delete[] h;
    delete[] next;
    delete[] shift;

    return count;
}


int* table(const char* pattern, int pattern_size) {
    int* result = new int[ASIZE];
    for (int i = 0; i < ASIZE; ++i) {
        result[i] = pattern_size;
    }
    for (int i = 0; i < pattern_size - 1; ++i) {
        result[(unsigned char)pattern[i]] = pattern_size - i - 1;
    }
    return result;
}

bool equals(const char* str, int fromIndex, const char* pattern, int pattern_size) {
    for (int i = 0; i < pattern_size; ++i) {
        if (str[fromIndex + i] != pattern[i]) {
            return false;
        }
    }
    return true;
}

int RAITA(const char* str, const char* pattern, int* this_table) {
    int count = 0; int str_size = strlen(str); int pattern_size = strlen(pattern);
    if (pattern_size == 0 || str_size == 0 || string (pattern) == "-1")
        return 0;
    if (pattern_size == 1) {
        for (int i = 0; i < str_size; ++i) {
            if (str[i] == pattern[0])
                count++;
        }
        return count;
    }

    char first = pattern[0];
    char middle = pattern[pattern_size / 2];
    char end = pattern[pattern_size - 1];
    int j = 0;

    while (j <= str_size - pattern_size) {
        char last = str[j + pattern_size - 1];
        if (last == end && middle == str[j + pattern_size / 2] && first == str[j]) {
            if (equals(str, j, pattern, pattern_size)) {
                count++;
            }
        }
        j += this_table[(unsigned char)last];
    }

    delete[] this_table;

    return count;
}

void process_by_field(ifstream& in_file, ofstream& out_file, int lines, const data_info& pattern, bool isFlag = false) {
    string this_line;
    int i = 0;
    data_info info;

    while (getline(in_file, this_line) && i != lines) {
        istringstream ss(this_line);
        ss >> info.fio.surname >> info.fio.name >> info.fio.patronymic
           >> info.address.address >> info.passport.series >> info.passport.number;


        if (!isFlag) {
            int* this_table_fio = table(pattern.fio.fio.c_str(), strlen(pattern.fio.fio.c_str()));
            int* this_table_add = table(pattern.address.address.c_str(), strlen(pattern.address.address.c_str()));
            int* this_table_passport = table(pattern.passport.passport.c_str(), strlen(pattern.passport.passport.c_str()));

            if (RAITA(info.fio.fio.c_str(), pattern.fio.fio.c_str(), this_table_add) == pattern.count_fio
                && RAITA(info.address.address.c_str(), pattern.address.address.c_str(), this_table_add) == pattern.count_addr
                && RAITA(info.passport.passport.c_str(), pattern.passport.passport.c_str(), this_table_passport) == pattern.count_passport) {
                out_file << this_line << "\n";
            }
        } else {
            int pattern_fio_size = strlen(pattern.fio.fio.c_str());
            int pattern_add_size =  strlen(pattern.address.address.c_str());
            int pattern_passport_size =  strlen(pattern.passport.passport.c_str());
            //int* h = new int[m];
            //int* next = new int[m + 1];
            //int* shift = new int[m + 1];
            if (COLUSSI(info.fio.fio.c_str(), pattern.fio.fio.c_str()) == pattern.count_fio
                && COLUSSI(info.address.address.c_str(), pattern.address.address.c_str()) == pattern.count_addr
                && COLUSSI(info.passport.passport.c_str(), pattern.passport.passport.c_str()) == pattern.count_passport) {
                out_file << this_line << "\n";
            }
        }
        i++;
    }
}

data_info get_pattern() {
    data_info info;
    cout << "If you don't wanna enter some pattern, type '-1'" << endl;

    cout << "Enter the pattern surname for searching: "; cin >> info.fio.fio;
    if (info.fio.fio == "-1") {
        info.count_fio = 0;
    } else {
        cout << "Enter the number of matches: "; cin >> info.count_fio;
    }

    cout << "Enter the pattern address for searching: "; cin >> info.address.address;
    if (info.address.address == "-1") {
        info.count_addr = 0;
    } else {
        cout << "Enter the number of matches: "; cin >> info.count_addr;
    }

    cout << "Enter the pattern passport series for searching: "; cin >> info.passport.passport;
    if (info.passport.passport == "-1") {
        info.count_passport = 0;
    } else {
        cout << "Enter the number of matches: "; cin >> info.count_passport;
    }

    return info;
}

int main() {
    int lines;
    ifstream in_file("input.txt"); ofstream colossi_file("output_colussi.txt"); ofstream raita_file("output_raita.txt");
    string this_line; data_info info;

    cout << "Enter the number of lines in the file: "; cin >> lines;
    info = get_pattern();


    auto start = chrono::high_resolution_clock::now();
    process_by_field(in_file, raita_file, lines, info, false);
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    cout << duration << " ms."<< endl;
    raita_file << "Total searching time: " << duration << " ms.";

    in_file.clear();
    in_file.seekg(0, ios::beg);

    start = chrono::high_resolution_clock::now();
    process_by_field(in_file, colossi_file, lines, info, true);
    end = chrono::high_resolution_clock::now();
    duration = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    cout << duration << " ms." << endl;
    colossi_file << "Total searching time: " << duration << " ms.";

    raita_file.close();
    colossi_file.close();
}