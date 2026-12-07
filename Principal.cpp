#include <iostream>
#include <cmath>
#include <vector>
#include <string>

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/imgcodecs/imgcodecs.hpp>

using namespace std;
using namespace cv;

int main() {
    vector<string> archivos = {"practica_1.png", "practica_2.png", "practica_3.png"};

    for (int a = 0; a < archivos.size(); a++) {

        Mat img = imread(archivos[a]);

        int filas = img.rows;
        int cols = img.cols;

        // 1. Calcular evidencia numerica (diferencia promedio entre vecinos)
        double sumaH = 0, sumaV = 0, sumaD = 0;
        long contH = 0, contV = 0, contD = 0;

        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                Vec3b p = img.at<Vec3b>(i, j);

                if (j + 1 < cols) {
                    Vec3b pDer = img.at<Vec3b>(i, j + 1);
                    sumaH += abs(p[0] - pDer[0]) + abs(p[1] - pDer[1]) + abs(p[2] - pDer[2]);
                    contH += 3;
                }
                if (i + 1 < filas) {
                    Vec3b pAbajo = img.at<Vec3b>(i + 1, j);
                    sumaV += abs(p[0] - pAbajo[0]) + abs(p[1] - pAbajo[1]) + abs(p[2] - pAbajo[2]);
                    contV += 3;
                }
                if (i + 1 < filas && j + 1 < cols) {
                    Vec3b pDiag = img.at<Vec3b>(i + 1, j + 1);
                    sumaD += abs(p[0] - pDiag[0]) + abs(p[1] - pDiag[1]) + abs(p[2] - pDiag[2]);
                    contD += 3;
                }
            }
        }

        double diffH = sumaH / contH;
        double diffV = sumaV / contV;
        double diffD = sumaD / contD;

        cout << "=== " << archivos[a] << " ===" << endl;
        cout << "diffH = " << diffH << " | diffV = " << diffV << " | diffD = " << diffD << endl;

        // 2. Separar las dos imagenes segun el patron detectado
        Mat imgA, imgB;

        if (diffV < diffH && diffV < diffD) {
            cout << "Patron: Columnas pares/impares" << endl;
            imgA = Mat::zeros(filas, cols / 2, CV_8UC3);
            imgB = Mat::zeros(filas, cols / 2, CV_8UC3);
            for (int i = 0; i < filas; i++) {
                for (int j = 0; j < cols; j++) {
                    if (j % 2 == 0) imgA.at<Vec3b>(i, j / 2) = img.at<Vec3b>(i, j);
                    else            imgB.at<Vec3b>(i, j / 2) = img.at<Vec3b>(i, j);
                }
            }
        } else if (diffH < diffV && diffH < diffD) {
            cout << "Patron: Filas pares/impares" << endl;
            imgA = Mat::zeros(filas / 2, cols, CV_8UC3);
            imgB = Mat::zeros(filas / 2, cols, CV_8UC3);
            for (int i = 0; i < filas; i++) {
                for (int j = 0; j < cols; j++) {
                    if (i % 2 == 0) imgA.at<Vec3b>(i / 2, j) = img.at<Vec3b>(i, j);
                    else            imgB.at<Vec3b>(i / 2, j) = img.at<Vec3b>(i, j);
                }
            }
        } else {
            cout << "Patron: Tablero de ajedrez (checkerboard)" << endl;
            imgA = Mat::zeros(filas, cols / 2, CV_8UC3);
            imgB = Mat::zeros(filas, cols / 2, CV_8UC3);
            for (int i = 0; i < filas; i++) {
                for (int j = 0; j < cols; j++) {
                    if ((i + j) % 2 == 0) imgA.at<Vec3b>(i, j / 2) = img.at<Vec3b>(i, j);
                    else                  imgB.at<Vec3b>(i, j / 2) = img.at<Vec3b>(i, j);
                }
            }
        }

        // 3. Revelar la palabra (bajo contraste -> equalizeHist)
        Mat grisA, palabra;
        cvtColor(imgA, grisA, COLOR_BGR2GRAY);
        equalizeHist(grisA, palabra);
        imwrite("salida_" + to_string(a + 1) + "_palabra.png", palabra);

        // 4. Revelar el numero (canal con ruido impulsivo -> split + medianBlur + equalizeHist)
        vector<Mat> canales;
        split(imgB, canales);
        string nombresCanales[3] = {"B", "G", "R"};
        for (int c = 0; c < 3; c++) {
            Mat limpio, realzado;
            medianBlur(canales[c], limpio, 5);
            equalizeHist(limpio, realzado);
            imwrite("salida_" + to_string(a + 1) + "_numero_" + nombresCanales[c] + ".png", realzado);
        }
    }

    cout << "Proceso terminado." << endl;
    return 0;
}
