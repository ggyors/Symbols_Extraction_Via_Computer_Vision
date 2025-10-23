////////////////////////////////////////////////////////////////////////////
//// Option Images
//// Projet, sï¿½ance 1
//// thï¿½me : premier pas en OpenCV
//// contenu : charge, affiche, rï¿½duction, calcul et affichage d'histogramme
//// version : 17.1128
////////////////////////////////////////////////////////////////////////////


#include <iostream>
using namespace std;

#include "opencv2/imgproc.hpp"
#include "opencv2/highgui.hpp"
#include <opencv2/core.hpp>
using namespace cv;

#include <map>
#include <string>
#include <filesystem>
#include <list>
#include <dirent.h>


const String windowName = "Squares Detection";

//processing for a cross
Mat doNormalisationCross(Mat imCross){

    // Convertir les images en niveaux de gris
    cv::Mat grayCross;
    cv::cvtColor(imCross, grayCross, cv::COLOR_BGR2GRAY);

    //binarisation
    Mat imCrossBin;
    threshold(grayCross, imCrossBin, 200, 255, THRESH_BINARY_INV);

    //dilate
    Mat element = getStructuringElement(MORPH_RECT, Size(5, 5));
    morphologyEx(imCrossBin, imCrossBin, MORPH_DILATE, element);


    return imCrossBin;
}

//do a method of the successions of closing and opening and dilatation and erosion that I did in the main function for a page without target just base
Mat doNormalisation(Mat baseImage){
    // Convertir les images en niveaux de gris
    cv::Mat grayBase;
    cv::cvtColor(baseImage, grayBase, cv::COLOR_BGR2GRAY);

    //binarisation
    Mat baseBin, targetBin;
    threshold(grayBase, baseBin, 200, 255, THRESH_BINARY_INV);

    //faire disparaitre les petits points sans perdre des picrogrammes
    Mat element1 = getStructuringElement(MORPH_RECT, Size(2, 2));
    morphologyEx(baseBin, baseBin, MORPH_OPEN, element1);

    //dilate
    Mat element2 = getStructuringElement(MORPH_RECT, Size(5, 5));
    morphologyEx(baseBin, baseBin, MORPH_DILATE, element2);

    //dilate
    Mat element3 = getStructuringElement(MORPH_RECT, Size(5, 5));
    morphologyEx(baseBin, baseBin, MORPH_DILATE, element3);

    //dilate
    Mat element4 = getStructuringElement(MORPH_RECT, Size(3, 3));
    morphologyEx(baseBin, baseBin, MORPH_DILATE, element4);

    //dilate
    Mat element5 = getStructuringElement(MORPH_RECT, Size(5, 5));
    morphologyEx(baseBin, baseBin, MORPH_DILATE, element5);



    return baseBin;
}

//creation of a method that finds the crosses in a page according to the contour of a cross like I wrote it in the main function
vector<vector<Point>> findCrosses(Mat baseImage, vector<vector<Point>> contours, vector<vector<Point>> contoursCross){
    vector<vector<Point>> crosses;
    int nbcross = 0;
    for(int i = 1; i < contours.size(); i++){
        if(matchShapes(contours[i],contoursCross[0],1,0) <= 0.4){
            drawContours(baseImage, contours, i, Scalar(0, 255, 0), 1);
            nbcross++;
            crosses.push_back(contours[i]);
        }
        else{
            drawContours(baseImage, contours, i, Scalar(0, 0, 255), 1);
        }
    }


    if(nbcross != 2){
        return {};
    }else{
        return crosses;
    }
}

