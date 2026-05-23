#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>

#include <random>
using std::cin;
using std::cout;
using std::vector;
using std::string;
using std::pair;

static long long g_charCmp = 0;

std::mt19937 rnd(675222842);

class StringGenerator {
private:
    string alphabet = "0123456789!@#%:;^&*()-";

    void generateRand() {
        for (int i = 0; i < 3000; i++) {
            string s;
            int len = rnd() % 191 + 10;
            for (int j = 0; j < len; j++) {
                s += alphabet[rnd() % alphabet.size()];
            }
            rndm.push_back(s);
        }
    }

    void generateBack() {
        for (int i = 0; i < 3000; i++) {
            string s;
            int len = rnd() % 191 + 10;
            for (int j = 0; j < len; j++) {
                s += alphabet[rnd() % alphabet.size()];
            }
            back.push_back(s);
        }

        sort(back.begin(), back.end());
        reverse(back.begin(), back.end());
    }

    void generatePref() {
        const int K = 8;
        vector<string> prefixes(K);
        for (int k = 0; k < K; k++) {
            int plen = 20 + rnd() % 31;
            for (int j = 0; j < plen; j++) {
                prefixes[k] += alphabet[rnd() % alphabet.size()];
            }
        }
        for (int i = 0; i < 3000; i++) {
            string s = prefixes[rnd() % K];
            int len = rnd() % 191 + 10;
            int tail = std::max(1, len - (int)s.size());
            for (int j = 0; j < tail; j++) {
                s += alphabet[rnd() % alphabet.size()];
            }
            pref.push_back(s);
        }
    }

    void generateAlmost() {
        for (int i = 0; i < 3000; i++) {
            string s;
            int len = rnd() % 191 + 10;
            for (int j = 0; j < len; j++) {
                s += alphabet[rnd() % alphabet.size()];
            }
            almost.push_back(s);
        }

        sort(almost.begin(), almost.end());

        for (int i = 0; i < 100; i ++) {
            int l = rnd() % 3000, r = rnd() % 3000;
            std::swap(almost[l], almost[r]);
        }
    }

public:
    vector<string> rndm, back, almost, pref;
    StringGenerator() {
        for (int i = 0; i < 26; i++) {
            alphabet.push_back('a' + i);
            alphabet.push_back('A' + i);
        }
        generateRand();
        generateBack();
        generateAlmost();
        generatePref();
    }

    vector<vector<string>> getRand() {
        vector<string> z;
        vector<vector<string>> d;
        for (int i = 99; i < 3000; i += 100) {
            for (int j = i - 99; j <= i;j++) {
                z.push_back(rndm[j]);
            }
            d.push_back(z);
        }
        return d;
    }

    vector<vector<string>> getBack() {
        vector<string> z;
        vector<vector<string>> d;
        for (int i = 99; i < 3000; i += 100) {
            for (int j = i - 99; j <= i;j++) {
                z.push_back(back[j]);
            }
            d.push_back(z);
        }
        return d;
    }

    vector<vector<string>> getAlmost() {
        vector<string> z;
        vector<vector<string>> d;
        for (int i = 99; i < 3000; i += 100) {
            for (int j = i - 99; j <= i;j++) {
                z.push_back(almost[j]);
            }
            d.push_back(z);
        }
        return d;
    }

    vector<vector<string>> getPref() {
        vector<string> z;
        vector<vector<string>> d;
        for (int i = 99; i < 3000; i += 100) {
            for (int j = i - 99; j <= i;j++) {
                z.push_back(pref[j]);
            }
            d.push_back(z);
        }
        return d;
    }

};

pair<bool, int> cmp(const string& a, const string& b, int k) {
    while (true) {
        if (k >= (int)a.size()) {
            if (k >= (int)b.size()) return {false, k};
            return {true, k};
        }
        if (k >= (int)b.size()) {
            return {false, k};
        }
        ++g_charCmp;
        if (a[k] == b[k]) {
            k++;
        } else {
            if (a[k] < b[k]) {
                return {true, k};
            } else {
                return {false, k};
            }
        }
    }
}

static void lcp_merge(vector<string>& a, vector<string>& buf,
                      vector<int>& lcp, vector<int>& lcp_buf,
                      int lo, int mid, int hi) {
    int i = lo, j = mid + 1, k = lo;
    int hl = 0, hr = 0;
    while (i <= mid && j <= hi) {
        if (hl > hr) {
            lcp_buf[k] = hl;
            buf[k++] = std::move(a[i++]);
            if (i <= mid) hl = lcp[i];
        } else if (hr > hl) {
            lcp_buf[k] = hr;
            buf[k++] = std::move(a[j++]);
            if (j <= hi) hr = lcp[j];
        } else {
            auto z = cmp(a[i], a[j], hl);
            if (z.first) {
                lcp_buf[k] = hl;
                buf[k++] = std::move(a[i++]);
                if (i <= mid) hl = lcp[i];
                hr = z.second;
            } else {
                lcp_buf[k] = hr;
                buf[k++] = std::move(a[j++]);
                if (j <= hi) hr = lcp[j];
                hl = z.second;
            }
        }
    }
    while (i <= mid) {
        lcp_buf[k] = hl;
        buf[k++] = std::move(a[i++]);
        if (i <= mid) hl = lcp[i];
    }
    while (j <= hi) {
        lcp_buf[k] = hr;
        buf[k++] = std::move(a[j++]);
        if (j <= hi) hr = lcp[j];
    }
    for (int t = lo; t <= hi; t++) {
        a[t] = std::move(buf[t]);
        lcp[t] = lcp_buf[t];
    }
}

