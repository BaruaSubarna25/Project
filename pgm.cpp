#include <stdexcept>
/** @file
 * Lecture et ecriture d'images en niveau de gris au format PGM
 **/

#include <iostream>
#include <fstream>
#include "image.hpp"
#include "pgm.hpp"
#include <cmath>



ImageGris lirePGM(string source) {
    ifstream pgm;
    pgm.open(source);
    if(!pgm){
        throw runtime_error("Fichier non trouve: "+source);
    }
    string P_ligne;
    pgm >> P_ligne;
    if (P_ligne != "P2"){
       throw runtime_error("Format PGM non supporté");
    }
    int hauteur, largeur;
    int val_max;
    pgm >> largeur >> hauteur;
    pgm >> val_max;
    ImageGris img_gr(hauteur, vector<double>(largeur));
    
    for(int i = 0; i < hauteur; i++){
        for(int j = 0; j < largeur; j++){
            double val;
            pgm >> val;
            img_gr[i][j] = val;
          }
      }
    pgm.close();
    return img_gr;
    
}
//Auteur : Subarna BARUA

void ecrirePGM(ImageGris img, string cible) {
    ofstream out(cible);
    if (!out) {
        throw runtime_error("Impossible de créer le fichier : " + cible);
    }

    int hauteur = img.size();
    int largeur = img[0].size();

    out << "P2\n";
    out << largeur << " " << hauteur << "\n";
    out << 255 << "\n";

    for (int i = 0; i < hauteur; i++) {
        for (int j = 0; j < largeur; j++) {
            int val = round(img[i][j]);
            val = max(0, min(255, val)); 
            out << val << " ";
        }
        out << "\n";
    }
}
//Auteur : Subarna BARUA et Haoran YIN

bool ImageGrisEgal(ImageGris a, ImageGris b, float precision) {
    if (a.size() != b.size())  {
        cout << "Nombre de lignes différent" << endl;
        return false;
    }
    for (int i=0; i<a[0].size(); i++)
        if (a[0].size() != b[i].size()) {
            cout << "Nombre de colonnes différent" << endl;
            return false;
        }
    for (int i=0; i<a.size(); i++)
        for (int j=0; j<a[0].size(); j++)
            if (abs(a[i][j] - b[i][j]) > precision) {
                cout << "Valeur differentes en position " << i << "," << j
             << ": " << a[i][j] << " au lieu de " << b[i][j] << endl;
                return false;
            }
    return true;
}

ImageGris inversePGM(ImageGris img) {
    int hauteur = img.size();
    int largeur = img[0].size();
    int val_max = 255;
    ImageGris img_inv_gr(hauteur, vector<double>(largeur));

    for(int i = 0; i < hauteur; i++){
        for(int j = 0; j < largeur; j++){
            img_inv_gr[i][j] = val_max - (img[i][j]);
        }
    }
    return img_inv_gr;
}
//Auteur : Subarna BARUA et Haoran YIN