//creation of a method that return a page recalibrated with what I wrote in the main function
Mat recalibrationByRotationPage(Mat baseImage, vector<vector<Point>> crosses){
    if(crosses.size() != 2){
        return baseImage;
    }
    vector<Point2f> barycenters;
    for(int i = 0; i < crosses.size(); i++){
        Moments m = moments(crosses[i], true);
        Point2f center(m.m10/m.m00, m.m01/m.m00);
        barycenters.push_back(center);
    }

    //draw a line going through the barycenters
//    for(int i = 0; i < barycenters.size(); i++){
//        for(int j = i+1; j < barycenters.size(); j++){
//            line(baseImage, barycenters[i], barycenters[j], Scalar(0, 0, 255), 1);
//        }
//    }
    imshow("baseImage", baseImage);

    // Calculate the slope of the line between the barycenters
    Point2f p1 = barycenters[0];
    Point2f p2 = barycenters[1];

//    cout << "p1: " << p1 << endl;
//    cout << "p2: " << p2 << endl;


    float slope = (p2.y - p1.y) / (p2.x - p1.x);

    // Calculate the angle with respect to the horizontal axis
    float angle = atan(slope) * 180.0 / CV_PI;

//    cout << "angle: " << angle << endl;

    // Adjust the angle to make it -54 degrees
    float angleDifference;
    if(angle > 0){
        angleDifference = -54.7907 - angle + 180;
    }else{
        angleDifference = -54.7907 - angle;
    }


    // Rotate the entire image around its center
    Point2f center(baseImage.cols / 2, baseImage.rows / 2);
    Mat rotationMatrix = getRotationMatrix2D(center, angleDifference, 1.0);
    Mat rotated;
    warpAffine(baseImage, rotated, rotationMatrix, baseImage.size());


    return rotated;
}

Mat recalibrationByTranslationPage(Mat baseImage, vector<vector<Point>> crosses){
    //Typical barycenters
    Point2f p1Good(256.78, 3236.33);
    Point2f p2Good(2206.77, 473.001);

    if(crosses.size() != 2){
        cout << "crosses.size() != 2" << endl;
        return baseImage;
    }
    vector<Point2f> barycenters;
    for(int i = 0; i < crosses.size(); i++){
        Moments m = moments(crosses[i], true);
        Point2f center(m.m10/m.m00, m.m01/m.m00);
        barycenters.push_back(center);
    }

//    //draw a line going through the barycenters
//    for(int i = 0; i < barycenters.size(); i++){
//        for(int j = i+1; j < barycenters.size(); j++){
//            line(baseImage, barycenters[i], barycenters[j], Scalar(0, 0, 255), 1);
//        }
//    }
    imshow("baseImage", baseImage);

    // Calculate the slope of the line between the barycenters
    Point2f p1 = barycenters[0];
    Point2f p2 = barycenters[1];

//    cout << "p1: " << p1 << endl;
//    cout << "p2: " << p2 << endl;

    // Create a matrix of points for the transformation (p1, p2, and the center of the image)
    vector<Point2f> fromPoints ;
    vector<Point2f> toPoints ;

    fromPoints.push_back(p1);
    fromPoints.push_back(p2);
    fromPoints.push_back(Point2f(p1.x , p2.y));

    toPoints.push_back(p1Good);
    toPoints.push_back(p2Good);
    toPoints.push_back(Point2f(p1Good.x, p2Good.y));

    // Calculate the affine transformation matrix
    Mat transformationMatrix = getAffineTransform(fromPoints, toPoints);

    // Apply the transformation to the entire image
    Mat transformedImage;
    warpAffine(baseImage, transformedImage, transformationMatrix, baseImage.size());

    return transformedImage;
}

static double calculateAngle(Point pt1, Point pt2, Point pt0) {
    double dx1 = pt1.x - pt0.x;
    double dy1 = pt1.y - pt0.y;
    double dx2 = pt2.x - pt0.x;
    double dy2 = pt2.y - pt0.y;
    return (dx1 * dx2 + dy1 * dy2) / sqrt((dx1 * dx1 + dy1 * dy1) * (dx2 * dx2 + dy2 * dy2) + 1e-10);
}

