#include "Padding.h"

// Attention, le rayon r ne doit pas être trop grand !

Obstacle Padding(const Obstacle& Obs,double r)
{
    int n = Obs.NombreSommets();
    int NbSomPad;
    vector<Sommet> SomPad;
    Segment normale_deb = Obs.NormalesObs()[n-1],normale_fin = Obs.NormalesObs()[0]; // On calcule pour le premier point
    Sommet Transl_deb = VecDir(normale_deb), Transl_fin = VecDir(normale_fin);
    Sommet Extremite_deb = Obs.CoordonneesSommets()[0];
    Sommet NouvSom_deb = Extremite_deb+r*Transl_deb, NouvSom_fin = Extremite_deb+r*Transl_fin;
    double det_deb = (NouvSom_deb(1)-Extremite_deb(1))*(NouvSom_fin(2)-Extremite_deb(2))-(NouvSom_fin(1)-Extremite_deb(1))*(NouvSom_deb(2)-Extremite_deb(2));

    if (det_deb < 0)                // On regarde si il y a concavité au premier sommet
    {
        Sommet NouvSom1bis = Obs.CoordonneesSommets()[n-1]+r*Transl_deb;
        Sommet NouvSom2bis = Obs.CotesObstacle()[0](2)+r*Transl_fin;
        Segment Seg1bis(NouvSom_deb,NouvSom1bis);
        Segment Seg2bis(NouvSom_fin,NouvSom2bis);
        Sommet PtConcav = InterSeg(Seg1bis,Seg2bis);
        SomPad.push_back(PtConcav);
    }
    else {SomPad.push_back(NouvSom_fin);}
    for (int i=1;i<n;i++)
    {
        Segment normale1 = Obs.NormalesObs()[i-1], normale2 = Obs.NormalesObs()[i];
        Sommet Transl1 = VecDir(normale1), Transl2 = VecDir(normale2);
        Sommet Extremite = Obs.CoordonneesSommets()[i];
        Sommet NouvSom1 = Extremite+r*Transl1;
        Sommet NouvSom2 = Extremite+r*Transl2;
        Segment Seg1(Extremite,NouvSom1), Seg2(Extremite,NouvSom2);
        double ps1 = prodscal(VecDir(Seg1),VecDir(Seg2));
        double theta = acos(ps1 / (module(Seg1)*module(Seg2)));             // calculer l'angle par le produit scalaire entre les 2 normales
        double det = (NouvSom1(1)-Extremite(1))*(NouvSom2(2)-Extremite(2))-(NouvSom2(1)-Extremite(1))*(NouvSom1(2)-Extremite(2));
        if (det >= 0)                                          // la base des vecteurs dirigés par les segments Seg1 et Seg 2 est directe
        {                                                      // l'arc de cercle discrétisé en 8 segments est tourné vers l'extérieur
           SomPad.push_back(NouvSom1);
            for (int j=1;j<8;j++)
            {
                Segment Tourne = Rotation(Seg1,theta*j/8);
                SomPad.push_back(Tourne(2));
            }
            SomPad.push_back(NouvSom2);
        }
        else
        {
            Sommet NouvSom1bis = Obs.CoordonneesSommets()[i-1]+r*Transl1;     // On translate les deux segments selon leurs normales
            Sommet NouvSom2bis = Obs.CotesObstacle()[i](2)+r*Transl2;
            Segment Seg1bis(NouvSom1,NouvSom1bis);                            // On créé alors deux nouveaux segments, on calcule leur pt d'intersection
            Segment Seg2bis(NouvSom2,NouvSom2bis);
            Sommet PtConcav = InterSeg(Seg1bis,Seg2bis);
            SomPad.push_back(PtConcav);
        }
    }
    // Discrétiser l'arc de cercle si pas de concavité au premier point
    if (det_deb >= 0)
    {
        SomPad.push_back(NouvSom_deb);
        double ps = (NouvSom_deb(1)-Extremite_deb(1))*(NouvSom_fin(1)-Extremite_deb(1))+((NouvSom_deb(2)-Extremite_deb(2))*(NouvSom_fin(2)-Extremite_deb(2)));
        Segment Seg1(Extremite_deb,NouvSom_deb), Seg2(Extremite_deb,NouvSom_fin);
        double theta = acos(ps / (module(Seg1)*module(Seg2)));
        for (int j=1;j<8;j++)
        {
            Segment Tourne = Rotation(Seg1,theta*j/8);
            SomPad.push_back(Tourne(2));
        }
    }
    NbSomPad = SomPad.size();
    Obstacle Pad(NbSomPad,SomPad);
    return Pad;
}
