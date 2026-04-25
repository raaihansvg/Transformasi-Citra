#include <opencv2/opencv.hpp>
#include <iostream>

using namespace std;
using namespace cv;

Mat flipHorizontal(Mat img) {
    int tinggi = img.rows;
    int lebar  = img.cols;

    Mat output = Mat::zeros(tinggi, lebar, img.type());

    for (int y = 0; y < tinggi; y++) {
        for (int x = 0; x < lebar; x++) {
            int x_baru = (lebar - 1) - x;
            output.at<Vec3b>(y, x_baru) = img.at<Vec3b>(y, x);
        }
    }

    return output;
}


Mat flipVertikal(Mat img) {
    int tinggi = img.rows;
    int lebar  = img.cols;

    Mat output = Mat::zeros(tinggi, lebar, img.type());

    for (int y = 0; y < tinggi; y++) {
        for (int x = 0; x < lebar; x++) {
            int y_baru = (tinggi - 1) - y;
            output.at<Vec3b>(y_baru, x) = img.at<Vec3b>(y, x);
        }
    }

    return output;
}

int main() {
    Mat img = imread("input.jpg", IMREAD_COLOR);
    if (img.empty()) {
        cout << "Masukan gambar input" << endl;
        return -1;
    }

    Mat hasil_h = flipHorizontal(img);
    imwrite("hasil_flip_horizontal.jpg", hasil_h);
    cout << "Flip horizontal selesai" << endl;

    Mat hasil_v = flipVertikal(img);
    imwrite("hasil_flip_vertikal.jpg", hasil_v);
    cout << "Flip vertikal selesai" << endl;

    return 0;
}