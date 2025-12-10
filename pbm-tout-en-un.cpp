#include <stdexcept>
/** @file
 * Lecture et ecriture d'images binaires au format PBM
 **/
#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/// BEGIN ImageNB
/** Structure de données pour représenter une image binaire **/
typedef vector<vector<int> > ImageNB;
/// END ImageNB

/// BEGIN lirePBM

/** Construire une image binaire depuis un fichier PBM
 * @param source le nom d'un fichier PBM
 * @return une image binaire (0/1)
 **/
ImageNB lirePBM(string source) {
    ifstream PBM;
    PBM.open(source);
    if (!PBM)
        throw runtime_error("Fichier non trouve: "+source);
    string P_ligne;
    PBM >> P_ligne;
    if (P_ligne != "P1")
       throw runtime_error("Format PBM non supporté");

    int hauteur, largeur;
    PBM >> largeur >> hauteur;
    ImageNB img(hauteur, vector<int>(largeur));

    for(int i = 0; i < hauteur; i++){
        for(int j = 0; j < largeur; j++){
            int val;
            PBM >> val;
            img[i][j] = val;
        }
    }
    PBM.close();
    return img;
    
}
// Auteur : BARUA Subarna

/// BEGIN ecrirePBM

/** Ecrit une image binaire dans un fichier PBM
 * @param img une image binaire (0/1)
 * @param cible le nom d'un fichier PBM
 **/
void ecrirePBM(ImageNB img, string cible) {
    ofstream PBM;
    PBM.open(cible);
    if (!PBM)
        throw runtime_error("Impossible d'ouvrir le fichier: "+cible);
    int hauteur = img.size();
    int largeur = img[0].size();

    // Ecriture de l'en-tête du fichier
    PBM << "P1\n";
    PBM << largeur << " " << hauteur << "\n";
    
     for(int i = 0; i < hauteur; i++){
        for(int j = 0; j < largeur; j++){
            PBM << img[i][j] << "\n";
        }
     }
    PBM.close();
}
// Auteur : BARUA Subarna

/// BEGIN affichePBM

/** Affiche une image binaire PBM à l'écran avec ' ' pour 0 et '@' pour 1
 * @param img une image binaire (0/1)
 **/
void affichePBM(ImageNB img) {
    int hauteur = img.size();
    int largeur = img[0].size();
    
    for(int i = 0; i < hauteur; i++){
        for(int j = 0; j < largeur; j++){
           img[i][j] == 0 ? cout << ' ' : cout << '@' ;
        }
        cout << endl;
    }
}
// Auteur : BARUA Subarna

/// BEGIN inversePBM

/** Echange le noir et le blanc dans une image PBM
 * @param img une image binaire (0/1)
 * @return l'image où le blanc et le noir ont été inversés
 **/
ImageNB inversePBM(ImageNB img) {
    int hauteur = img.size();
    int largeur = img[0].size();
    ImageNB inverse_img = img;

    for(int i = 0; i < hauteur; i++){
        for(int j = 0; j < largeur; j++){
           inverse_img[i][j] = (img[i][j] == 0 ? 1 : 0);
        }
    }
  return inverse_img;
}
// Auteur : BARUA Subarna

void testLirePBM(){
    cout << "Vérifier que les images obtenues dans 'pbm/' sont semblables à celles fournies dans 'pbm/correction/'" << endl;
    ecrirePBM(lirePBM("images/smiley.pbm"),  "pbm/smiley.pbm");
    ecrirePBM(lirePBM("images/cercle.pbm"),  "pbm/cercle.pbm");
    ecrirePBM(lirePBM("images/code.pbm"), "pbm/code.pbm");
    ecrirePBM(lirePBM("images/damier.pbm"), "pbm/damier.pbm");
}

int main(){
    testLirePBM();
    ImageNB img = lirePBM("pbm/smiley.pbm");
    
    cout << "Image originale :" << endl;
    affichePBM(img);
    
    ImageNB imgInverse = inversePBM(img);
    cout << "Image inversée :" << endl;
    affichePBM(imgInverse);
    return 0;
}