static void lcp_merge_sort_impl(vector<string>& a, vector<string>& buf,
                                vector<int>& lcp, vector<int>& lcp_buf,
                                int lo, int hi) {
    if (lo >= hi) {
        if (lo == hi) lcp[lo] = 0;
        return;
    }
    int mid = lo + (hi - lo) / 2;
    lcp_merge_sort_impl(a, buf, lcp, lcp_buf, lo, mid);
    lcp_merge_sort_impl(a, buf, lcp, lcp_buf, mid + 1, hi);
    lcp_merge(a, buf, lcp, lcp_buf, lo, mid, hi);
}

void merge_sort(vector<string>& a, int l, int r) {
    int n = r - l;
    if (n <= 1) return;
    vector<string> buf(a.size());
    vector<int> lcp(a.size(), 0), lcp_buf(a.size(), 0);
    lcp_merge_sort_impl(a, buf, lcp, lcp_buf, l, r - 1);
}

int char_at(const string& s, int k) {
    if (k < (int)s.size()) return (unsigned char)s[k];
    return -1;
}

void quick_sort(vector<string>& a, int lo, int hi, int k) {
    if (lo >= hi) return;

    int pivot_idx = lo + rnd() % (hi - lo + 1);
    int pivot = char_at(a[pivot_idx], k);

    int lt = lo, gt = hi, i = lo;
    while (i <= gt) {
        int c = char_at(a[i], k);
        ++g_charCmp;
        if (c < pivot) {
            std::swap(a[lt++], a[i++]);
        }
        else {
            ++g_charCmp;
            if (c > pivot) {
                std::swap(a[i], a[gt--]);
            }
            else {
                i++;
            }
        }
    }

    quick_sort(a, lo, lt - 1, k);
    if (pivot >= 0)
        quick_sort(a, lt, gt, k + 1);
    quick_sort(a, gt + 1, hi, k);
}

const int ALPHABET = 256;

void msd_radix_sort(vector<string>& a, vector<string>& buf, int lo, int hi, int d) {
    if (lo >= hi) return;
    int count[ALPHABET + 2];
    std::fill(std::begin(count), std::end(count), 0);

    for (int i = lo; i <= hi; i++) {
        int c = char_at(a[i], d);
        count[c + 2]++;
    }

    for (int r = 0; r < ALPHABET + 1; r++) {
        count[r + 1] += count[r];
    }

    for (int i = lo; i <= hi; i++) {
        int c = char_at(a[i], d);
        buf[count[c + 1]++] = std::move(a[i]);
    }

    for (int i = lo; i <= hi; i++) {
        a[i] = std::move(buf[i - lo]);
    }
    for (int c = 0; c < ALPHABET; c++) {
        int bucket_lo = lo + count[c + 1];
        int bucket_hi = lo + count[c + 2] - 1;
        if (bucket_lo < bucket_hi) {
            msd_radix_sort(a, buf, bucket_lo, bucket_hi, d + 1);
        }
    }
}

const int THRESHOLD = 74;
void msd_radix_sort_quick(vector<string>& a, vector<string>& buf, int lo, int hi, int d) {
    if (lo >= hi) return;

    if (hi - lo + 1 < THRESHOLD) {
        quick_sort(a, lo, hi, d);
        return;
    }

    int count[ALPHABET + 2];
    std::fill(std::begin(count), std::end(count), 0);

    for (int i = lo; i <= hi; i++) {
        int c = char_at(a[i], d);
        count[c + 2]++;
    }

    for (int r = 0; r < ALPHABET + 1; r++) {
        count[r + 1] += count[r];
    }

    for (int i = lo; i <= hi; i++) {
        int c = char_at(a[i], d);
        buf[count[c + 1]++] = std::move(a[i]);
    }

    for (int i = lo; i <= hi; i++) {
        a[i] = std::move(buf[i - lo]);
    }

    for (int c = 0; c < ALPHABET; c++) {
        int bucket_lo = lo + count[c + 1];
        int bucket_hi = lo + count[c + 2] - 1;
        if (bucket_lo < bucket_hi) {
            msd_radix_sort(a, buf, bucket_lo, bucket_hi, d + 1);
        }
    }
}

