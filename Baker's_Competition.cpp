#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // sort için
#include <cmath>     // sqrt için
#include <cstring>   // memset için

// Hızlı G/Ç ve namespace için
using namespace std;

// Sabitler
const int N = 1000000;

// Ön işleme için global diziler
bool isPrime[N + 1];
vector<int> primes;
// validFactors[k], k sayısını p (asal) * q (asal) olacak şekilde
// bölen tüm p asallarını tutar.
vector<int> validFactors[N + 1];

// Mo's algoritmasının durumu
long long currentAns = 0;
// primeCounts[p], mevcut aralıkta p ile bölünebilen
// (ve sonucu asal olan) kaç sayı olduğunu tutar.
int primeCounts[N + 1];

// 1. Adım: Ön İşleme (Sieve ve Semiprime'ların bulunması)
void sieve() {
    // Eratosten Kalburu
    memset(isPrime, true, sizeof(isPrime));
    isPrime[0] = isPrime[1] = false;

    for (int p = 2; (long long)p * p <= N; p++) {
        if (isPrime[p]) {
            for (int i = p * p; i <= N; i += p)
                isPrime[i] = false;
        }
    }

    // Asal sayıları bir vektörde topla
    for (int p = 2; p <= N; p++) {
        if (isPrime[p]) {
            primes.push_back(p);
        }
    }

    // Tüm semiprime sayıları (k = p * q) bul
    // ve geçerli bölenlerini (p ve q) sakla
    for (int i = 0; i < primes.size(); i++) {
        int p = primes[i];
        for (int j = i; j < primes.size(); j++) {
            int q = primes[j];
            long long k_long = (long long)p * q;
            if (k_long > N) break;

            int k = (int)k_long;
            
            validFactors[k].push_back(p);
            if (p != q) {
                validFactors[k].push_back(q);
            }
        }
    }
}

// 2. Adım: Mo's Algoritması için add/remove fonksiyonları

// k sayısını mevcut aralığa ekle
void add(int k) {
    // Eğer k bir semiprime değilse (geçerli böleni yoksa) atla
    if (validFactors[k].empty()) return;
    
    for (int p : validFactors[k]) {
        // k, p bölenine sahip.
        // Aralıktaki mevcut 'primeCounts[p]' sayıdaki elemanla
        // yeni çiftler oluşturur.
        currentAns += primeCounts[p];
        // p bölenine sahip sayıların sayısını artır.
        primeCounts[p]++;
    }
}

// k sayısını mevcut aralıktan çıkar
void remove(int k) {
    if (validFactors[k].empty()) return;
    
    for (int p : validFactors[k]) {
        // p bölenine sahip sayıların sayısını azalt.
        primeCounts[p]--;
        // k, aralıktan çıkarıldığı için, kalan 'primeCounts[p]'
        // sayıdaki elemanla oluşturduğu çiftleri bozar.
        currentAns -= primeCounts[p];
    }
}

// 3. Adım: Sorgu (Query) yapısı

struct Query {
    int l, r, index, block;
};

// Sorguları sıralamak için global blok boyutu
int blockSize;

// Mo's sıralaması için karşılaştırıcı (comparator) fonksiyonu
// Serpentine (yılan) optimizasyonu içerir
bool compareQueries(const Query& a, const Query& b) {
    if (a.block != b.block) {
        return a.block < b.block;
    }
    // Eğer blok numarası çiftse, r'ye göre artan sırada
    if (a.block % 2 == 0) {
        return a.r < b.r;
    }
    // Eğer blok numarası tekse, r'ye göre azalan sırada
    return a.r > b.r;
}


int main() {
    // C++ G/Ç (I/O) optimizasyonu
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    // 1. Adım: Tüm ön hesaplamaları yap
    sieve();

    int T;
    cin >> T;

    // Blok boyutunu hesapla
    blockSize = (int)(N / sqrt(T));
    if (blockSize == 0) blockSize = 1; // T'nin çok büyük olma durumu

    // Sorguları oku
    vector<Query> queries(T);
    for (int i = 0; i < T; i++) {
        cin >> queries[i].l >> queries[i].r;
        queries[i].index = i;
        queries[i].block = queries[i].l / blockSize;
    }

    // 3. Adım: Sorguları Mo's algoritmasına göre sırala
    sort(queries.begin(), queries.end(), compareQueries);

    // Cevapları orijinal sırasında saklamak için vektör
    vector<long long> answers(T);
    
    // Mo's algoritmasının başlangıç penceresi [1, 0] (boş)
    int currentL = 1;
    int currentR = 0;

    // 4. Adım: Sıralanmış sorguları işle
    for (int i = 0; i < T; i++) {
        int L = queries[i].l;
        int R = queries[i].r;

        // Pencereyi [L, R]'ye kaydır
        
        // Sola doğru genişlet (R'den önce yapılmalı)
        while (currentL > L) {
            currentL--;
            add(currentL);
        }
        // Sağa doğru genişlet
        while (currentR < R) {
            currentR++;
            add(currentR);
        }
        // Soldan daralt
        while (currentL < L) {
            remove(currentL);
            currentL++;
        }
        // Sağdan daralt (L'den önce yapılmalı
        while (currentR > R) {
            remove(currentR);
            currentR--;
        }

        // Bu sorgunun cevabını orijinal indeksine kaydet
        answers[queries[i].index] = currentAns;
    }

    // 5. Adım: Cevapları orijinal sırasında yazdır
    for (int i = 0; i < T; i++) {
        cout << answers[i] << "\n";
    }

    return 0;
}