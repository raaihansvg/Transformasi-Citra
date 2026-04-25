#include <opencv2/opencv.hpp>
#include <iostream>

using namespace std;
using namespace cv;


Mat translasi(Mat img, int tx, int ty) {
    int tinggi = img.rows;
    int lebar  = img.cols;

    Mat output = Mat::zeros(tinggi, lebar, img.type());

    for (int y = 0; y < tinggi; y++) {
        for (int x = 0; x < lebar; x++) {
            int x_baru = x + tx;
            int y_baru = y + ty;

            if (x_baru >= 0 && x_baru < lebar && y_baru >= 0 && y_baru < tinggi) {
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

    int tx = 50;
    int ty = 30;

    Mat hasil = translasi(img, tx, ty);
    imwrite("hasil_translasi.jpg", hasil);

    cout << "Translasi selesai" << endl;
    cout << "tx = " << tx << ", ty = " << ty << endl;
    cout << "Ukuran gambar: " << img.cols << "x" << img.rows << endl;

    return 0;
}