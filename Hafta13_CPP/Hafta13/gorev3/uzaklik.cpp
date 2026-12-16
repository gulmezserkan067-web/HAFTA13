#include "../ozellik.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

double oklid(const vector<float>& a, const vector<float>& b)
{
    if (a.size() != b.size() || a.empty())
        throw invalid_argument("Vektorler bos veya boyutlari farkli.");

    double toplam = 0;
    for (size_t i = 0; i < a.size(); i++)
    {
        double fark = a[i] - b[i];
        toplam += fark * fark;
    }
    return sqrt(toplam);
}

int hamming(const vector<float>& a, const vector<float>& b)
{
    if (a.size() != b.size() || a.empty())
        throw invalid_argument("Vektorler bos veya boyutlari farkli.");

    int sayi = 0;
    for (size_t i = 0; i < a.size(); i++)
        if (a[i] != b[i])
            sayi++;
    return sayi;
}

void karsilastir(const Ozellik bolgeler[])
{
    ostringstream sonuc;
    sonuc << fixed << setprecision(6);
    sonuc << "Bolge" << setw(13) << "Renk" << setw(13) << "LBP"
          << setw(13) << "HOG" << setw(13) << "SIFT" << setw(8) << "ORB" << endl;

    const Ozellik& a = bolgeler[0];
    for (int i = 0; i < 3; i++)
    {
        const Ozellik& diger = bolgeler[i];
        sonuc << "A-" << char('A' + i) << "  "
              << setw(13) << oklid(a.renk, diger.renk)
              << setw(13) << oklid(a.lbp, diger.lbp)
              << setw(13) << oklid(a.hog, diger.hog)
              << setw(13) << oklid(a.sift, diger.sift)
              << setw(8) << hamming(a.orb, diger.orb) << endl;
    }
    cout << sonuc.str();
    ofstream dosya("gorev3/sonuc.txt");
    if (!dosya)
        throw runtime_error("sonuc.txt acilamadi.");
    dosya << sonuc.str();
}
