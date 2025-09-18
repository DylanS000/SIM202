#include "ProjetContainers.h"

vector <Sommet> sommets_ordonnes(Graphe& g);

vector <vector <double>> matrice_adjacence(Graphe& g, vector<Sommet>& Ls);

int min_sous_liste(const vector<int>& T,const vector<double>& l);

vector<Sommet> djikstra( const vector<Sommet>& Ls, const vector <vector <double>>& c, const Sommet& debut, const Sommet& fin);