vector<string> extractSquareContents(const Mat& image, const vector<vector<Point>>& squares, string base_name) {
    int rows = 7; // Nombre de carrés dans une rangée
    int cols = 5; // Nombre de carrés dans une colonne
    vector<string> res;
    Size squareSize(image.cols / rows, image.rows / cols);

    for (int i = squares.size() - 1; i >= 0; --i) {
        Rect squareRect = boundingRect(squares[i]);
        Mat squareImage = image(squareRect);

        // Calculer les indices de rangée et de colonne dans l'ordre inverse
        int rowIdx = (squares.size() - 1 - i) / cols + 1;
        int colIdx = (squares.size() - 1 - i) % cols + 1;
        string packageName = base_name + "row" + to_string(rowIdx) + "_col" + to_string(colIdx) + ".png";

        // Enregistrer le contenu du carré comme un package
        imwrite(packageName, squareImage);

        // Enregistrer le nom de l'image
        res.push_back(to_string(rowIdx) + "_" + to_string(colIdx));
    }

    return res;
}

static int findMinimum(int a, int b, int c, int d){
    int min1 = MIN(a, b);
    int min2 = MIN(c, d);
    return MIN(min1, min2);
}

static int findMaximum(int a, int b, int c, int d){
    int m1 = MAX(a, b);
    int m2 = MAX(c, d);
    return MAX(m1, m2);
}

static void eliminateExtraSquares(vector<Point>& approx, int& toKeep){
    int minY = findMinimum(approx[0].y, approx[1].y, approx[2].y, approx[3].y);
    int maxY = findMaximum(approx[0].y, approx[1].y, approx[2].y, approx[3].y);
    int minX = findMinimum(approx[0].x, approx[1].x, approx[2].x, approx[3].x);
    int maxX = findMaximum(approx[0].x, approx[1].x, approx[2].x, approx[3].x);

    if ((maxX - minX) > 400 || (maxY - minY) > 400) {
        toKeep = 0;
    }
    if ((maxX - minX) < 200 || (maxY - minY) < 200) {
        toKeep = 0;
    }
}

void detectSquares(const Mat& image, vector<vector<Point>>& squares) {
    squares.clear();

    Mat gray, blurred, edges;
    cvtColor(image, gray, COLOR_BGR2GRAY);
    GaussianBlur(gray, blurred, Size(5, 5), 0);
    Canny(blurred, edges, 50, 150);

    vector<vector<Point>> contours;
    findContours(edges, contours, RETR_LIST, CHAIN_APPROX_SIMPLE);

    vector<Point> approx;
    for (size_t i = 0; i < contours.size(); i++) {
        approxPolyDP(contours[i], approx, arcLength(contours[i], true) * 0.02, true);

        if (approx.size() == 4 &&
            fabs(contourArea(approx)) > 1000 &&
            isContourConvex(approx)) {
            double maxCosine = 0;
            for (int j = 2; j < 5; j++) {
                double cosine = fabs(calculateAngle(approx[j % 4], approx[j - 2], approx[j - 1]));
                maxCosine = max(maxCosine, cosine);
            }
            int toAdd = 1;
            if (maxCosine < 0.1) {
                for (int i = 0; i < squares.size(); i++) {
                    for (int j = 0; j < 4; j++) {
                        if (sqrt(pow(squares[i][j].x - approx[j].x, 2)) < 150 &&
                            sqrt(pow(squares[i][j].y - approx[j].y, 2)) < 150) {
                            toAdd = 0;
                        }

                    }
                }
            }
            eliminateExtraSquares(approx, toAdd);
            if (toAdd == 1) {
//                cout << "approx: " << approx << "\n";
                squares.push_back(approx);
            }
        }
    }
}

Mat doNormalisationIcon(Mat imIcon){

    // Convertir les images en niveaux de gris
    cv::Mat grayIcon;
    cv::cvtColor(imIcon, grayIcon, cv::COLOR_BGR2GRAY);

    //binarisation
    Mat imIconBin;
    threshold(grayIcon, imIconBin, 170, 255, THRESH_BINARY_INV);

    //close
    Mat element5 = getStructuringElement(MORPH_RECT, Size(4, 4));
    morphologyEx(imIconBin, imIconBin, MORPH_CLOSE, element5);

    //dilate
    Mat element = getStructuringElement(MORPH_RECT, Size(15, 15));
    morphologyEx(imIconBin, imIconBin, MORPH_DILATE, element);

    imshow("imIconBin", imIconBin);
    return imIconBin;
}

