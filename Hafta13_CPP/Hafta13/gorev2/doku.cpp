#include "../ozellik.h"
#include <opencv2/imgproc.hpp>
#include <opencv2/objdetect.hpp>
#include <opencv2/features2d.hpp>

using namespace std;
using namespace cv;

vector<float> lbpHistogrami(const Mat& gri)
{
    vector<float> hist(256, 0);
    int dx[] = {-1, 0, 1, 1, 1, 0, -1, -1};
    int dy[] = {-1, -1, -1, 0, 1, 1, 1, 0};

    for (int y = 1; y < gri.rows - 1; y++)
    {
        for (int x = 1; x < gri.cols - 1; x++)
        {
            int merkez = gri.at<uchar>(y, x);
            int kod = 0;
            for (int k = 0; k < 8; k++)
            {
                int komsu = gri.at<uchar>(y + dy[k], x + dx[k]);
                if (komsu >= merkez)
                    kod += 1 << k;
            }
            hist[kod]++;
        }
    }

    int sayi = (gri.rows - 2) * (gri.cols - 2);
    for (int i = 0; i < 256; i++)
        hist[i] /= sayi;

    return hist;
}

void digerOzellikler(const Mat& bolge, Ozellik& v)
{
    Mat gri;
    cvtColor(bolge, gri, COLOR_BGR2GRAY);
    resize(gri, gri, Size(64, 64));
    v.lbp = lbpHistogrami(gri);

    HOGDescriptor hog(Size(64, 64), Size(16, 16), Size(8, 8), Size(8, 8), 9);
    hog.compute(gri, v.hog);

    vector<KeyPoint> noktalar;
    noktalar.push_back(KeyPoint(32, 32, 8, 0));
    Mat sift;
    SIFT::create()->compute(gri, noktalar, sift);
    v.sift.resize(sift.cols);
    for (int i = 0; i < sift.cols; i++)
        v.sift[i] = sift.at<float>(0, i);

    noktalar.clear();
    noktalar.push_back(KeyPoint(32, 32, 31, 0));
    Mat orb;
    ORB::create()->compute(gri, noktalar, orb);
    v.orb.clear();
    for (int i = 0; i < orb.cols; i++)
    {
        int deger = orb.at<uchar>(0, i);
        for (int j = 0; j < 8; j++)
            v.orb.push_back((deger >> j) & 1);
    }
}
