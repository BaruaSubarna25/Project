#include <stdexcept>
/** @file
 * Filtres de Sobel
 **/
#include <cmath>
#include <vector>
#include <iostream>
#include <fstream>
using namespace std;

/** Structure de donnee pour representer une image en teintes de gris **/
typedef vector<vector<double> > ImageGris;



/** Infrastructure minimale de test **/
#define CHECK(test) if (!(test)) cerr << "Test failed in file " << __FILE__ << " line " << __LINE__ << ": " #test << endl


/** Une image 4x4 en teintes de gris pour faire des tests **/
ImageGris imgGrisTest = {
    {0, 255, 54.213, 236.589},
    {18.411, 182.376, 200.787, 120},
    {139.583, 172.841, 94.0878, 88.4974},
    {158.278, 172.841, 89.0236, 80.0384}
};



/** Construire une image en teintes de gris depuis un fichier PGM
 * @param source le nom d'un fichier PGM
 * @return une image en teintes de gris
 **/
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


/** Ecrit une image en teintes de gris dans un fichier PGM
 * @param img une image en teintes de gris
 * @param cible le nom d'un fichier PGM
 **/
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
//Auteur : Subarna BARUA et YIN Haoran

/** Teste si deux images en teintes de gris sont égales modulo imprécision numérique
 * En cas de différence un message est affiché
 * @param a une image en teintes de gris
 * @param b une image en teintes de gris
 * @param precision un flottant positif: la précision souhaitée; typiquement 0.001
 * @return vrai si les images sont égales et faux sinon
 **/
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

/// BEGIN intensiteH

/** filtre de Sobel horizontal
 * @param img une image en teintes de gris
 * @return une image en teintes de gris de l'intensite horizontale de img
 **/
ImageGris intensiteH(ImageGris img) {
    int hauteur = img.size();
    int largeur = img[0].size();
    
    ImageGris img_hor(hauteur, vector<double>(largeur,0));
    
      for(int i = 1; i < hauteur - 1; i++){
          for(int j = 1; j < largeur - 1; j++){
            double h = img[i-1][j-1] + 2*img[i][j-1] + img[i+1][j-1] - img[i-1][j+1] - 2*img[i][j+1] - img[i+1][j+1];
              img_hor[i][j] = h;
          }
      }
    return img_hor;
}
//Auteur : Subarna BARUA et YIN Haoran

/// BEGIN intensiteV

/** filtre de Sobel vertical
 * @param img une image en teintes de gris
 * @return une image en teintes de gris de l'intensite verticale de img
 **/
ImageGris intensiteV(ImageGris img) {
    int hauteur = img.size();
    int largeur = img[0].size();
    
    ImageGris img_ver(hauteur, vector<double>(largeur,0));
    
      for(int i = 1; i < hauteur - 1; i++){
          for(int j = 1; j < largeur - 1; j++){
              double v = img[i-1][j-1] + 2*img[i-1][j] + img[i-1][j+1] - img[i+1][j-1] - 2*img[i+1][j] - img[i+1][j+1];
              img_ver[i][j] = v;
          }
      }
    return img_ver;
}
//Auteur : Subarna BARUA et YIN Haoran

/// BEGIN intensiteHV

/** filtre de Sobel
 * @param img une image en teintes de gris
 * @return une image en teintes de gris de l'intensite de img
 **/
ImageGris intensite(ImageGris img) {
    int hauteur = img.size();
    int largeur = img[0].size();

    ImageGris res(hauteur, vector<double>(largeur,0));

    for(int i = 1; i < hauteur - 1; i++){
          for(int j = 1; j < largeur - 1; j++){
              double h = img[i-1][j-1] + 2*img[i][j-1] + img[i+1][j-1] - img[i-1][j+1] - 2*img[i][j+1] - img[i+1][j+1];
              double v = img[i-1][j-1] + 2*img[i-1][j] + img[i-1][j+1] - img[i+1][j-1] - 2*img[i+1][j] - img[i+1][j+1];

              res[i][j] = sqrt(h*h + v*v);
          }
    }
    return res;
}
//Auteur : Subarna BARUA et YIN Haoran

void testSobel() {
    CHECK( ImageGrisEgal(intensiteH(imgGrisTest),
              ImageGris( {
                  {0, 0, 0, 0},
                  {0, -373.47, 227.507, 0},
                  {0, -22.1312, 323.866, 0},
                  {0, 0, 0, 0}
              }),
              0.001) );
    CHECK( ImageGrisEgal(intensiteV(imgGrisTest),
              ImageGris( {
                  {0, 0, 0, 0},
                  {0, -15.1398, 150.501, 0},
                  {0, -9.0336, 273.023, 0},
                  {0, 0, 0, 0}
              }),
              0.001) );
    CHECK( ImageGrisEgal(intensite(imgGrisTest),
              ImageGris( {
                  {0, 0, 0, 0},
                  {0, 373.777, 272.782, 0},
                  {0, 23.9039, 423.593, 0},
                  {0, 0, 0, 0}
              }),
              0.001) );

    cout << "Vérifier que les images obtenues dans 'sobel/' sont semblables à celles fournies dans 'sobel/correction/'" << endl;
    ecrirePGM(intensite(lirePGM("images/Willis.512.pgm" )), "sobel/Willis.512.pgm");
    ecrirePGM(intensite(lirePGM("images/Baboon.512.pgm" )), "sobel/Baboon.512.pgm");
    ecrirePGM(intensite(lirePGM("images/Billes.256.pgm" )), "sobel/Billes.256.pgm");
    ecrirePGM(intensite(lirePGM("images/Embryos.512.pgm")), "sobel/Embryos.512.pgm");
    ecrirePGM(intensite(lirePGM("images/House.256.pgm"  )), "sobel/House.256.pgm");
}



int main(){

    testSobel();
    return 0 ;
}

