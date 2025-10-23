//////
////// Created by adrienne on 02/01/24.
//////
////
////#include <iostream>
////using namespace std;
////#include <map>
////#include <string>
////#include <stdio.h>
////
////#include "opencv2/imgproc.hpp"
////#include "opencv2/highgui.hpp"
////using namespace cv;
////#include <opencv2/core.hpp>
////#include <opencv2/dnn.hpp>
////
////
////int main(){
//////
//////    // Ecrire dans le fichier
//////
//////    char icon_file_name[30];  // Assurez-vous que la taille est suffisamment grande
//////    char *base_name;
//////    char *icon_name;
//////    char *icon_size;
//////    int scripter_id;
//////    int form_id;
//////    int icon_column;
//////    int icon_row;
//////
//////    // Utilisez snprintf pour concaténer la chaîne
//////    snprintf(icon_file_name, sizeof(icon_file_name), "%s.txt", base_name);
//////
//////
//////    FILE *fichier;  // Déclaration d'un pointeur de fichier
//////
//////    // Ouvrir le fichier en mode écriture ("w" pour write)
//////    fichier = fopen(icon_file_name, "w");
//////
//////    // Vérifier si le fichier a été ouvert avec succès
//////    if (fichier == NULL) {
//////        printf("Impossible d'ouvrir le fichier.\n");
//////        return 1;  // Terminer le programme avec un code d'erreur
//////    }
//////
//////    // Écrire du texte dans le fichier
//////    fprintf(fichier, "Name : %s\n", icon_name);
//////    fprintf(fichier, "Size : %s\n", icon_size);
//////    fprintf(fichier, "Scripter : %d\n", scripter_id);
//////    fprintf(fichier, "Form id : %d\n", form_id);
//////    fprintf(fichier, "Row : %d\n", icon_row);
//////    fprintf(fichier, "Column : %d\n", icon_column);
//////
//////    // Fermer le fichier
//////    fclose(fichier);
////
////
////
////
////
////    string imName = "../s01_0001.png";
////    Mat im = imread(imName);
////    if(im.data == nullptr){
////        cerr << "Image not found: "<< imName << endl;
////        waitKey(0);
////        //system("pause");
////        exit(EXIT_FAILURE);
////    }
////
////
////
//////
////    //size of the seven icon of the page
////    string size1="unknown";
////    string size2="unknown";
////    string size3="unknown";
////    string size4="unknown";
////    string size5="unknown";
////    string size6="unknown";
////    string size7="unknown";
////
////    //region of interest number of page
////    Mat numberPage = im(Rect (200, 620, 400, 100));
////    imshow("number  page", numberPage);
////
////    //Binarisation
////    cv::Mat gray_image;
////    cv::cvtColor(numberPage, gray_image, cv::COLOR_BGR2GRAY);
////    cv::threshold(gray_image, gray_image, 127, 255, cv::THRESH_BINARY);
////
////    tesseract::TessBaseAPI tess;
////    tess.Init(".", "eng");
////    tess.SetImage(gray_image.data, gray_image.cols, gray_image.rows, gray_image.channels());
////    std::string text = tess.GetUTF8Text();
////
////    if(!text.find("T")){
////        Mat imSize1 = im(Rect (250, 900, 200, 100));
////        imshow("icon1 taille", imSize1);
////        Mat imSize2 = im(Rect (250, 1225, 200, 100));
////        imshow("icon2 taille", imSize2);
////        Mat imSize3 = im(Rect (250, 1550, 200, 100));
////        imshow("icon3 taille", imSize3);
////        Mat imSize4 = im(Rect (250, 1900, 200, 100));
////        imshow("icon4 taille", imSize4);
////        Mat imSize5 = im(Rect (250, 2225, 200, 100));
////        imshow("icon5 taille", imSize5);
////        Mat imSize6 = im(Rect (250, 2550, 200, 100));
////        imshow("icon6 taille", imSize6);
////        Mat imSize7 = im(Rect (250, 2900, 200, 100));
////        imshow("icon7 taille", imSize7);
////
////        cv::Mat gray_image_size1;
////        cv::cvtColor(imSize1, gray_image_size1, cv::COLOR_BGR2GRAY);
////        cv::threshold(gray_image_size1, gray_image_size1, 127, 255, cv::THRESH_BINARY);
////        std::vector<std::vector<cv::Point>> contours_size1;
////        cv::findContours(gray_image_size1, contours_size1, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
////
////        cv::Mat gray_image_size2;
////        cv::cvtColor(imSize2, gray_image_size2, cv::COLOR_BGR2GRAY);
////        cv::threshold(gray_image_size2, gray_image_size2, 127, 255, cv::THRESH_BINARY);
////        std::vector<std::vector<cv::Point>> contours_size2;
////        cv::findContours(gray_image_size2, contours_size2, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
////
////        cv::Mat gray_image_size3;
////        cv::cvtColor(imSize3, gray_image_size3, cv::COLOR_BGR2GRAY);
////        cv::threshold(gray_image_size3, gray_image_size3, 127, 255, cv::THRESH_BINARY);
////        std::vector<std::vector<cv::Point>> contours_size3;
////        cv::findContours(gray_image_size3, contours_size3, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
////
////        cv::Mat gray_image_size4;
////        cv::cvtColor(imSize4, gray_image_size4, cv::COLOR_BGR2GRAY);
////        cv::threshold(gray_image_size4, gray_image_size4, 127, 255, cv::THRESH_BINARY);
////        std::vector<std::vector<cv::Point>> contours_size4;
////        cv::findContours(gray_image_size4, contours_size4, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
////
////        cv::Mat gray_image_size5;
////        cv::cvtColor(imSize5, gray_image_size5, cv::COLOR_BGR2GRAY);
////        cv::threshold(gray_image_size5, gray_image_size5, 127, 255, cv::THRESH_BINARY);
////        std::vector<std::vector<cv::Point>> contours_size5;
////        cv::findContours(gray_image_size5, contours_size5, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
////
////        cv::Mat gray_image_size6;
////        cv::cvtColor(imSize6, gray_image_size6, cv::COLOR_BGR2GRAY);
////        cv::threshold(gray_image_size6, gray_image_size6, 127, 255, cv::THRESH_BINARY);
////        std::vector<std::vector<cv::Point>> contours_size6;
////        cv::findContours(gray_image_size6, contours_size6, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
////
////        cv::Mat gray_image_size7;
////        cv::cvtColor(imSize7, gray_image_size7, cv::COLOR_BGR2GRAY);
////        cv::threshold(gray_image_size7, gray_image_size7, 127, 255, cv::THRESH_BINARY);
////        std::vector<std::vector<cv::Point>> contours_size7;
////        cv::findContours(gray_image_size7, contours_size7, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
////
////        tess.SetImage(gray_image_size1.data, gray_image.cols, gray_image.rows, gray_image.channels());
////        std::string text = tess.GetUTF8Text();
////
////    }
////
////    waitKey(0);
////
////    return EXIT_SUCCESS;
////
////}
//
//#include <iostream>
//using namespace std;
//
//#include "opencv2/imgproc.hpp"
//#include "opencv2/highgui.hpp"
//using namespace cv;
//
//#include <vector>  // To use vectors
//#include <utility> // To use pair
//
//
//string name_sizes[3] = {"large", "medium", "small"};
//
//
//vector<string> detect_sizes(Mat& gray_image, bool show_image) {
//    vector<pair<string, Point>> all_locations; // Vector containing all the locations of the templates (associated with the name of the template)
//
//    unsigned long nb_total = 0;  // To verify there is 7 sizes in the image
//    string folder_path = "../templates_size/"; // Path of the folder containing the templates
//
//
//    // Search each template
//    for (int i = 0; i < 3; i++) {
//        // cout << "looking for : " << name_sizes[i] << endl;
//        Mat image_template = imread(folder_path + name_sizes[i] + ".png");
//        if(image_template.data == nullptr){
//            cout << "Template not found: " << folder_path + name_sizes[i] + ".png" << endl;
//            exit(EXIT_FAILURE);
//        }
//        cvtColor(image_template, image_template, COLOR_BGR2GRAY);
//
//        // Find the template in the image
//        Mat result;
//        matchTemplate(gray_image, image_template, result, TM_CCOEFF_NORMED);
//
//        Mat mask = result > 0.9;
//        // Find all locations above the threshold
//        vector<Point> locations;
//        findNonZero(mask, locations);
//
//        // Loop through each location found from template matching to remove duplicates in locations vector
//        for (int j = 0; j<locations.size(); j++) {
//            for (int k = j+1 ; k < locations.size(); k++) {
//                if (abs(locations[j].x - locations[k].x) < 150 && abs(locations[j].y - locations[k].y) < 150) {
//                    locations.erase(locations.begin() + k);
//                    k--;
//                }
//            }
//        }
//
//        nb_total += locations.size(); // increment the number of sizes found
//
//        // Draw the rectangles
//        if (show_image) {
//            for (const Point_<int>& location : locations) {
//                // Create a rectangle around the detected template in the original image
//                Rect boundingBox(location, Size(image_template.cols, image_template.rows));
//                // Draw the rectangle on the image with different colors for each name
//                if (i == 0) {
//                    rectangle(gray_image, boundingBox, Scalar(255, 0, 0), 5);
//                }
//                else if (i == 1) {
//                    rectangle(gray_image, boundingBox, Scalar(0, 255, 0), 5);
//                }
//                else {
//                    rectangle(gray_image, boundingBox, Scalar(0, 0, 255), 5);
//                }
//            }
//        }
//
//        // Add the locations to the vector containing all the locations with the name of the template
//        for (const Point_<int>& location : locations) {
//            all_locations.emplace_back(name_sizes[i], location);
//        }
//
//    }
//
//    // Show the image
//    if (show_image) {
//        show_reduced_img(gray_image, "Sizes", 4);
//    }
//
//    if(nb_total == 0) {
//        // No images found
//        return {};
//    }
//
//    else
//
//    if (nb_total != 7) {
//        cout << "Error: " << nb_total << " sizes found in the image instead of 7" << endl;
//        return {};
//    }
//
//    else {
//        // Sort all the pairs by the location y in the pair
//        sort(all_locations.begin(), all_locations.end(), [](const pair<string, Point>& left, const pair<string, Point>& right) {
//            return left.second.y < right.second.y;
//        });
//
//        vector<string> return_vector = {"", "", "", "", "", "", ""}; // The vector the function will return
//        for (int i = 0; i < 7; i++) {
//            return_vector[i] = all_locations[i].first;
//        }
//
//        return return_vector;
//    }
//}
