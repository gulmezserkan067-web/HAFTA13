#pragma once
#include <opencv2/core.hpp>
#include <vector>

struct Ozellik
{
    std::vector<float> renk, lbp, hog, sift, orb;
};

std::vector<float> renkHistogrami(const cv::Mat& bolge);
void digerOzellikler(const cv::Mat& bolge, Ozellik& v);
void karsilastir(const Ozellik bolgeler[]);