Mat doNormalisationSize(Mat size){

    // Convertir les images en niveaux de gris
    cv::Mat graySize;
    cv::cvtColor(size, graySize, cv::COLOR_BGR2GRAY);

    //binarisation
    Mat imSizeBin;
    threshold(graySize, imSizeBin, 170, 255, THRESH_BINARY_INV);

    //close
    Mat element5 = getStructuringElement(MORPH_RECT, Size(4, 4));
    morphologyEx(imSizeBin, imSizeBin, MORPH_CLOSE, element5);

    //dilate
    Mat element = getStructuringElement(MORPH_RECT, Size(12, 12));
    morphologyEx(imSizeBin, imSizeBin, MORPH_DILATE, element);

    imshow("imIconBin", imSizeBin);
    return imSizeBin;
}

string matchingIconsTemplate(Mat iconFromPage, map<string, Mat> &iconsRef, int currIconFromPage){
    Mat iconFromPageNorm = doNormalisationIcon(iconFromPage);
    for(auto iconRef : iconsRef){
        Mat iconRefNorm = doNormalisationIcon(iconRef.second);
        Mat result;
        matchTemplate(iconFromPageNorm, iconRefNorm, result, TM_CCOEFF_NORMED);
        double minVal, maxVal;
        Point minLoc, maxLoc;
        minMaxLoc(result, &minVal, &maxVal, &minLoc, &maxLoc);
        if(maxVal > 0.8){
            imshow("iconFromPage", iconFromPage);
            printf("icon%d : shape trouvé : %s\n", currIconFromPage+1 ,iconRef.first.c_str());
            return iconRef.first;
        }
    }
    return "shape not found";
}

string matchingSizeTemplate(Mat sizeMat, map<string, Mat> &sizesRef, int currIconFromPage){
    Mat sizeFromPageNorm = doNormalisationSize(sizeMat);
    for(auto sizeRef : sizesRef){
        Mat sizeRefNorm = doNormalisationSize(sizeRef.second);
        Mat result;
        matchTemplate(sizeFromPageNorm, sizeRefNorm, result, TM_CCOEFF_NORMED);
        double minVal, maxVal;
        Point minLoc, maxLoc;
        minMaxLoc(result, &minVal, &maxVal, &minLoc, &maxLoc);
        if(maxVal > 0.5){
            //imshow("iconFromPage", sizeMat);
            printf("icon%d : size trouvé : %s\n", currIconFromPage+1 , sizeRef.first.c_str());
            return sizeRef.first;
        }
    }
    return "unknown";
}

bool haveT(Mat numberPage){
    Mat numberPageNorm = doNormalisationSize(numberPage); //faire une autre normalisation
    Mat T = imread("../T.png");
    if(T.data == nullptr){
        cerr << "Image not found: "<< "T" << endl;
        waitKey(0);
        //system("pause");
        exit(EXIT_FAILURE);
    }
    Mat TNorm = doNormalisationSize(T); // pareil
    Mat result;
    matchTemplate(numberPageNorm, TNorm, result, TM_CCOEFF_NORMED);
    double minVal, maxVal;
    Point minLoc, maxLoc;
    minMaxLoc(result, &minVal, &maxVal, &minLoc, &maxLoc);
    if(maxVal > 0.5){
        printf("T dans numero de page");
        return true;
    }
    return false;
}

