#ifndef PROJETCONTAINERS_H_INCLUDED
#define PROJETCONTAINERS_H_INCLUDED
#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <stack>
#include <list>
using namespace std;

//
////
////Classe Sommet :
////
//
class Sommet
{
private :
    array<double,2> Coor; //Coordonnées d'un sommet
public :
    //Constructeur :
    Sommet(double x=0.,double y=0.); //cas 2D
    //Constructeur par copie :
    Sommet(const Sommet& S);

    //Opérateur = :
    Sommet& operator=(const Sommet& S) = default;

    void print(ostream& out) const; //fonction print
    //Opérateurs d'accès :
    double& operator() (int i) {return Coor[i-1];}
    double operator() (int i) const {return Coor[i-1];}

    //Opérations classiques :
    Sommet& operator+=(const Sommet& S);
    Sommet& operator-=(const Sommet& S);
    Sommet& operator*=(double a);
    Sommet& operator/=(double a);
};

//operateurs de flux :
ostream& operator <<(ostream& out,const Sommet& S);
istream& operator >>(istream& is, Sommet& S);

//Test d'égalité de deux sommets :
bool operator==(const Sommet& S1,const Sommet& S2);
bool operator!=(const Sommet& S1,const Sommet& S2);


//Opérations classiques :
Sommet operator+(const Sommet& S);
Sommet operator-(const Sommet& S);
Sommet operator+(const Sommet& S1,const Sommet& S2);
Sommet operator-(const Sommet& S1,const Sommet& S2);
Sommet operator*(const Sommet& S,double a);
Sommet operator*(double a,const Sommet& S);
Sommet operator/(const Sommet& S,double a);

//Fonction de module pour deux sommets :
double module(const Sommet& S1,const Sommet& S2);

//Fonction d'impression d'une liste de Sommet :
void print(const vector<Sommet>& List);




//
////
////Classe Segment :
////
//

class Segment
{
private:
    array<Sommet,2> Seg; //stockage des points du segment
    string name; //nom du segment
public:
    //Constructeur :
    Segment(const Sommet& S1 = (0,0) ,const Sommet& S2 = (0,0) ,const string& na="NA");
    //Constructeur par copie :
    Segment(const Segment& S);
    //Operateur = :
    Segment& operator=(const Segment& S);
    //Opérateur d'accès :
    Sommet& operator() (int i) {return Seg[i-1];}
    Sommet operator() (int i) const {return Seg[i-1];}
    //fonction d'accès au nom
    string nom()const {return name;}

    void print(ostream& out) const;//fonction print

};

//operateurs de flux :
ostream& operator<<(ostream& out,const Segment& S);
istream& operator >>(istream& is, Segment& S);

//Test d'égalité de deux segments :
bool operator==(const Segment& S,const Segment& T);
bool operator!=(const Segment& S,const Segment& T);

//Fonction norme :
double module(const Segment& S);
double prodscal(const Sommet& S1,const Sommet& S2);

// Intersection de 2 segments :
Sommet InterSeg(const Segment& AB, const Segment& CD);

// Renvoie true si AB est inclus dans CD
bool InclusSeg(const Segment& AB, const Segment& CD);

// Rotation d'un segment par un angle
Segment Rotation(const Segment& S, double theta);

// Renvoie la distance entre le sommet C et le segment AB
double DistSeg(const Segment& AB, const Sommet& C);

// Renvoie le vecteur directeur d'un segment
Sommet VecDir(const Segment& AB);

// Renvoie true si il existe un élément de A dans B.
bool exist(vector<Sommet> A,vector<Sommet> B);

// Renvoie true si tous les éléments de A sont dans B (ie, B contient A)
bool allIn(vector<Sommet> A,vector<Sommet> B);

// Renvoie le produit vectoriel des vecteurs directeurs de deux segments:
double ProduitVectoriel(const Segment& AB,const Segment& CD);









//
////
////Classe Obstacle :
////
//

class Obstacle
{
private:
    int NbSommets; //nombre de sommets de l'obstacle
    vector<Sommet> CoorS; //coordonnées des sommets ordonnés dans le sens trigonométrique en partant de celui le plus à droite (puis le plus bas)
    vector<Segment> Cotes; //segments formant les côtés de l'obstacle
    vector<Segment> Normales;//normales au côtés de l'obstacle.
public:
    //Constructeur :
    Obstacle(int N,const vector<Sommet>& V);

    //Fonctions d'accès aux sommets et au nombre de sommets
    vector<Sommet> CoordonneesSommets()const {return CoorS;}
    int NombreSommets() const {return NbSommets;}
    vector<Segment> CotesObstacle() const {return Cotes;}
    vector<Segment> NormalesObs() const {return Normales;}

    // Teste si un sommet est sur la frontière
    bool inBoundary(const Sommet& S) const;
    // Teste si un sommet est à l'intérieur de l'obstacle, sans la frontière
    bool Interior(const Sommet& S) const;
    // Fonction qui détecte les points d'intersection avec la frontière de l'obstacle et renvoie leurs coordonnées.
    bool DetecIntersec(const Segment& S);
    // Stockage des différents points d'intersection
    vector<Sommet> PtsIntersec(const Segment& S);


    //Fonction print :
    void print(ostream& out) const;
};

//operateur de flux :
ostream& operator<<(ostream& out,const Obstacle& Obst);
//operateurs d'égalité/inégalités de deux obstacles :
bool operator == (const Obstacle& Obs1,const Obstacle& Obs2);
bool operator != (const Obstacle& Obs1,const Obstacle& Obs2);
// Détecte si 2 obstacles s'intersectent
bool ObsCollide(const Obstacle& A, const Obstacle& B);

//Fonction qui fusionne deux obstacles si ils s'intersectent :
Obstacle FusionObstacle(const Obstacle& Obs1,const Obstacle& Obs2);

//Fonction qui test et fusionne si des obstacles s'intersectent :
vector<Obstacle> FusionObstacleListe(vector<Obstacle>& ListeObstacles);









//
////
////Classe Arc :
////
//

class Arc
{
private:
    Sommet S1;
    Sommet S2;
public:
    double longueur;
    //Constructeur avec des sommets :
    Arc(const Sommet& S,const Sommet& T);
    //Constructeur avec un segment :
    Arc(const Segment& S);
    //Constructeur par défaut :
    Arc(){};
    //Operateur = :
    Arc& operator= (const Arc& A);
    //Fonction d'accès aux sommets
    Sommet Sommet1() const{return S1;}
    Sommet Sommet2() const {return S2;}

    //Fonction print:
    void print(ostream& out) const;
};
ostream& operator<<(ostream& out,const Arc& A);



//
////
////Classe Graphe :
////
//

class Graphe
{
private:
    vector<Arc> ListeArcs;
    string nom;
public:
    //Constructeur classique qui prend en compte tous les arcs si tri = false
    Graphe(const vector<Arc>& L_Arcs,const string na="NA",bool tri = false);
    //Constructeur par défaut
    Graphe(){};
    //Fonction d'acces a la liste d'arcs
    vector<Arc> Larcs() const{return ListeArcs;}
    //Fonction print
    void print(ostream& out) const;
};
ostream& operator<<(ostream& out,const Graphe& G);



#endif // PROJETCONTAINERS_H_INCLUDED
