#include "../ozellik.h"

using namespace std;
using namespace cv;

vector<float> renkHistogrami(const Mat& bolge)
{
    vector<float> hist(48, 0);

    for (int y = 0; y < bolge.rows; y++)
    {
        for (int x = 0; x < bolge.cols; x++)
        {
            Vec3b piksel = bolge.at<Vec3b>(y, x);
            hist[piksel[0] / 16]++;
            hist[16 + piksel[1] / 16]++;
            hist[32 + piksel[2] / 16]++;
        }
    }

    for (int i = 0; i < 48; i++)
        hist[i] /= bolge.rows * bolge.cols;

    return hist;
}