void findSize(Mat image, vector<string>& tailleIcons){
    Mat numberPage = image(Rect (200, 620, 400, 100));

    map<string, Mat> sizeRef;
    Mat small = imread("../small.png");
    if(small.data == nullptr){
        cerr << "Image not found: "<< "small" << endl;
        waitKey(0);
        //system("pause");
        exit(EXIT_FAILURE);
    }
    sizeRef["small"] = small;

    Mat medium = imread("../medium.png");
    if(medium.data == nullptr){
        cerr << "Image not found: "<< "medium" << endl;
        waitKey(0);
        //system("pause");
        exit(EXIT_FAILURE);
    }
    sizeRef["medium"] = medium;

    Mat large = imread("../large.png");
    if(large.data == nullptr){
        cerr << "Image not found: "<< "large" << endl;
        waitKey(0);
        //system("pause");
        exit(EXIT_FAILURE);
    }
    sizeRef["large"] = large;

    vector<Mat> matSize;
    Mat imSize1 = image(Rect (210, 900, 250, 90));
    matSize.push_back(imSize1);
    imshow("icon1 taille", imSize1);
    Mat imSize2 = image(Rect (210, 1240, 250, 90));
    matSize.push_back(imSize2);
    imshow("icon2 taille", imSize2);
    Mat imSize3 = image(Rect (210, 1590, 250, 90));
    matSize.push_back(imSize3);
    imshow("icon3 taille", imSize3);
    Mat imSize4 = image(Rect (210, 1960, 250, 90));
    matSize.push_back(imSize4);
    imshow("icon4 taille", imSize4);
    Mat imSize5 = image(Rect (210, 2280, 250, 90));
    matSize.push_back(imSize5);
    imshow("icon5 taille", imSize5);
    Mat imSize6 = image(Rect (210, 2650, 250, 90));
    matSize.push_back(imSize6);
    imshow("icon6 taille", imSize6);
    Mat imSize7 = image(Rect (210, 3000, 250, 90));
    matSize.push_back(imSize7);
    imshow("icon7 taille", imSize7);
    if(!haveT(numberPage)){
        for(int i = 0; i<7; i++){
           tailleIcons[i] = matchingSizeTemplate(matSize[i], sizeRef, i);
        }
    }
}

vector<string> saveIcons(Mat &image, string base_name) {
    vector<vector<Point>> squares;
    detectSquares(image, squares);

    Mat drawnSquares = image.clone();
    for (size_t i = 0; i < squares.size(); i++) {
        const Point* p = &squares[i][0];
        int n = (int)squares[i].size();
        polylines(drawnSquares, &p, &n, 1, true, Scalar(0, 255, 0), 3, LINE_AA);
    }

    double scale = 0.3;
    Mat resizedImage;
    resize(drawnSquares, resizedImage, Size(), scale, scale);

    imshow(windowName, resizedImage);

    return extractSquareContents(image, squares, base_name);
}

int writeIcon(string base_name,
              string icon_name,
              string icon_size,
              string iconLocation){

    // modif row
    string icon_row = iconLocation.substr(0, 1);
    // modif col
    string icon_column = iconLocation.erase(0, 2);
    // modif nom du fichier
    string icon_file_name = base_name + "row" + icon_row + "_col" + icon_column + ".txt";

    // modif scripteur id
    string token1 = base_name.substr(0, 16);
    string scripter_id = token1.erase(0, 14);
    // modif form id
    string token2 = base_name.erase(0, 17);
    string form_id = base_name.substr(0, 4);

    FILE *fichier;  // Déclaration d'un pointeur de fichier

    // Ouvrir le fichier en mode écriture ("w" pour write)
    fichier = fopen(icon_file_name.c_str(), "w");

    // Vérifier si le fichier a été ouvert avec succès
    if (fichier == NULL) {
        printf("Impossible d'ouvrir le fichier.\n");
        return 1;  // Terminer le programme avec un code d'erreur
    }

    // Écrire du texte dans le fichier
    fprintf(fichier, "Name : %s\n", icon_name.c_str());
    fprintf(fichier, "Size : %s\n", icon_size.c_str());
    fprintf(fichier, "Scripter : %s\n", scripter_id.c_str());
    fprintf(fichier, "Form id : %s\n", form_id.c_str());
    fprintf(fichier, "Row : %s\n", icon_row.c_str());
    fprintf(fichier, "Column : %s\n", icon_column.c_str());

    // Fermer le fichier
    fclose(fichier);

        return 0;
}

