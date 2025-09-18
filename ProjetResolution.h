#ifndef PROJETRESOLUTION_H_INCLUDED
#define PROJETRESOLUTION_H_INCLUDED

#include "ProjetContainers.h"

//
////
////Classe Problème
////
//

class Probleme
{
private:
    vector<Obstacle> ListeObstacles;
    Graphe EnsembleTrajectoires;
    Sommet Depart;
    Sommet Arrivee;
public:
    //Constructeur :
    Probleme(const Sommet& D,const Sommet& A, const vector<Obstacle>& EnsObs);

    //Accesseurs aux differentes données du Probleme :
    Sommet PointDepart() const {return Depart;}
    Sommet PointArrivee() const {return Arrivee;}
    vector<Obstacle> L_Obs() const {return ListeObstacles;}
    Graphe Grph() const {return EnsembleTrajectoires;}

    //Fonction Print pour vérifier que le problème est bien construit :
    void print(ostream& out) const;

};



//Résolution du problème :
vector<Sommet> Resolution(const Probleme& P);


//Fonction de création-resolution "à la main" d'un problème.

void Creation_ResolutionMain(const string& fn="Simulation");

//Fonction d'enregistrement dans un fichier
void SaveToFile(const Sommet& Depart, const Sommet& Arrivee, const vector<Obstacle>& ListeObstacles, const vector<Sommet>& Chemin,const string& fn);
//Dans la variable chemin, il doit toujours y avoir le point de départ

//Fonction de Construction-Resolution-Impression :
void ToutEnUn(const Sommet& D,const Sommet& A,vector<Obstacle>& ListeObstacles,double RayonPadding = 0.,const string& fn = "Simulation");


//Fonction de lecture d'un fichier puis de résolution du problème lu :
void ToutEnUn_LectureFichier(string ParseTofile,string OutFileName = "SimulationAvecFichier",double RayonPadding=0.);



#endif // PROJETRESOLUTION_H_INCLUDED
