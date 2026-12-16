#include "ozellik.h"
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;
using namespace cv;

void kaydet(string ad, const vector<float>& a, const vector<float>& b, const vector<float>& c)
{
    if (a.empty() || a.size() != b.size() || a.size() != c.size())
        throw runtime_error("Vektor boyutlarini kontrol et: " + ad);

    ofstream dosya(ad);
    if (!dosya)
        throw runtime_error("Dosya acilamadi: " + ad);
    dosya << "Sira\tA\tB\tC\n";
    dosya << setprecision(9);
    for (size_t i = 0; i < a.size(); i++)
        dosya << i << "\t" << a[i] << "\t" << b[i] << "\t" << c[i] << "\n";
}

int main()
{
    Mat resim = imread("fruits.jpg");
    if (resim.empty())
    {
        cout << "fruits.jpg acilamadi." << endl;
        return 1;
    }

    Rect alan[] = { Rect(135, 147, 64, 64), Rect(220, 350, 64, 64), Rect(395, 165, 64, 64) };
    Mat sonuc = resim.clone();
    Ozellik v[3];

    for (int i = 0; i < 3; i++)
    {
        if ((alan[i] & Rect(0, 0, resim.cols, resim.rows)) != alan[i])
        {
            cout << "Bolge resmin disinda kaldi." << endl;
            return 1;
        }

        Mat bolge = resim(alan[i]);
        v[i].renk = renkHistogrami(bolge);
        digerOzellikler(bolge, v[i]);

        rectangle(sonuc, alan[i], Scalar(255, 255, 255), 2);
        Point yer = alan[i].tl() + Point(0, -7);
        string ad(1, 'A' + i);
        putText(sonuc, ad, yer, FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 0, 0), 4, LINE_AA);
        putText(sonuc, ad, yer, FONT_HERSHEY_SIMPLEX, 0.7, Scalar(255, 255, 255), 2, LINE_AA);
    }

    if (!imwrite("gorev1/bolgeler.png", sonuc))
    {
        cout << "Bolge resmi kaydedilemedi." << endl;
        return 1;
    }
    try
    {
        kaydet("gorev1/renk.txt", v[0].renk, v[1].renk, v[2].renk);
        kaydet("gorev2/lbp.txt", v[0].lbp, v[1].lbp, v[2].lbp);
        kaydet("gorev2/hog.txt", v[0].hog, v[1].hog, v[2].hog);
        kaydet("gorev2/sift.txt", v[0].sift, v[1].sift, v[2].sift);
        kaydet("gorev2/orb.txt", v[0].orb, v[1].orb, v[2].orb);
        karsilastir(v);
    }
    catch (const exception& hata)
    {
        cerr << hata.what() << endl;
        return 1;
    }
    return 0;
}