static bool less_str(const string& a, const string& b) {
    size_t n = std::min(a.size(), b.size());
    for (size_t i = 0; i < n; i++) {
        ++g_charCmp;
        if (a[i] != b[i]) return a[i] < b[i];
    }
    return a.size() < b.size();
}

void std_quick_sort(vector<string>& a, int lo, int hi) {
    if (lo >= hi) return;
    int pivot_idx = lo + rnd() % (hi - lo + 1);
    string pivot = a[pivot_idx];
    int i = lo, j = hi;
    while (i <= j) {
        while (less_str(a[i], pivot)) i++;
        while (less_str(pivot, a[j])) j--;
        if (i <= j) {
            std::swap(a[i], a[j]);
            i++; j--;
        }
    }
    std_quick_sort(a, lo, j);
    std_quick_sort(a, i, hi);
}

void std_merge(vector<string>& a, int lo, int mid, int hi, vector<string>& buf) {
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        if (less_str(a[j], a[i])) {
            buf[k++] = a[j++];
        } else {
            buf[k++] = a[i++];
        }
    }
    while (i <= mid) buf[k++] = a[i++];
    while (j <= hi)  buf[k++] = a[j++];
    for (int t = lo; t <= hi; t++) a[t] = buf[t];
}

void std_merge_sort(vector<string>& a, int lo, int hi, vector<string>& buf) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    std_merge_sort(a, lo, mid, buf);
    std_merge_sort(a, mid + 1, hi, buf);
    std_merge(a, lo, mid, hi, buf);
}

class StringSortTester {
    StringGenerator gen = StringGenerator();

    void runOne(const vector<vector<string>>& sets, const string& filename, int f) {
        std::ofstream out(filename);
        for (const auto& sample : sets) {
            double timeSum = 0.0;
            long long cntSum = 0;
            const int REPS = 10;
            for (int r = 0; r < REPS; r++) {
                vector<string> data = sample;
                g_charCmp = 0;

                auto t0 = std::chrono::high_resolution_clock::now();
                if (f == 1) {
                    merge_sort(data, 0, (int)data.size());
                } else if (f == 2) {
                    quick_sort(data, 0, (int)data.size() - 1, 0);
                } else if (f == 3) {
                    vector<string> buf(data.size());
                    msd_radix_sort(data, buf, 0, (int)data.size() - 1, 0);
                } else if (f == 4) {
                    vector<string> buf(data.size());
                    msd_radix_sort_quick(data, buf, 0, (int)data.size() - 1, 0);
                } else if (f == 5) {
                    std_quick_sort(data, 0, (int)data.size() - 1);
                } else if (f == 6) {
                    vector<string> buf(data.size());
                    std_merge_sort(data, 0, (int)data.size() - 1, buf);
                }
                auto t1 = std::chrono::high_resolution_clock::now();

                timeSum += std::chrono::duration<double, std::micro>(t1 - t0).count();
                cntSum  += g_charCmp;
            }
            double avgTime = timeSum / REPS;
            long long avgCnt = cntSum / REPS;
            out << avgTime << ' ' << avgCnt << '\n';
        }
    }

public:
    void test() {
        runOne(gen.getRand(),   "rand1.txt",   1);
        runOne(gen.getBack(),   "back1.txt",   1);
        runOne(gen.getAlmost(), "almost1.txt", 1);
        runOne(gen.getPref(),   "pref1.txt",   1);

        runOne(gen.getRand(),   "rand2.txt",   2);
        runOne(gen.getBack(),   "back2.txt",   2);
        runOne(gen.getAlmost(), "almost2.txt", 2);
        runOne(gen.getPref(),   "pref2.txt",   2);

        runOne(gen.getRand(),   "rand3.txt",   3);
        runOne(gen.getBack(),   "back3.txt",   3);
        runOne(gen.getAlmost(), "almost3.txt", 3);
        runOne(gen.getPref(),   "pref3.txt",   3);

        runOne(gen.getRand(),   "rand4.txt",   4);
        runOne(gen.getBack(),   "back4.txt",   4);
        runOne(gen.getAlmost(), "almost4.txt", 4);
        runOne(gen.getPref(),   "pref4.txt",   4);

        runOne(gen.getRand(),   "rand5.txt",   5);
        runOne(gen.getBack(),   "back5.txt",   5);
        runOne(gen.getAlmost(), "almost5.txt", 5);
        runOne(gen.getPref(),   "pref5.txt",   5);

        runOne(gen.getRand(),   "rand6.txt",   6);
        runOne(gen.getBack(),   "back6.txt",   6);
        runOne(gen.getAlmost(), "almost6.txt", 6);
        runOne(gen.getPref(),   "pref6.txt",   6);
    }
};

int main() {
    StringSortTester test;
    test.test();
}
