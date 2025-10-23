//#include <iostream>
//using namespace std;
//#include <map>
//#include <string>
//
//#include "opencv2/imgproc.hpp"
//#include "opencv2/highgui.hpp"
//#include <opencv2/core.hpp>
//#include <dirent.h>
//
//using namespace cv;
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
//vector<string> extractSquareContents(const Mat& image, const vector<vector<Point>>& squares, string base_name) {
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
//        string packageName = base_name + "row" + to_string(rowIdx) + "_col" + to_string(colIdx) + ".png";
//
//        // Enregistrer le contenu du carré comme un package
//        imwrite(packageName, squareImage);
//
//        // Enregistrer le nom de l'image
//        res.push_back(to_string(rowIdx) + "_" + to_string(colIdx));
//    }
//
//    return res;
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
////                cout << "approx: " << approx << "\n";
//                squares.push_back(approx);
//            }
//        }
//    }
//}
//
//Mat doNormalisationIcon(Mat imIcon){
//
//    // Convertir les images en niveaux de gris
//    cv::Mat grayIcon;
//    cv::cvtColor(imIcon, grayIcon, cv::COLOR_BGR2GRAY);
//
//    //binarisation
//    Mat imIconBin;
//    threshold(grayIcon, imIconBin, 170, 255, THRESH_BINARY_INV);
//
//    //close
//    Mat element5 = getStructuringElement(MORPH_RECT, Size(4, 4));
//    morphologyEx(imIconBin, imIconBin, MORPH_CLOSE, element5);
//
//    //dilate
//    Mat element = getStructuringElement(MORPH_RECT, Size(15, 15));
//    morphologyEx(imIconBin, imIconBin, MORPH_DILATE, element);
//
//    imshow("imIconBin", imIconBin);
//    return imIconBin;
//}
//
//string matchingIconsTemplate(Mat iconFromPage, map<string, Mat> &iconsRef, int currIconFromPage){
//    Mat iconFromPageNorm = doNormalisationIcon(iconFromPage);
//    for(auto iconRef : iconsRef){
//        Mat iconRefNorm = doNormalisationIcon(iconRef.second);
//        Mat result;
//        matchTemplate(iconFromPageNorm, iconRefNorm, result, TM_CCOEFF_NORMED);
//        double minVal, maxVal;
//        Point minLoc, maxLoc;
//        minMaxLoc(result, &minVal, &maxVal, &minLoc, &maxLoc);
//        if(maxVal > 0.8){
//            imshow("iconFromPage", iconFromPage);
//            printf("icon%d : shape trouvé : %s\n", currIconFromPage ,iconRef.first.c_str());
//            return iconRef.first;
//        }
//    }
//    return "shape not found";
//}
//
//vector<string> saveIcons(const Mat &image, string base_name) {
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
//    imshow(windowName, resizedImage);
//
//    return extractSquareContents(image, squares, base_name);
//}
//
//int writeIcon(string base_name,
//              string icon_name,
//              string icon_size,
//              string iconLocation){
//
//    // modif row
//    string icon_row = iconLocation.substr(0, 1);
//    // modif col
//    string icon_column = iconLocation.erase(0, 2);
//    // modif nom du fichier
//    string icon_file_name = base_name + "row" + icon_row + "_col" + icon_column + ".txt";
//
//    int pos2 = base_name.rfind('/');
//    string token1 = base_name.erase(0, pos2);
//    string token2 = token1.erase(0, 1);
//    int pos4 = base_name.rfind('_');
//    string id = token2.substr(0, pos4-1);
//    // modif scripteur id
//    string token3 = id;
//    string form_id = token3.erase(0, 3);
//    // modif form id
//    string scripter_id= id.substr(0, 3);
//
//    FILE *fichier;  // Déclaration d'un pointeur de fichier
//
//    // Ouvrir le fichier en mode écriture ("w" pour write)
//    fichier = fopen(icon_file_name.c_str(), "w");
//
//    // Vérifier si le fichier a été ouvert avec succès
//    if (fichier == NULL) {
//        printf("Impossible d'ouvrir le fichier.\n");
//        return 1;  // Terminer le programme avec un code d'erreur
//    }
//
//    // Écrire du texte dans le fichier
//    fprintf(fichier, "Name : %s\n", icon_name.c_str());
//    fprintf(fichier, "Size : %s\n", icon_size.c_str());
//    fprintf(fichier, "Scripter : %s\n", scripter_id.c_str());
//    fprintf(fichier, "Form id : %s\n", form_id.c_str());
//    fprintf(fichier, "Row : %s\n", icon_row.c_str());
//    fprintf(fichier, "Column : %s\n", icon_column.c_str());
//
//    // Fermer le fichier
//    fclose(fichier);
//
//    return 0;
//}
//
//Mat doNormalisationCross(Mat imCross){
//
//    // Convertir les images en niveaux de gris
//    cv::Mat grayCross;
//    cv::cvtColor(imCross, grayCross, cv::COLOR_BGR2GRAY);
//
//    //binarisation
//    Mat imCrossBin;
//    threshold(grayCross, imCrossBin, 200, 255, THRESH_BINARY_INV);
//
//    //dilate
//    Mat element = getStructuringElement(MORPH_RECT, Size(5, 5));
//    morphologyEx(imCrossBin, imCrossBin, MORPH_DILATE, element);
//
//
//    return imCrossBin;
//}
//
//void foo(const string &name) {
//
//    // calibration de la page
//
//    //Finding the contours of a cross
//    Mat imCross = imread("../Croix2.png");
//    if(imCross.data == nullptr){
//        cerr << "Image not found: "<< "Croix2" << endl;
//        waitKey(0);
//        //system("pause");
//        exit(EXIT_FAILURE);
//    }
//
//    Mat imCrossBin = doNormalisationCross(imCross);
//
//    vector<vector<Point>> contoursCross;
//    findContours(imCrossBin,contoursCross,RETR_EXTERNAL,CHAIN_APPROX_SIMPLE);
//
//
//
//
//    // image a analyser
////    string imName = "../donnees/donnees/s01_0002.png";
////    string imName = "../NicIcon/00000.png";
//    string imName = name;
//    Mat image = imread(imName);
//    if(image.data == nullptr){
//        cerr << "Image not found: "<< imName << endl;
//        waitKey(0);
//        //system("pause");
//        exit(EXIT_FAILURE);
//    }
//
//    // image 1 contenant les icons de reference
//    string imName1 = "../s01_0001.png";
//    Mat imRef1 = imread(imName1);
//    if(imRef1.data == nullptr){
//        cerr << "Image not found: "<< imName1 << endl;
//        waitKey(0);
//        //system("pause");
//        exit(EXIT_FAILURE);
//    }
//
//    // image 2 contenant les icons de reference
//    string imName2 = "../s01_0002.png";
//    Mat imRef2 = imread(imName2);
//    if(imRef2.data == nullptr){
//        cerr << "Image not found: "<< imName2 << endl;
//        waitKey(0);
//        //system("pause");
//        exit(EXIT_FAILURE);
//    }
//
//
//    // vector of images
//    map<string, Mat> iconsRef;
//    iconsRef["Accident"] = imRef1(Rect (250, 800, 200, 200));
//    iconsRef["Bomb"] = imRef1(Rect (250, 1125, 200, 200));
//    iconsRef["Car"] = imRef1(Rect (250, 1450, 200, 200));
//    iconsRef["Casualty"] = imRef1(Rect (250, 1800, 200, 200));
//    iconsRef["Electricity"] = imRef1(Rect (250, 2125, 200, 200));
//    iconsRef["Fire"] = imRef1(Rect (250, 2450, 200, 200));
//    iconsRef["Fire_brigade"] = imRef1(Rect (250, 2800, 200, 200));
//    iconsRef["Gas"] = imRef2(Rect (250, 800, 200, 200));
//    iconsRef["Injury"] = imRef2(Rect (250, 1125, 200, 200));
//    iconsRef["Paramedics"] = imRef2(Rect (250, 1450, 200, 200));
//    iconsRef["Person"] = imRef2(Rect (250, 1800, 200, 200));
//    iconsRef["Police"] = imRef2(Rect (250, 2125, 200, 200));
//    iconsRef["Road_block"] = imRef2(Rect (250, 2450, 200, 200));
//    iconsRef["Flood"] = imRef2(Rect (250, 2800, 200, 200));
//
////    //extract icons from page (gap = 325)
//    Mat matIcon1 = image(Rect (250, 800, 200, 200));
//    Mat matIcon2 = image(Rect (250, 1125, 200, 200));
//    Mat matIcon3 = image(Rect (250, 1450, 200, 200));
//    Mat matIcon4 = image(Rect (250, 1800, 200, 200));
//    Mat matIcon5 = image(Rect (250, 2125, 200, 200));
//    Mat matIcon6 = image(Rect (250, 2450, 200, 200));
//    Mat matIcon7 = image(Rect (250, 2800, 200, 200));
//    imshow("matIcon1", matIcon1);
//    imshow("matIcon2", matIcon2);
//    imshow("matIcon3", matIcon3);
//    imshow("matIcon4", matIcon4);
//    imshow("matIcon5", matIcon5);
//    imshow("matIcon6", matIcon6);
//    imshow("matIcon7", matIcon7);
//
//
//    //analyse des icons de debut de ligne
//    vector<string> nomIcons;
//    string icon1 = matchingIconsTemplate(matIcon1, iconsRef, 1);
//    nomIcons.push_back(icon1);
//    string icon2 = matchingIconsTemplate(matIcon2, iconsRef, 2);
//    nomIcons.push_back(icon2);
//    string icon3 = matchingIconsTemplate(matIcon3, iconsRef, 3);
//    nomIcons.push_back(icon3);
//    string icon4 = matchingIconsTemplate(matIcon4, iconsRef, 4);
//    nomIcons.push_back(icon4);
//    string icon5 = matchingIconsTemplate(matIcon5, iconsRef, 5);
//    nomIcons.push_back(icon5);
//    string icon6 = matchingIconsTemplate(matIcon6, iconsRef, 6);
//    nomIcons.push_back(icon6);
//    string icon7 = matchingIconsTemplate(matIcon7, iconsRef, 7);
//    nomIcons.push_back(icon7);
//
//    // definition du nom des fichiers
//// supprimer la fin du nom
//    int pos1 = imName.rfind('.');
//    string token1 = imName.substr(0, pos1);
//    // supprimer le debut du nom
//    string token2 = token1.erase(0, 22);
//    string base_name = "../resultats/" + token2 + "_";
//
//    // taille des icons de la page
//    vector<string> tailleIcons;
//    string size1="unknown";
//    string size2="unknown";
//    string size3="unknown";
//    string size4="unknown";
//    string size5="unknown";
//    string size6="unknown";
//    string size7="unknown";
//    tailleIcons.push_back(size1);
//    tailleIcons.push_back(size2);
//    tailleIcons.push_back(size3);
//    tailleIcons.push_back(size4);
//    tailleIcons.push_back(size5);
//    tailleIcons.push_back(size6);
//    tailleIcons.push_back(size7);
//
//    // decoupe et enregistrement des icons dessines
//    vector<string> iconLocation = saveIcons(image, base_name);
//
//
//    // ecriture des resultats de l'analyse
//    for(int i = 0; i<7; i++){
//        for(int j = 0; j<iconLocation.size(); j++){
//            writeIcon(base_name, nomIcons[i], tailleIcons[i], iconLocation[j]);
//        }
//    }
//}
//
//int main (){
//
//    // recuperation de tous les fichiers du repertoire voulu : "../NicIcon/w000-scans" ou
//
//    // Répertoire à parcourir
////    string repertoire = "../NicIcon/w000-scans";
////    string repertoireNom = "../NicIcon/w000-scans/";
//    string repertoire = "../donnees/donnees";
////    string repertoireNom = "../donnees/donnees/";
//
//    // Liste pour stocker les fichiers
//    vector<string> fichiers;
//
//    // Ouverture du répertoire
//    DIR* repertoire_ouvert = opendir(repertoire.c_str());
//    if (repertoire_ouvert == nullptr) {
//        std::cerr << "Erreur lors de l'ouverture du repertoire" << std::endl;
//        return 1;
//    }
//
//    // Parcours des fichiers du répertoire
//    struct dirent* fichier;
//    while ((fichier = readdir(repertoire_ouvert)) != nullptr) {
//        string repertoireNom = "../donnees/donnees/";
//        // Si le fichier est un fichier
//        if (fichier->d_type == DT_REG) {
//            // Ajout du fichier à la liste
//            string name(fichier->d_name);
//            fichiers.push_back(repertoireNom + name);
////            cout<< repertoireNom + name<< endl;
//        }
//    }
//
//    // Fermeture du répertoire
//    closedir(repertoire_ouvert);
//
//
//    // analyse des pages
//    for (int i = 0; i <fichiers.size(); i++) {
//        //foo(fichiers[i]);
//        string imName = "../NicIcon/w000-scans/00000.png";
//        foo(fichiers[i]);
//    }
//
//    cout << "analyse des " + to_string(fichiers.size()) + " fichiers terminee" << endl;
//
//
//
//    waitKey(0);
//
//    return EXIT_SUCCESS;
//}