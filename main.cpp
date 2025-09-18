#include <iostream>
#include <vector>
#include <fstream>
#include "ProjetContainers.h"
#include "ProjetResolution.h"
#include "djikstra.hpp"
#include <ctime>
using namespace std;




int main()
{

    //divers tests pour tester l'ensemble des fonctionnalit�s des fonctions/objets du fichier ProjetContainers.h

    //
    //Classe Sommet :
    //
/*
    cout<<"Tests Sommet :"<<endl;
    Sommet S(-0.25,0.75);
    Sommet X(0.25,0.25);
    Sommet W(S);
    Sommet Z=X;
    S.print(cout);
    X.print(cout);
    W.print(cout);
    Z.print(cout);
    Sommet SSS;
    cin>>SSS;
    cout<<SSS<<endl;
    cout<<S+X<<endl;
    cout<<S-X<<endl;
    cout<<2*S<<endl;
    cout<<S/2<<endl;
    bool egal;
    egal = S!=W;
    cout<<egal<<endl;

    //
    //Classe Segment :
    //

    cout<<"Tests Segment :"<<endl;
    Segment SV(S,X,"SV");
    Segment S1V1(SV);
    Segment S2V2=SV;
    SV.print(cout);
    S1V1.print(cout);
    S2V2.print(cout);
    cout<<SV.nom();
    Segment SS;
    cin>>SS;
    cout<<SS;
    bool egal2 = SV!=S1V1;
    cout<<egal2<<endl;
    Sommet I = InterSeg(SV,SS);
    cout<<I<<endl;
    double ModSS = module(SS);
    cout<<ModSS<<endl;




    //
    // Classe Obstacle
    //

    cout<<"Tests Obstacles :"<<endl;
    cout<<"test obstacle carre :"<<endl;
    Sommet A1(1.,0.),A2(1.,1.),A3(0.,1),A4(0.,0.);
    vector<Sommet> V;
    V.resize(4);
    V[0]=A1;V[1]=A2;V[2]=A3;V[3]=A4;
    Obstacle Obs(4,V);
    Obs.print(cout);
    bool TEST;
    TEST = Obs.DetecIntersec(SV);
    cout<<"Test intersection 1 SV : "<<TEST<<endl;
    Sommet X1(1.,1.);
    Sommet X2(1,0);
    Segment X1X2(X1,X2,"X1-2");
    TEST = Obs.DetecIntersec(X1X2);
    Sommet Y1(1,0.5);
    Sommet Y2(0.5,0.);
    Segment Y1Y2(Y1,Y2,"Y1-2");
    bool TEST1 = Obs.DetecIntersec(Y1Y2);
    cout<<"Test intersection 1 X1X2 : "<<TEST<<endl;
    cout<<"Test intersection 1 Y1Y2 : "<<TEST1<<endl;
    Sommet X3(-1.,1);
    Sommet X4(0,0.9);
    Segment X3X4(X3,X4,"X3-4");
    TEST = Obs.DetecIntersec(X3X4);
    cout<<"Test intersection 1 X3X4 : "<<TEST<<endl;
    //Second test :
    cout<<"Test figure non convexe"<<endl;
    Sommet B1(0,0),B2(2,0),B3(2,2),B4(1,1),B5(0,2);
    vector<Sommet> V2;
    V2.resize(5);
    V2[0]=B1;V2[1]=B2;V2[2]=B3;V2[3]=B4;V2[4]=B5;
    Obstacle Obs2(5,V2);
    Obs2.print(cout);
    Sommet BB1(0,1.9999),BB2(2,2);
    Segment BB(BB1,BB2);
    TEST = Obs2.DetecIntersec(BB);
    cout<<"Test intersection 2 BB : "<<TEST<<endl;
    //Troisi�me test :
    cout<<"Test sur un L"<<endl;
    Sommet C1(0,0),C2(2,0),C3(2,1),C4(1,1),C5(1,4),C6(0,4);
    vector<Sommet> V3;
    V3.resize(6);
    V3[0]=C1;V3[1]=C2;V3[2]=C3;V3[3]=C4;V3[4]=C5;V3[5]=C6;
    Obstacle Obs3(6,V3);
    Obs3.print(cout);
    Sommet CC1(1,4),CC2(1,1);
    Segment CC(CC1,CC2);
    TEST = Obs3.DetecIntersec(CC);
    cout<<"Test intersection 3 CC : "<<TEST<<endl;
    //Quatrieme test :
    cout<<"Test sur un obstacle en forme d etoile : "<<endl;
    Sommet D1(6,3),D2(4,4),D3(3,6),D4(2,4),D5(0,3),D6(2,2),D7(2,0),D8(3,2),D9(4,0),D10(4,2);
    vector<Sommet> V4;
    V4.resize(10);
    V4[0]=D1;V4[1]=D2;V4[2]=D3;V4[3]=D4;V4[4]=D5;V4[5]=D6;V4[6]=D7;V4[7]=D8;V4[8]=D9;V4[9]=D10;
    Obstacle Obs4(10,V4);
    Obs4.print(cout);
    Sommet DD1(0,0.1),DD2(10,0.01);
    Segment DD(DD1,DD2);
    TEST = Obs4.DetecIntersec(DD);
    cout<<"Test intersection 4 DD : "<<TEST<<endl;

    //
    //Test des fonctions de Fusion d'obstacles :
    //

    Sommet E1(2.,1.),E2(4.,1.),E3(4.,3.),E4(2.,3.);
    Sommet F1(4,1.5),F2(5,0),F3(5,4),F4(4,2.5);
    Sommet G1(1,1),G2(3,3),G3(2,3);
    Sommet H1(3,6),H2(4,6),H3(5,7),H4(4,8),H5(3,7);
    Sommet I1(4.5,1),I2(7,2),I3(4.5,3);
    Sommet Depart(0.,2.), Arrivee(6.,2.);
    vector<Sommet> SObs;
    SObs.push_back(E1), SObs.push_back(E2),SObs.push_back(E3),SObs.push_back(E4);
    vector<Obstacle> LObsP;
    Obstacle ObsP(4,SObs);
    vector<Sommet> FSObsTest,GSObsTest,HSObsTest,ISObsTest;
    FSObsTest.push_back(F1), FSObsTest.push_back(F2),FSObsTest.push_back(F3),FSObsTest.push_back(F4);
    GSObsTest.push_back(G1), GSObsTest.push_back(G2),GSObsTest.push_back(G3);
    HSObsTest.push_back(H1), HSObsTest.push_back(H2),HSObsTest.push_back(H3),HSObsTest.push_back(H4),HSObsTest.push_back(H5);
    ISObsTest.push_back(I1), ISObsTest.push_back(I2),ISObsTest.push_back(I3);
    Obstacle ObsPTESTF(4,FSObsTest),ObsPTESTG(3,GSObsTest),ObsPTESTH(5,HSObsTest),ObsPTESTI(3,ISObsTest);
    Obstacle Fusion = FusionObstacle(ObsP,ObsPTESTF);
    Fusion.print(cout);
    vector<Obstacle> ListeObstaclesTest;
    ListeObstaclesTest.push_back(ObsP),ListeObstaclesTest.push_back(ObsPTESTF),ListeObstaclesTest.push_back(ObsPTESTG),ListeObstaclesTest.push_back(ObsPTESTH),ListeObstaclesTest.push_back(ObsPTESTI);
    vector<Obstacle> ListeObstaclesFusionnes = FusionObstacleListe(ListeObstaclesTest);
    for(int i=0;i<ListeObstaclesFusionnes.size();i++) cout<<ListeObstaclesFusionnes[i]<<endl;


    //
    //Tests Arcs et Graphes
    //

    cout<<"Tests Arcs et Graphes"<<endl;
    Sommet A5(2.,2.),A6(4,5);
    Arc Arc1(A4,A3),Arc2(A4,A1),Arc3(A1,A5),Arc4(A3,A5);
    Segment AA(A5,A6);
    Arc Arc5(AA);
    cout<<Arc1<<endl;
    Arc ArcCopie = Arc1;
    cout<<ArcCopie<<endl;
    cout<<Arc5<<endl;
    vector<Arc> VArc;
    VArc.push_back(Arc1);VArc.push_back(Arc2);VArc.push_back(Arc3);VArc.push_back(Arc4);
    cout<<VArc[2]<<endl;
    Graphe Grph(VArc,"G1");
    cout<<Grph<<endl;
    cout<<"Test Graphe trie :"<<endl;
    double infinite = numeric_limits<double>::infinity(); //on cr�e un point situ� � l'infini
    Arc1.Longueur()=infinite;
    cout<<"Arc retire :" <<Arc1<<endl;
    VArc[0]=Arc1;
    Graphe GrphT(VArc,"GT",true);
    cout<<GrphT<<endl;
*/

/*

    //Test save to file :
    Sommet D(10.5,0),A(5,5);
    vector<Obstacle> ListeO;
    Sommet A1(0,0),A2(1,0),A3(1,1),A4(0,1);
    Sommet B1(1,1),B2(3,3),B3(2,3);
    Sommet C1(2,2),C2(2,3),C3(4,4),C4(1,5),C5(0,3);
    vector<Sommet> AA;
    vector<Sommet> BB;
    vector<Sommet> CC;
    AA.push_back(A1),AA.push_back(A2),AA.push_back(A3),AA.push_back(A4);
    BB.push_back(B1),BB.push_back(B2),BB.push_back(B3);
    CC.push_back(C1),CC.push_back(C2),CC.push_back(C3),CC.push_back(C4),CC.push_back(C5);
    Obstacle O1(4,AA),O2(3,BB),O3(5,CC);
    ListeO.push_back(O1),ListeO.push_back(O2),ListeO.push_back(O3);
    vector<Sommet> Chemin;
    Chemin.push_back(D),Chemin.push_back(C3),Chemin.push_back(A);
    string nom="TEST";
    SaveToFile(D,A,ListeO,Chemin,nom);


    //
    //Test Creation d'un probleme :
    //

    Sommet EE1(2.,1.),EE2(4.,1.),EE3(4.,3.),EE4(2.,3.);
    Sommet Depart1(0.,2.), Arrivee1(6.,2.);
    vector<Sommet> SObs1;
    SObs1.push_back(EE1), SObs1.push_back(EE2),SObs1.push_back(EE3),SObs1.push_back(EE4);
    vector<Obstacle> LObsP1;
    Obstacle ObsP1(4,SObs1);
    LObsP1.push_back(ObsP1);

    Probleme PTest(Depart1,Arrivee1,LObsP1);
    PTest.print(cout);

    //
    //Test Dijsktra :
    //

    Graphe g = PTest.Grph();
    vector<Sommet> Ls = sommets_ordonnes(g);
    vector <vector <double>> c = matrice_adjacence(g, Ls);
    djikstra(g, Ls, c, Arrivee1);



    //
    //Test ToutEnUn et Creation_ResolutionMain :
    //

    ToutEnUn(Depart1,Arrivee1,LObsP1,1.);
    //Creation_ResolutionMain("SimulationMain");

*/
    //
    //Test ToutEnUn_LectureFichier + mesure du temps de calcul :
    //
/*
    //Cas 5 Sommets :
    clock_t t0,tf;
    t0=clock();
    ToutEnUn_LectureFichier("Test5S.txt","Test5S-SP");
    tf=clock();
    cout<<"Temps de calcul : "<<float(tf-t0)/CLOCKS_PER_SEC<<" s"<<endl;
    t0=clock();
    ToutEnUn_LectureFichier("Test5S.txt","Test5S-AP",1.);
    tf=clock();
    cout<<"Temps de calcul : "<<float(tf-t0)/CLOCKS_PER_SEC<<" s"<<endl;


    //Cas 10 Sommets :
    t0=clock();
    ToutEnUn_LectureFichier("Test10S.txt","Test10S-SP");
    tf=clock();
    cout<<"Temps de calcul : "<<float(tf-t0)/CLOCKS_PER_SEC<<" s"<<endl;
    t0=clock();
    ToutEnUn_LectureFichier("Test10S.txt","Test10S-AP",1.);
    tf=clock();
    cout<<"Temps de calcul : "<<float(tf-t0)/CLOCKS_PER_SEC<<" s"<<endl;

    //Cas 20 Sommets :
    t0=clock();
    ToutEnUn_LectureFichier("Test20S.txt","Test20S-SP");
    tf=clock();
    cout<<"Temps de calcul : "<<float(tf-t0)/CLOCKS_PER_SEC<<" s"<<endl;
    t0=clock();
    ToutEnUn_LectureFichier("Test20S.txt","Test20S-AP",1.);
    tf=clock();
    cout<<"Temps de calcul : "<<float(tf-t0)/CLOCKS_PER_SEC<<" s"<<endl;

    //Cas 40 Sommets :
    t0=clock();
    ToutEnUn_LectureFichier("Test40S.txt","Test40S-SP");
    tf=clock();
    cout<<"Temps de calcul : "<<float(tf-t0)/CLOCKS_PER_SEC<<" s"<<endl;
    t0=clock();
    ToutEnUn_LectureFichier("Test40S.txt","Test40S-AP",1.);
    tf=clock();
    cout<<"Temps de calcul : "<<float(tf-t0)/CLOCKS_PER_SEC<<" s"<<endl;
*/



    //
    //Espace utilisateur :
    //














    return 0;
}