void analysePage(string imName) {

    cout << "" << endl;
    cout << "-------- page traitée : " + imName + " --------" << endl;


    // calibration de la page

    //Finding the contours of a cross
    Mat imCross = imread("../Croix2.png");
    if(imCross.data == nullptr){
        cerr << "Image not found: "<< "Croix2" << endl;
        waitKey(0);
        //system("pause");
        exit(EXIT_FAILURE);
    }

    Mat imCrossBin = doNormalisationCross(imCross);

    vector<vector<Point>> contoursCross;
    findContours(imCrossBin,contoursCross,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);


    // image a analyser
//    string imName = "../donnees/donnees/s01_0002.png";
//    string imName = "../NicIcon/w000-scans/00010.png";
    //string imName = "../NicIcon/w001-scans/00100.png";
    Mat image = imread(imName);
    if(image.data == nullptr){
        cerr << "Image not found: "<< imName << endl;
        waitKey(0);
        //system("pause");
        exit(EXIT_FAILURE);
    }

    // Recalibration of a page with contours and shapes
    Mat baseBin = doNormalisation(image);

    //container of lines
    vector<vector<Point>> contours;
    vector<Vec2f> lines;


    findContours(baseBin, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

    vector<vector<Point>> crosses = findCrosses(baseBin, contours, contoursCross);


    Mat translated = recalibrationByTranslationPage(image, crosses);

    imshow("translated", translated);
    imwrite("../translated.jpg", translated);

    Mat translatedBin = doNormalisation(translated);

    vector<vector<Point>> contours2;
    findContours(translatedBin, contours2, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    vector<vector<Point>> crosses2 = findCrosses(translated, contours2, contoursCross);

    Mat rotated = recalibrationByRotationPage(translated, crosses2);

    imshow("rotated", rotated);
    imwrite("../rotated.jpg", rotated);


// analyse de la page

    //creation de la base de references
    // image 1 contenant les icons de reference
    string imName1 = "../s01_0001.png";
    Mat imRef1 = imread(imName1);
    if(imRef1.data == nullptr){
        cerr << "Image not found: "<< imName1 << endl;
        waitKey(0);
        //system("pause");
        exit(EXIT_FAILURE);
    }

    // image 2 contenant les icons de reference
    string imName2 = "../s01_0002.png";
    Mat imRef2 = imread(imName2);
    if(imRef2.data == nullptr){
        cerr << "Image not found: "<< imName2 << endl;
        waitKey(0);
        //system("pause");
        exit(EXIT_FAILURE);
    }

    // vector of images
    map<string, Mat> iconsRef;
    iconsRef["Accident"] = imRef1(Rect (250, 800, 200, 200));
    iconsRef["Bomb"] = imRef1(Rect (250, 1125, 200, 200));
    iconsRef["Car"] = imRef1(Rect (250, 1450, 200, 200));
    iconsRef["Casualty"] = imRef1(Rect (250, 1800, 200, 200));
    iconsRef["Electricity"] = imRef1(Rect (250, 2125, 200, 200));
    iconsRef["Fire"] = imRef1(Rect (250, 2450, 200, 200));
    iconsRef["Fire_brigade"] = imRef1(Rect (250, 2800, 200, 200));
    iconsRef["Gas"] = imRef2(Rect (250, 800, 200, 200));
    iconsRef["Injury"] = imRef2(Rect (250, 1125, 200, 200));
    iconsRef["Paramedics"] = imRef2(Rect (250, 1450, 200, 200));
    iconsRef["Person"] = imRef2(Rect (250, 1800, 200, 200));
    iconsRef["Police"] = imRef2(Rect (250, 2125, 200, 200));
    iconsRef["Road_block"] = imRef2(Rect (250, 2450, 200, 200));
    iconsRef["Flood"] = imRef2(Rect (250, 2800, 200, 200));

    //extract icons from page (gap = 325)
    vector<Mat> iconsFromPage;
    Mat matIcon1 = image(Rect (250, 800, 200, 200));
    iconsFromPage.push_back(matIcon1);
    Mat matIcon2 = image(Rect (250, 1125, 200, 200));
    iconsFromPage.push_back(matIcon2);
    Mat matIcon3 = image(Rect (250, 1450, 200, 200));
    iconsFromPage.push_back(matIcon3);
    Mat matIcon4 = image(Rect (250, 1800, 200, 200));
    iconsFromPage.push_back(matIcon4);
    Mat matIcon5 = image(Rect (250, 2125, 200, 200));
    iconsFromPage.push_back(matIcon5);
    Mat matIcon6 = image(Rect (250, 2450, 200, 200));
    iconsFromPage.push_back(matIcon6);
    Mat matIcon7 = image(Rect (250, 2800, 200, 200));
    iconsFromPage.push_back(matIcon7);
    imshow("matIcon1", matIcon1);
    imshow("matIcon2", matIcon2);
    imshow("matIcon3", matIcon3);
    imshow("matIcon4", matIcon4);
    imshow("matIcon5", matIcon5);
    imshow("matIcon6", matIcon6);
    imshow("matIcon7", matIcon7);

    //analyse des icons de debut de ligne
    vector<string> nomIcons(7);
    for(int i = 0; i<7; i++){
        nomIcons[i] = matchingIconsTemplate(iconsFromPage[i], iconsRef, i);
    }
    cout << "analyse des icons finie" << endl;

    // definition du nom des fichiers
    // supprimer la fin du nom
    int pos1 = imName.rfind('.');
    std::string token1 = imName.substr(0, pos1);
    // supprimer le debut du nom
    int pos2 = token1.rfind('s');
    std::string token2 = token1.erase(0, pos2);
    string base_name = "../resultats/" + token2 + "_";


    // taille des icons de la page
    vector<string> tailleIcons(7);
    findSize(image, tailleIcons);


    // decoupe et enregistrement des icons dessines
    vector<string> iconLocation = saveIcons(image, base_name);
    cout << "images des icons exportees" << endl;


    // ecriture des resultats de l'analyse
    for(int i = 0; i<7; i++){
        for(int j = i *5; j<i*5 + 5; j++){
            cout << "le nom de l'icon : " << nomIcons[i] << " pour la page : " << iconLocation[j] << endl;
            writeIcon(base_name, nomIcons[i], tailleIcons[i], iconLocation[j]);
        }
    }
    /*
     * for (int i = 0; i < 7; i++) {
    cout << "le nom de l'icône : " << nomIcons[i] << " pour la page : " << iconLocation[i] << endl;
    writeIcon(base_name, nomIcons[i], tailleIcons[i], iconLocation[i]);
}
     */
    cout << "informations sur les icons exportees" << endl;
}

int main () {

    // recuperation de tous les fichiers du repertoire voulu : "../NicIcon/w000-scans" ou

    // Répertoire à parcourir
    string repertoire = "../donnees/donnees";

    // Liste pour stocker les fichiers
    vector<string> fichiers;

    // Ouverture du répertoire
    DIR* repertoire_ouvert = opendir(repertoire.c_str());
    if (repertoire_ouvert == nullptr) {
        std::cerr << "Erreur lors de l'ouverture du repertoire" << std::endl;
        return 1;
    }

    // Parcours des fichiers du répertoire
    struct dirent* fichier;
    while ((fichier = readdir(repertoire_ouvert)) != nullptr) {
        string repertoireNom = "../donnees/donnees/";
        // Si le fichier est un fichier
        if (fichier->d_type == DT_REG) {
            // Ajout du fichier à la liste
            string name(fichier->d_name);
            fichiers.push_back(repertoireNom + name);
        }
    }

    // Fermeture du répertoire
    closedir(repertoire_ouvert);


    // analyse des pages
    for (int i = 0; i <fichiers.size(); ++i) {
        analysePage(fichiers[i]);
    }

    cout << "analyse des " + to_string(fichiers.size()) + " fichiers terminee" << endl;

    waitKey(0);

    return EXIT_SUCCESS;


}