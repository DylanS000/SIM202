#include "ProjetResolution.h"
#include "djikstra.hpp"
#include "Padding.h"

//
////
////Classe Problème
////
//


Probleme::Probleme(const Sommet& D,const Sommet& A, const vector<Obstacle>& EnsObs)
{
    Depart=D;
    Arrivee=A;
    ListeObstacles=EnsObs;
    int NbObstacles = EnsObs.size();
    vector<Sommet> SommetsProbleme; //ensemble des sommets du problème
    SommetsProbleme.push_back(D); //On stocke le point de départ
    //On extrait tous les sommets de tous les obstacles :
    for(int i=0;i<NbObstacles;i++)
    {
        int NbSommetsObsCourant = EnsObs[i].NombreSommets();
        vector<Sommet> SommetsObsCourant = EnsObs[i].CoordonneesSommets();
        for(int j=0;j<NbSommetsObsCourant;j++)
        {
            SommetsProbleme.push_back(SommetsObsCourant[j]);
        }
    }
    SommetsProbleme.push_back(A); //On stocke enfin le point d'arrivée

    //
    //On crée ensuite tous les arcs posibles et on calcule leur longueur en testant si ils traversent ou non un obstacle :
    //

    vector<Arc> ListeArcsProbleme;
    int NbSommetsProbleme = SommetsProbleme.size();

    //Un arc est formée par deux sommets distincts. Si n est le nombre de sommets, il y a n(n-1) arcs possibles
    //On choisit un point, puis on relie ce point à tous les autres et ainsi de suite
    for(int k=0;k<NbSommetsProbleme;k++)
    {
        Sommet SommetArc1;
        SommetArc1=SommetsProbleme[k];
        //Boucle sur les sommets 1 à k-1 :
        for(int l=0;l<k;l++)
        {

            Sommet SommetArc2;
            SommetArc2=SommetsProbleme[l];
            //cout<<SommetArc2<<endl;
            Segment SegCourant(SommetArc1,SommetArc2);
            //cout<<SegCourant<<endl;

            //Creation de l'arc :
            Arc ArcCourant(SegCourant);

            //Test si le segment de l'arc traverse un obstacle et si oui, on lui affecte une longueur infinie :
            //On fait donc une boucle sur les obstacles et on test si le segment ne traverse pas un obstacle :
            bool Intersection;
            for(int m=0;m<NbObstacles;m++)
            {
                Intersection = ListeObstacles[m].DetecIntersec(SegCourant);

                if(Intersection)
                {
                    ArcCourant.longueur=numeric_limits<double>::infinity();
                    break; //On sort de la boucle dès qu'il y a une intersection
                }
            }
            ListeArcsProbleme.push_back(ArcCourant);
        }


        //Bouble sur les sommets k+1 à n :
        for(int l=k+1;l<NbSommetsProbleme;l++)
        {
            Sommet SommetArc2;
            SommetArc2=SommetsProbleme[l];
            Segment SegCourant(SommetArc1,SommetArc2);
            //Creation de l'arc :
            Arc ArcCourant(SegCourant);

            //Test si le segment de l'arc traverse un obstacle et si oui, on lui affecte une longueur infinie :
            //On fait donc une boucle sur les obstacles et on test si le segment ne traverse pas un obstacle :
            bool Intersection;
            for(int m=0;m<NbObstacles;m++)
            {
                Intersection = ListeObstacles[m].DetecIntersec(SegCourant);
                if(Intersection)
                {
                    ArcCourant.longueur=numeric_limits<double>::infinity();
                    break; //On sort de la boucle dès qu'il y a une intersection
                }
            }
            ListeArcsProbleme.push_back(ArcCourant);
        }
    }

    //
    //Maintenant que nous avons l'ensemble des arcs, nous pouvons générer le graphe en triant les arcs de longueurs infinie et en les retirant.
    //

    Graphe Grph(ListeArcsProbleme,"GrapheProbleme",true);
    EnsembleTrajectoires = Grph;

}


void Probleme::print(ostream& out) const
{
    out<<EnsembleTrajectoires<<endl;
}


