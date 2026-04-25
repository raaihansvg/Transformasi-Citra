#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>

using namespace std;
using namespace cv;

#define PI 3.14159265358979


Mat rotasi(Mat img, double sudut) {
    int tinggi = img.rows;
    int lebar  = img.cols;

    double theta = sudut * PI / 180.0;
    double cx = lebar  / 2.0;
    double cy = tinggi / 2.0;

    Mat output = Mat::zeros(tinggi, lebar, img.type());

    for (int y = 0; y < tinggi; y++) {
        for (int x = 0; x < lebar; x++) {
            double dx = x - cx;
            double dy = y - cy;

            int srcX = (int)round(dx * cos(theta) + dy * sin(theta) + cx);
            int srcY = (int)round(-dx * sin(theta) + dy * cos(theta) + cy);

            if (srcX >= 0 && srcX < lebar && srcY >= 0 && srcY < tinggi) {
                output.at<Vec3b>(y, x) = img.at<Vec3b>(srcY, srcX);
            }
        }
    }

    return output;
}

int main() {
    Mat img = imread("input.jpg", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Gambar tidak ditemukan!" << endl;
        return -1;
    }

    double sudut = 45.0;

    Mat hasil = rotasi(img, sudut);
    imwrite("hasil_rotasi.jpg", hasil);

    cout << "Rotasi selesai" << endl;
    cout << "Sudut = " << sudut << " derajat" << endl;
    cout << "Titik pusat: (" << img.cols/2 << ", " << img.rows/2 << ")" << endl;

    return 0;
}