#include <limits>
#include "djikstra.hpp"


//Fonction qui crée la liste ordonnée de sommets à partir d'un graphe
vector <Sommet> sommets_ordonnes(Graphe& g)
{
    vector<Sommet> Ls;

    for (int k=0; k<g.Larcs().size(); k++) //On parcourt tous les arcs du graphe
    {
        Sommet S1 = g.Larcs()[k].Sommet1(); //Sommet 1 de l'arc k du graphe
        Sommet S2 = g.Larcs()[k].Sommet2(); //Sommet 2 de l'arc k du graphe
        if (count(Ls.begin(), Ls.end(), S1) == 0) //Si l'élément S1 a 0 occurence dans Ls ie S1 pas encore dans Ls.
        {
            Ls.push_back(S1);
        }
        if (count(Ls.begin(), Ls.end(), S2) == 0) //Idem avec S2
        {
            Ls.push_back(S2);
        }
    }
    return Ls;

}

vector <vector <double>> matrice_adjacence(Graphe& g, vector<Sommet>& Ls) //Création de la matrice des coûts à partir d'un graphe et de sa liste de sommets ordonnés.
{
    vector <double> Ligne(Ls.size(), numeric_limits<double>::infinity());
    vector <vector <double>> Ma (Ls.size(), Ligne); //Initialisation de la matrice à +l'infini.

    for (int k=0; k<g.Larcs().size(); k++) //On parcourt à nouveau tous les arcs du graphe
    {
        Sommet S1 = g.Larcs()[k].Sommet1();
        Sommet S2 = g.Larcs()[k].Sommet2();
        double c = g.Larcs()[k].longueur; //Cout de l'arc k du graphe
        auto it1 = find(Ls.begin(), Ls.end(), S1);
        auto it2 = find(Ls.begin(), Ls.end(), S2);
        int index1 = distance(Ls.begin(), it1); //Retourne l'indice du sommet 1 de l'arc k du graphe dans la liste de sommets ordonnés
        int index2 = distance(Ls.begin(), it2); //Retourne l'indice du sommet 2 de l'arc k du graphe dans la liste de sommets ordonnés
        Ma[index1][index1] = 0.; //Donne la valeur 0 aux diagonales
        Ma[index2][index2]=0.;
        Ma[index1][index2] = c; //Attribue le cout de l'arc entre les sommets i et j aux coordonnées i,j et j,i de la matrice
        Ma[index2][index1] = c;
    }
    return Ma;
}

int min_sous_liste(const vector<int>& T,const vector<double>& l) //Permet de réaliser la condition de l'algorithme de Djikstra : "Choisir i dans T tel que l(i) est minimum"
{
    int imin = 0; //Initialisation du i
    double valmin = l[T[imin]]; //Initialisation de la valeur qu'on cherche à minimaliser
    for (int k=1; k<T.size(); k++) //On parcourt toute la liste d'entiers T
        {
        if((l[T[k]]>=0 && l[T[k]] < valmin) || (valmin==0)) //on remplace les valeurs de imin et valmin si valmin a été initialisé à 0 ou bien si on a trouvé une valeur non nulle plus petite de valmin
        {
            valmin= l[T[k]];
            imin=k;
        }
    }
    return T[imin];
}

vector<Sommet> djikstra(const vector<Sommet>& Ls, const vector <vector <double>>& c,const Sommet& debut, const Sommet& fin)
{


    //On crée le vecteur qui stockera le chemin :
    vector<Sommet> chemin(1,fin);
       //On vérifie que le sommet de départ est bien le premier sommet du graphe :
    if ((debut!=Ls[0]) || (count(Ls.begin(), Ls.end(), fin) == 0))
    {
            cout<<"Il n'existe pas de plus court chemin"<<endl;

    }
    else {
    //On crée le vecteur qui stockera les différents coûts :
    vector<double> couts;
    int N = Ls.size();
    vector<int> S(1, 0); //Initialisation du vecteur S à [0]
    vector<int> T(1,1);
    for (int k=2; k<N; k++){T.push_back(k);} //Initialisation du vecteur T à [1,2,...,N-1]
    vector <double> l;
    vector <int> p;
    for (int j=0; j<N; j++){
        l.push_back(c[0][j]); //Initialisation de l par la matrice des couts
        p.push_back(-1); //Initialisation de p à NIL (ici représenté par un vecteur de -1)
        if (j>0 && c[0][j]!=numeric_limits<double>::infinity()){
            p[j]=0; //On donne la valeur 0 aux coordonnées correspondant aux sommets qui ont pour prédécesseur le sommet de départ.
        }
    }

    while(!T.empty()){ //Tant que T n'est pas vide
            int i = min_sous_liste(T, l); //Choisir i tel que l(i) est minimum
            int k=0;
            while (k<T.size() && T[k]!=i){k++;} //On cherche k tel  que T[k]=i afin de pouvoir le supprimer de la liste
            auto it = T.begin();
            advance(it, k);
            T.erase(it); //Manipulation permettant de supprimer T[k]
            S.push_back(i); //Ajout de i à S
            for (int j=0; j<N; j++)
            {
                    if (0<c[i][j] && c[i][j]<numeric_limits<double>::infinity() && count(T.begin(), T.end(),j)!=0)
 //On exprime la condition "Pour chaque j successeur de i, j dans T" comme "Pour chaque j tel que la matrice des couts en i,j est non nulle et non infinie, j dans T"
                    {
                        if (l[j] > l[i]+c[i][j])
                        {
                            l[j] = l[i]+c[i][j];
                            p[j] = i;
                        }
                    }

            }

    }
    auto it = find(Ls.begin(), Ls.end(), fin);
    int m = distance(Ls.begin(), it);

    int k = m;
    while (k!=0) {
        chemin.push_back(Ls[p[k]]);
        couts.push_back(c[k][p[k]]);
        k=p[k];
    }
    //Affichage du chemin final
    int P = chemin.size();
    cout <<"Voici le chemin final : "<<endl;
    for (int j=0; j<P; j++){
       cout <<chemin[P-1-j]<<" "<<endl;
        }
    cout <<"Ce chemin a un cout de : "<<l[m]<<endl;
        }
    return chemin;
}