vector<Sommet> Resolution(const Probleme& P)
{
    vector<Sommet> Chemin; //Initialisation du vecteur qui contiendra les sommets du plus court chemin
    //Appel de dijkstra pour resolution.
    Graphe G = P.Grph();
    vector<Sommet> Ls = sommets_ordonnes(G);
    vector <vector <double>> c = matrice_adjacence(G, Ls);

    Chemin = djikstra(Ls, c,P.PointDepart(), P.PointArrivee());

    return Chemin;
}


//Fonction de création-Resolution "à la main" d'un problème.

void Creation_ResolutionMain(const string& fn)
{
    //On commence par demander à l'utilisateur de fournir un point de départ et d'arrivée :
    Sommet D,A;
    cout<<"Indiquez un sommet de depart : ";
    cin>>D;
    cout<<"Indiquez un sommet d'arrivee : ";
    cin>>A;

    //On demande ensuite le nombre d'obstacle voulu :
    int NbObs; //Nombre d'obstacle
    cout<<"Indiquez le nombre d'obstacle que vous souhaitez ajouter : ";
    cin>>NbObs;
    vector<Obstacle> Obs;
    //On demande de renseigner les différents obstacles par leurs sommets rangés dans le sens horaire.
    for(int i=1;i<=NbObs;i++)
    {
        int NbS; //Nombre de sommet de l'obstacle i :
        cout<<"Indiquez le nombre de sommet de l'obstacle "<<i;
        cin>>NbS;
        vector<Sommet> Sommets;
        cout<<"Veillez a preciser les sommets dans le sens trigonometrique !"<<endl;
        for(int j=1;j<=NbS;j++)
        {
            Sommet S;
            cout<<"Indiquez le sommet "<<j<<" :";
            cin>>S;
            Sommets.push_back(S);
        }
        //Construction de l'obstacle avec les sommets indiqués
        Obstacle O(NbS,Sommets);
        Obs.push_back(O);
    }

    //On demande si on veut faire du padding :
    double RayonPadding;
    cout<<"Voulez-vous faire du padding ? Si, oui rentrez un double strictement positif :"<<endl;
    cin>>RayonPadding;

    //Création-Résolution-Sauvegarde du problème :
    ToutEnUn(D,A,Obs,RayonPadding,fn);
    cout<<"La resolution du probleme a ete sauvegardee sur votre espace de travail avec succes !"<<endl;
}



void SaveToFile(const Sommet& Depart, const Sommet& Arrivee, const vector<Obstacle>& ListeObstacles, const vector<Sommet>& Chemin,const string& fn)
{
    string extension = ".txt";
    string file=fn+extension;
    ofstream out(file);
    //Points de départ et d'arrivée :
    out<<"PointDeDepart"<<endl;
    out<<Depart(1)<<" "<<Depart(2)<<endl;
    out<<"PointArrivee"<<endl;
    out<<Arrivee(1)<<" "<<Arrivee(2)<<endl;

    //Obstacles :
    out<<"NombreObstacles"<<endl;
    int NbObs = ListeObstacles.size();
    out<<NbObs<<endl;
    for(int i=0;i<NbObs;i++)
    {
        out<<"Obstacle"<<to_string(i+1)<<endl;
        //Boucle sur les côtés :
        int NbreSommets = ListeObstacles[i].NombreSommets();
        out<<NbreSommets<<endl;
        vector<Sommet> SommetsCourants = ListeObstacles[i].CoordonneesSommets();
        for (int j=0;j<NbreSommets;j++)
        {
            out<<SommetsCourants[j](1)<<" "<<SommetsCourants[j](2)<<endl;
        }
    }

    //Chemin :
    out<<"Chemin"<<endl;
    int LongueurChemin = Chemin.size();
    for(int k=0;k<LongueurChemin;k++)
    {
        out<<Chemin[k](1)<<" "<<Chemin[k](2)<<endl;
    }
    out.close();
}




