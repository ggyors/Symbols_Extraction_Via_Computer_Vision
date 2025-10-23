////
//// Created by adrienne on 07/01/24.
////
//
//#include <opencv2/opencv.hpp>
//#include <iostream>
//#include <vector>
//
//using namespace cv;
//using namespace std;
//
//const String windowName = "Squares Detection";
//
//static double calculateAngle(Point pt1, Point pt2, Point pt0) {
//    double dx1 = pt1.x - pt0.x;
//    double dy1 = pt1.y - pt0.y;
//    double dx2 = pt2.x - pt0.x;
//    double dy2 = pt2.y - pt0.y;
//    return (dx1 * dx2 + dy1 * dy2) / sqrt((dx1 * dx1 + dy1 * dy1) * (dx2 * dx2 + dy2 * dy2) + 1e-10);
//}
//
//vector<string> extractSquareContents(const Mat& image, const vector<vector<Point>>& squares) {
//    int rows = 7; // Nombre de carrés dans une rangée
//    int cols = 5; // Nombre de carrés dans une colonne
//    vector<string> res;
//    Size squareSize(image.cols / rows, image.rows / cols);
//
//    for (int i = squares.size() - 1; i >= 0; --i) {
//        Rect squareRect = boundingRect(squares[i]);
//        Mat squareImage = image(squareRect);
//
//        // Calculer les indices de rangée et de colonne dans l'ordre inverse
//        int rowIdx = (squares.size() - 1 - i) / cols + 1;
//        int colIdx = (squares.size() - 1 - i) % cols + 1;
//        string packageName = "../pictures/row" + to_string(rowIdx) + "_col" + to_string(colIdx) + ".png";
//
//        // Enregistrer le contenu du carré comme un package
//        imwrite(packageName, squareImage);
//
//        // Enregistrer le nom de l'image
//        res.push_back(packageName);
//    }
//}
//
//static int findMinimum(int a, int b, int c, int d){
//    int min1 = MIN(a, b);
//    int min2 = MIN(c, d);
//    return MIN(min1, min2);
//}
//
//static int findMaximum(int a, int b, int c, int d){
//    int m1 = MAX(a, b);
//    int m2 = MAX(c, d);
//    return MAX(m1, m2);
//}
//
//static void eliminateExtraSquares(vector<Point>& approx, int& toKeep){
//    int minY = findMinimum(approx[0].y, approx[1].y, approx[2].y, approx[3].y);
//    int maxY = findMaximum(approx[0].y, approx[1].y, approx[2].y, approx[3].y);
//    int minX = findMinimum(approx[0].x, approx[1].x, approx[2].x, approx[3].x);
//    int maxX = findMaximum(approx[0].x, approx[1].x, approx[2].x, approx[3].x);
//
//    if ((maxX - minX) > 400 || (maxY - minY) > 400) {
//        toKeep = 0;
//    }
//    if ((maxX - minX) < 200 || (maxY - minY) < 200) {
//        toKeep = 0;
//    }
//}
//
//void detectSquares(const Mat& image, vector<vector<Point>>& squares) {
//    squares.clear();
//
//    Mat gray, blurred, edges;
//    cvtColor(image, gray, COLOR_BGR2GRAY);
//    GaussianBlur(gray, blurred, Size(5, 5), 0);
//    Canny(blurred, edges, 50, 150);
//
//    vector<vector<Point>> contours;
//    findContours(edges, contours, RETR_LIST, CHAIN_APPROX_SIMPLE);
//
//    vector<Point> approx;
//    for (size_t i = 0; i < contours.size(); i++) {
//        approxPolyDP(contours[i], approx, arcLength(contours[i], true) * 0.02, true);
//
//        if (approx.size() == 4 &&
//            fabs(contourArea(approx)) > 1000 &&
//            isContourConvex(approx)) {
//            double maxCosine = 0;
//            for (int j = 2; j < 5; j++) {
//                double cosine = fabs(calculateAngle(approx[j % 4], approx[j - 2], approx[j - 1]));
//                maxCosine = max(maxCosine, cosine);
//            }
//            int toAdd = 1;
//            if (maxCosine < 0.1) {
//                for (int i = 0; i < squares.size(); i++) {
//                    for (int j = 0; j < 4; j++) {
//                        if (sqrt(pow(squares[i][j].x - approx[j].x, 2)) < 150 &&
//                            sqrt(pow(squares[i][j].y - approx[j].y, 2)) < 150) {
//                            toAdd = 0;
//                        }
//
//                    }
//                }
//            }
//            eliminateExtraSquares(approx, toAdd);
//            if (toAdd == 1) {
//                cout << "approx: " << approx << "\n";
//                squares.push_back(approx);
//            }
//        }
//    }
//}
//
//int main() {
//    Mat testImage(100, 100, CV_8UC3, Scalar(255, 255, 255));
//    imwrite("test.png", testImage);
//
//    string imagePath = "../s01_0001(1).png";
//    Mat image = imread(imagePath, IMREAD_COLOR);
//    if (image.empty()) {
//        cout << "Couldn't load " << imagePath << endl;
//        return -1;
//    }
//
//    vector<vector<Point>> squares;
//    detectSquares(image, squares);
//
//    Mat drawnSquares = image.clone();
//    for (size_t i = 0; i < squares.size(); i++) {
//        const Point* p = &squares[i][0];
//        int n = (int)squares[i].size();
//        polylines(drawnSquares, &p, &n, 1, true, Scalar(0, 255, 0), 3, LINE_AA);
//    }
//
//    double scale = 0.3;
//    Mat resizedImage;
//    resize(drawnSquares, resizedImage, Size(), scale, scale);
//
//    extractSquareContents(image, squares);
//
//    imshow(windowName, resizedImage);
//
//    waitKey(0);
//    return 0;
//}
