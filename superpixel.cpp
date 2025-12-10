#include <stdexcept>
/** @file
 * Filtre Super Pixel
 **/
#include <cmath>
#include "superpixel.hpp"
#include "image.hpp"
using namespace std;

double distancePoints(Point p, Point c) {
    double sum = 0.0;

    for(int i = 0; i < p.size(); i++){
        double ecart =  p[i] - c[i];
        sum += ecart * ecart;
    }
    return sqrt(sum);
}
//Auteur : Subarna BARUA

double distanceAEnsemble(Point p, EnsemblePoints C) {
    long double distMin = 100000000000000; //car toute distance finie sera toujours plus petite.
    
    if(C.size() == 0) return distMin;
    
    for(int i = 0; i < C.size(); i++){
        double d = distancePoints(p, C[i]);
        if(d < distMin) distMin = d;
    }
    return distMin;
}
//Auteur : Subarna BARUA

int plusProcheVoisin(Point p, EnsemblePoints C) {
    if(C.size() == 0) return -1;
    
    int voisin_Min = 0;
    double distMin = distancePoints(p, C[0]); //distance initiale

    for(int i = 1; i < C.size(); i++){
      double d = distancePoints(p, C[i]);
        if(d < distMin){ 
            distMin = d;
            voisin_Min = i;
        }
    }
    return voisin_Min;
}
//Auteur : Subarna BARUA

EnsemblePoints sousEnsemble(EnsemblePoints P,EnsemblePoints C,int k) {
    EnsemblePoints s_ensemble;
    
    for(int i = 0; i < P.size(); i++){
       if(plusProcheVoisin(P[i], C) == k){
           s_ensemble.push_back(P[i]);
       }
    }
    return s_ensemble;
}
//Auteur : Subarna BARUA

Point barycentre(EnsemblePoints Q) {
    if (Q.size() == 0) {
        return Point();
    }

    Point res(Q[0].size());

    for (auto p : Q) {
        for (int i = 0; i < res.size(); i++) {
            res[i] += p[i];
        }
    }

    for (int j = 0; j < res.size(); j++) {
        res[j] /= Q.size();
    }

    return res;
}
//Auteurs : Haoran YIN et Subarna BARUA

EnsemblePoints KMoyenne(EnsemblePoints P,EnsemblePoints C, int nbAmeliorations) {
   for (int iter = 0; iter < nbAmeliorations; iter++) {
        vector<EnsemblePoints> clusters(C.size());

        for (auto p : P) {
            int index = plusProcheVoisin(p, C);
            clusters[index].push_back(p);
        }

        for (int k = 0; k < C.size(); k++) {
            if (!clusters[k].empty()) {
                C[k] = barycentre(clusters[k]);
            }
        }
    }
    return C;
}
//Auteur : Haoran YIN

EnsemblePoints FAST_KMoyenne(EnsemblePoints P,EnsemblePoints C, int nbAmeliorations) {
    vector<int> label;
    label.resize(P.size());
    for(int n=0; n<nbAmeliorations; n++) {
        vector<int> clusterSize;
        clusterSize.resize(C.size(),0);
        for (int p=((int)P.size())-1; p>=0; p--) {
            double di = 0;
            int nn=0;
            for(int d=((int)P[0].size())-1; d>=0; d--)
                di+=(P[p][d]-C[0][d])*(P[p][d]-C[0][d]);
            for(int c=((int)C.size())-1; c>=1; c--) {
                double dt=0;
                for(int d=((int)P[0].size())-1; d>=0; d--)
                    dt+=(P[p][d]-C[c][d])*(P[p][d]-C[c][d]);
                if(dt<di) {
                    di=dt;
                    nn=c;
                }
            }
            label[p]=nn;
            clusterSize[nn]++;
        }
        for (int p=((int)P.size())-1; p>=0; p--)
            for(int d=((int)P[0].size())-1; d>=0; d--)
                C[label[p]][d]+=P[p][d];
        for(int c=((int)C.size())-1; c>=0; c--)
            if(clusterSize[c]!=0)
                for(int d=((int)P[0].size())-1; d>=0; d--)
                    C[c][d] = C[c][d]/(clusterSize[c]+1);
    }
    return C;
}


EnsemblePoints pivotSuperPixel(Image img, double lambda, int mu) {
  EnsemblePoints res;
    int hauteur = img.size();
    if (hauteur == 0) return res;
    int largeur = img[0].size();
    if (largeur == 0) return res;

    for (int y = mu/2; y < hauteur; y += mu)
        for (int x = mu/2; x < largeur; x += mu) {
            Point p(5);
            p[0] = x;
            p[1] = y;
            p[2] = lambda * img[y][x].r;
            p[3] = lambda * img[y][x].g;
            p[4] = lambda * img[y][x].b;
            res.push_back(p);
        }

    if (res.empty()) {
        Point p(5);
        p[0] = largeur/2;
        p[1] = hauteur/2;
        p[2] = lambda * img[hauteur/2][largeur/2].r;
        p[3] = lambda * img[hauteur/2][largeur/2].g;
        p[4] = lambda * img[hauteur/2][largeur/2].b;
        res.push_back(p);
    }

    return res;
}
//Auteur : Haoran YIN

EnsemblePoints superPixels(Image img,double lambda, int mu, int nbAmeliorations) {
    EnsemblePoints C = pivotSuperPixel(img, lambda, mu);
    int hauteur = img.size();
    int largeur = img[0].size();
    
    if (img.empty() || img[0].empty()) return EnsemblePoints();
    
    EnsemblePoints P;
    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            Point p(5);
            p[0] = x;
            p[1] = y;
            p[2] = lambda * img[y][x].r;
            p[3] = lambda * img[y][x].g;
            p[4] = lambda * img[y][x].b;
            P.push_back(p);
        }
    }
    C = FAST_KMoyenne(P, C, nbAmeliorations);
    return C;
}
//Auteur : Haoran YIN

Image superPixel(Image img, double lambda, int mu, int nbAmeliorations) {
int hauteur = img.size();
    int largeur = img[0].size();
    
    if (img.empty() || img[0].empty()) return Image();
    
    Image res(hauteur, vector<Couleur>(largeur));
    EnsemblePoints C = superPixels(img, lambda, mu, nbAmeliorations);
    
    if (C.empty()) return res;
    
    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            Point p(5);
            p[0] = x;
            p[1] = y;
            p[2] = lambda * img[y][x].r;
            p[3] = lambda * img[y][x].g;
            p[4] = lambda * img[y][x].b;
            int index = plusProcheVoisin(p, C);
            res[y][x].r = C[index][2] / lambda;
            res[y][x].g = C[index][3] / lambda;
            res[y][x].b = C[index][4] / lambda;
        }
    }
    return res;
}
//Auteur : Haoran YIN


// Ecrire votre code ici