void ToutEnUn(const Sommet& D,const Sommet& A,vector<Obstacle>& ListeObstacles,double RayonPadding, const string& fn)
{
    //Si il y a padding, on construit les objets paddés :
    if(RayonPadding > 0)
    {
        vector<Obstacle> ListeObstaclesPad; //Initialisation d'une liste de d'obstacles pour stocker les obstacles paddés.
        vector<Obstacle> ListeToutObstalces; //On fait une liste avec les obstacles paddés et non paddés pour pouvoir les ploter ensuite.
        //On commence par vérifier si des obstacles s'intersectent et si oui on les fusionnent :
        vector<Obstacle> ListeObstaclesFusionnes = FusionObstacleListe(ListeObstacles);

        //Ensuite on fait le padding des obstacles après fusion :
        int N = ListeObstaclesFusionnes.size();
        for(int i=0;i<N;i++)
        {
            Obstacle ObstaclePad = Padding(ListeObstaclesFusionnes[i],RayonPadding);
            ListeObstaclesPad.push_back(ObstaclePad);
        }

        //On vérifie si des obstacles paddés s'intersectent et si oui on les fusionnent :
        vector<Obstacle> ListeObstaclesPadFusionne = FusionObstacleListe(ListeObstaclesPad);

        //On stocke tous les obstacles dans une même liste pour pouvoir les sauvegarder et les afficher ensuite :
        for(int i=0;i<ListeObstaclesFusionnes.size();i++)
        {
            ListeToutObstalces.push_back(ListeObstaclesFusionnes[i]);
        }
        for(int i=0;i<ListeObstaclesPadFusionne.size();i++)
        {
            ListeToutObstalces.push_back(ListeObstaclesPadFusionne[i]);
        }


        //On construit le problème avec les obstacles paddés :
        Probleme Pb(D,A,ListeObstaclesPad);

        //Resolution du problème :
        vector<Sommet> Chemin; //vecteur contenant les sommets du plus court chemin
        Chemin = Resolution(Pb);

        //Ecriture dans un fichier .txt (ici on prend tout les obstacles) :
        SaveToFile(D,A,ListeToutObstalces,Chemin,fn);
    }
    else //Si pas de padding, on construit le problème avec la liste initiale, on le résoud et on le sauvegarde sur un fichier .txt :
    {
        //On commence par vérifier si des obstacles s'intersectent et si oui on les fusionnent :
        vector<Obstacle> ListeObstaclesFusionnes = FusionObstacleListe(ListeObstacles);

        //Puis on crée le problème à partir de la liste des obstacles fusionnés
        Probleme Pb(D,A,ListeObstaclesFusionnes);

        //Resolution :
        vector<Sommet> Chemin; //vecteur contenant les sommets du plus court chemin
        Chemin = Resolution(Pb);

        //Ecriture dans un fichier .txt :
        SaveToFile(D,A,ListeObstacles,Chemin,fn);
    }
    cout<<"Simulation sauvegardee sur votre espace de travail !"<<endl;
}



void ToutEnUn_LectureFichier(string ParseTofile,string OutFileName,double RayonPadding)
{
    string MotBlanc; //Mot qui nous servira a nous placer au bon endroit dans le fichier
    ifstream File(ParseTofile);
    Sommet Depart, Arrivee;
    //On lit le sommet de départ et d'arrivée :
    File>>MotBlanc;
    File>>Depart(1)>>Depart(2);
    File>>MotBlanc;
    File>>Arrivee(1)>>Arrivee(2);


    //On lit le nombre d'obstacle :
    int NbObstacles;
    File>>MotBlanc;
    File>>NbObstacles;

    //On lit les sommets des obstacles :
    vector<Obstacle> ListeObstacles; //On crée la liste d'obstacles

    for(int i=1;i<=NbObstacles;i++)
    {
        //On se place au bon endroit dans le fichier pour y lire le nombre de sommet de l'obstacle i:
        File>>MotBlanc;
        int NbreSommets;
        File>>NbreSommets;

        //On lit ensuite les sommets de l'obstacle i :
        vector<Sommet> ListeSommets; //On crée la liste des sommets de l'obstacle i :
        for(int j=1;j<=NbreSommets;j++)
        {
            Sommet S;
            File>>S(1);
            File>>S(2);
            ListeSommets.push_back(S);
        }
        Obstacle Obsi(NbreSommets,ListeSommets); //création de l'obstacle i puis ajout à la liste des obstacles.
        ListeObstacles.push_back(Obsi);
    }

    //Resolution du problème puis sauvegarde sur un fichier .txt :
    ToutEnUn(Depart,Arrivee,ListeObstacles,RayonPadding,OutFileName);
}
