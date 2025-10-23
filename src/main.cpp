////
//// Created by adrienne on 08/01/24.
////
//
//#include <iostream>
//using namespace std;
//
//#include "opencv2/imgproc.hpp"
//#include "opencv2/highgui.hpp"
//#include <opencv2/core.hpp>
//using namespace cv;
//
//#include <map>
//#include <string>
//#include <filesystem>
//#include <list>
//#include <dirent.h>
//
//
//void analysePage(string imName) {
//
//    cout << "" << endl;
//    cout << "-------- page traitée : " + imName + " --------" << endl;
//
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
//    // image a analyser
////    string imName = "../donnees/donnees/s01_0002.png";
////    string imName = "../NicIcon/w000-scans/00010.png";
//    //string imName = "../NicIcon/w001-scans/00100.png";
//    Mat image = imread(imName);
//    if(image.data == nullptr){
//        cerr << "Image not found: "<< imName << endl;
//        waitKey(0);
//        //system("pause");
//        exit(EXIT_FAILURE);
//    }
//
//    // Recalibration of a page with contours and shapes
//    Mat baseBin = doNormalisation(image);
//
//    //container of lines
//    vector<vector<Point>> contours;
//    vector<Vec2f> lines;
//
//
//    findContours(baseBin, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
//
//    vector<vector<Point>> crosses = findCrosses(baseBin, contours, contoursCross);
//
//
//    Mat translated = recalibrationByTranslationPage(image, crosses);
//
//    imshow("translated", translated);
//    imwrite("../translated.jpg", translated);
//
//    Mat translatedBin = doNormalisation(translated);
//
//    vector<vector<Point>> contours2;
//    findContours(translatedBin, contours2, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
//    vector<vector<Point>> crosses2 = findCrosses(translated, contours2, contoursCross);
//
//    Mat rotated = recalibrationByRotationPage(translated, crosses2);
//
//    imshow("rotated", rotated);
//    imwrite("../rotated.jpg", rotated);
//
//
//// analyse de la page
//
//    //creation de la base de references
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
//    //extract icons from page (gap = 325)
//    vector<Mat> iconsFromPage;
//    Mat matIcon1 = image(Rect (250, 800, 200, 200));
//    iconsFromPage.push_back(matIcon1);
//    Mat matIcon2 = image(Rect (250, 1125, 200, 200));
//    iconsFromPage.push_back(matIcon2);
//    Mat matIcon3 = image(Rect (250, 1450, 200, 200));
//    iconsFromPage.push_back(matIcon3);
//    Mat matIcon4 = image(Rect (250, 1800, 200, 200));
//    iconsFromPage.push_back(matIcon4);
//    Mat matIcon5 = image(Rect (250, 2125, 200, 200));
//    iconsFromPage.push_back(matIcon5);
//    Mat matIcon6 = image(Rect (250, 2450, 200, 200));
//    iconsFromPage.push_back(matIcon6);
//    Mat matIcon7 = image(Rect (250, 2800, 200, 200));
//    iconsFromPage.push_back(matIcon7);
//    imshow("matIcon1", matIcon1);
//    imshow("matIcon2", matIcon2);
//    imshow("matIcon3", matIcon3);
//    imshow("matIcon4", matIcon4);
//    imshow("matIcon5", matIcon5);
//    imshow("matIcon6", matIcon6);
//    imshow("matIcon7", matIcon7);
//
//    //analyse des icons de debut de ligne
//    vector<string> nomIcons(7);
//    for(int i = 0; i<7; i++){
//        nomIcons[i] = matchingIconsTemplate(iconsFromPage[i], iconsRef, i);
//    }
//    cout << "analyse des icons finie" << endl;
//
//    // definition du nom des fichiers
//// supprimer la fin du nom
//    int pos1 = imName.rfind('.');
//    string token1 = imName.substr(0, pos1);
//    // supprimer le debut du nom
////    int pos2 = token1.rfind('s');
////    std::string token2 = token1.erase(0, pos2);
////    string base_name = "../resultats/" + token2 + "_";
////    int pos2 = token1.rfind('s');
//    string token2 = token1.erase(0, 22);
//    string base_name = "../resultats/" + token2 + "_";
//
//
//    // taille des icons de la page
//    vector<string> tailleIcons(7);
//    findSize(image, tailleIcons);
//
//
//    // decoupe et enregistrement des icons dessines
//    vector<string> iconLocation = saveIcons(image, base_name);
//    cout << "images des icons exportees" << endl;
//
//
//    // ecriture des resultats de l'analyse
//    for(int i = 0; i<7; i++){
//        for(int j = 0; j<iconLocation.size(); j++){
//            writeIcon(base_name, nomIcons[i], tailleIcons[i], iconLocation[j]);
//        }
//    }
//    cout << "informations sur les icons exportees" << endl;
//}
//
//
//int main(){
//    // recuperation de tous les fichiers du repertoire voulu : "../NicIcon/w000-scans" ou
//
//    // Répertoire à parcourir
//    string repertoire = "../NicIcon/w000-scans";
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
//        // Si le fichier est un fichier
//        if (fichier->d_type == DT_REG) {
//            // Ajout du fichier à la liste
//            fichiers.push_back(fichier->d_name);
//        }
//    }
//
//    // Fermeture du répertoire
//    closedir(repertoire_ouvert);
//
//
//    // analyse des pages
//    for (int i = 0; i <fichiers.size(); ++i) {
//        analysePage("../NicIcon/w000-scans/" + fichiers[i]);
//    }
//
//    cout << "analyse des " + to_string(fichiers.size()) + " fichiers terminee" << endl;
//
//    waitKey(0);
//
//    return EXIT_SUCCESS;
//
//}