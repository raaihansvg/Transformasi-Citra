#include <opencv2/opencv.hpp>
#include <iostream>

using namespace std;
using namespace cv;

Mat skala(Mat img, double sx, double sy) {
    int tinggi = img.rows;
    int lebar  = img.cols;

    int tinggi_baru = (int)(tinggi * sy);
    int lebar_baru  = (int)(lebar  * sx);

    Mat output = Mat::zeros(tinggi_baru, lebar_baru, img.type());

    for (int y = 0; y < tinggi; y++) {
        for (int x = 0; x < lebar; x++) {
            int x_baru = (int)(sx * x);
            int y_baru = (int)(sy * y);

            if (x_baru >= 0 && x_baru < lebar_baru && y_baru >= 0 && y_baru < tinggi_baru) {
                output.at<Vec3b>(y_baru, x_baru) = img.at<Vec3b>(y, x);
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

    Mat hasil_besar = skala(img, 1.5, 1.5);
    imwrite("hasil_skala_besar.jpg", hasil_besar);
    cout << "Skala 1.5x: " << img.cols << "x" << img.rows
         << " -> " << hasil_besar.cols << "x" << hasil_besar.rows << endl;

    Mat hasil_kecil = skala(img, 0.5, 0.5);
    imwrite("hasil_skala_kecil.jpg", hasil_kecil);
    cout << "Skala 0.5x: " << img.cols << "x" << img.rows
         << " -> " << hasil_kecil.cols << "x" << hasil_kecil.rows << endl;

    return 0;
}