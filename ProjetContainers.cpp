#include "ProjetContainers.h"

//
////
////Classe Sommet :
////
//

Sommet::Sommet(double x,double y)
{
    Coor[0]=x;
    Coor[1]=y;
}


Sommet::Sommet(const Sommet& S)
{
    Coor=S.Coor;
}

void Sommet::print(ostream& out) const
{
    out<<"("<<Coor[0]<<","<<Coor[1]<<")";
}

ostream& operator <<(ostream& out,const Sommet& S)
{
    S.print(out);
    return out;
}

istream& operator >>(istream& is, Sommet& S)
{
    cout<<"abscisse : ";
    is>>S(1);
    cout<<"ordonnee : ";
    is>>S(2);
    return is;
}

bool operator==(const Sommet& S1,const Sommet& S2)
{
    if((S1(1)==S2(1)) && (S1(2)==S2(2))) return true;
    return false;
}
bool operator!=(const Sommet& S1,const Sommet& S2)
{
    return !(S1==S2);
}

//Opérations classiques :
Sommet& Sommet::operator+=(const Sommet& S)
{
    Coor[0]+=S.Coor[0];
    Coor[1]+=S.Coor[1];
    return *this;
}

Sommet& Sommet::operator-=(const Sommet& S)
{
    Coor[0]-=S.Coor[0];
    Coor[1]-=S.Coor[1];
    return *this;
}

Sommet& Sommet::operator*=(double a)
{
    Coor[0]*=a;
    Coor[1]*=a;
    return *this;
}

Sommet& Sommet::operator/=(double a)
{
    if(a==0)
    {
        cout<<"Division par 0"<<endl;
        exit(-1);
    }
    Coor[0]/=a;
    Coor[1]/=a;
    return *this;
}


Sommet operator+(const Sommet& S)
{
    return S;
}

Sommet operator-(const Sommet& S)
{
    Sommet SF(S);
    return SF*=-1;
}

Sommet operator+(const Sommet& S1,const Sommet& S2)
{
    Sommet SF(S1);
    return SF+=S2;
}

Sommet operator-(const Sommet& S1,const Sommet& S2)
{
    Sommet SF(S1);
    return SF-=S2;
}

Sommet operator*(const Sommet& S,double a)
{
    Sommet SF(S);
    return SF*=a;
}
Sommet operator*(double a,const Sommet& S)
{
    return S*a;
}
Sommet operator/(const Sommet& S,double a)
{
    Sommet SF(S);
    return SF/=a;
}

double module(const Sommet& S1,const Sommet& S2)
{
    double r=(S2(1)-S1(1))*(S2(1)-S1(1)) + (S2(2)-S1(2))*(S2(2)-S1(2));
    return sqrt(r);
}

void print(const vector<Sommet>& List)
{
    cout << "Liste des sommets : " << endl;
    int n = List.size();
    for (int i=0;i<n;i++) {cout << "(" << List[i](1) << "," << List[i](2) << ")," << endl; }
    cout << "Abscisses : " << endl;
    for (int i=0;i<n-1;i++) {cout  << List[i](1) << "," ; }
    cout << List[n-1](1) << endl;
    cout << "Ordonnees : " << endl;
    for (int i=0;i<n-1;i++) {cout  << List[i](2) << "," ; }
    cout << List[n-1](2) << endl;
}









//
////
////Classe Segment :
////
//

Segment::Segment(const Sommet& S1,const Sommet& S2,const string& na)
{
    Seg[0]=S1;
    Seg[1]=S2;
    name=na;
}

Segment::Segment(const Segment& S)
{
    name=S.name;
    Seg=S.Seg;
}

Segment& Segment::operator= (const Segment& S)
{
    name=S.name;
    Seg=S.Seg;
    return *this;
}

void Segment::print(ostream& out) const
{
    out<<"Segment "<<name<<" : "<<"[("<<Seg[0](1)<<","<<Seg[0](2)<<")"<<","<<"("<<Seg[1](1)<<","<<Seg[1](2)<<")]"<<endl;
}


ostream& operator<<(ostream& out,const Segment& S)
{
    S.print(out);
    return out;
}

istream& operator >>(istream& is, Segment& S)
{
    cout<<"Entrez le premier sommet : ";
    is>>S(1);
    cout<<"Entrez le second sommet : ";
    is>>S(2);
    return is;
}

bool operator==(const Segment& S,const Segment& T)
{
    if((S(1)==T(1)) &&(S(2)==T(2))) return true;
    return false;
}

bool operator!=(const Segment& S,const Segment& T)
{
    return !(S==T);
}

double prodscal(const Sommet& S1,const Sommet& S2) {return S1(1)*S2(1)+S1(2)*S2(2);}
double module(const Segment& S)
{
    double x = S(2)(1)-S(1)(1);
    double y = S(2)(2)-S(1)(2);
    return sqrt(x*x+y*y);
}

//On fait une fonction qui détermine l'intersection entre 2 segments si elle existe :
//double infinite = numeric_limits<double>::infinity(); //on crée un point situé à l'infini

Sommet InterSeg(const Segment& S1, const Segment& S2)
{
    Sommet point(0.,0.);
    double xA = S1(1)(1),xB = S1(2)(1),xC = S2(1)(1),xD = S2(2)(1);
    double yA = S1(1)(2),yB = S1(2)(2),yC = S2(1)(2),yD = S2(2)(2);
    double det = (xD-xC)*(yB-yA)-(xB-xA)*(yD-yC);
    if (det == 0) {point(1)=numeric_limits<double>::infinity(),point(2)=numeric_limits<double>::infinity();}
    else
    {
    double t1 = ((xC-xA)*(yC-yD)+(xD-xC)*(yC-yA))/det;
    double t2 = ((xC-xA)*(yA-yB)+(xB-xA)*(yC-yA))/det;
    if ((t1 < 0) || (t1 > 1) || (t2 < 0) || (t2 > 1 ))
    {point(1)=numeric_limits<double>::infinity(),point(2)=numeric_limits<double>::infinity();}
    else
    {
    point(1) = xA + t1*(xB-xA);
    point(2) = yA + t1*(yB-yA);
    }
    }
    return point;
}

bool InclusSeg(const Segment& AB, const Segment& CD)  // fonctionne quelque soit le "sens" du segment
{
    double xA = AB(1)(1),xB = AB(2)(1),xC = CD(1)(1),xD = CD(2)(1);
    double yA = AB(1)(2),yB = AB(2)(2),yC = CD(1)(2),yD = CD(2)(2);
    bool b1 = (abs((xA-xC)*(yD-yC)-(yA-yC)*(xD-xC)) < 1E-10), b2 = (abs((xB-xC)*(yD-yC)-(yB-yC)*(xD-xC))< 1E-10 );
    bool b3 = (xA <= xD), b4 = (xA >= xC), b5 = (xB <= xD), b6 = (xB >= xC);
    bool b7 = (abs((xA-xD)*(yC-yD)-(yA-yD)*(xC-xD)) < 1E-10), b8 = (abs((xB-xD)*(yC-yD)-(yB-yD)*(xC-xD))< 1E-10 );
    bool b9 = (xA <= xC), b10 = (xA >= xD), b11 = (xB <= xC), b12 = (xB >= xD);
    return ((b1 && b2 && b3 && b4 && b5 && b6) || (b7 && b8 && b9 && b10 && b11 && b12));
}


Segment Rotation(const Segment& S, double theta)
{
    Sommet B((S(2)(1)-S(1)(1))*cos(theta)-sin(theta)*(S(2)(2)-S(1)(2)),(S(2)(1)-S(1)(1))*sin(theta)+cos(theta)*(S(2)(2)-S(1)(2)));
    B += S(1);
    Segment tourne(S(1),B,"tourne");
    return tourne;
}

double DistSeg(const Segment& AB, const Sommet& C)
{
    double xA = AB(1)(1),xB = AB(2)(1),xC = C(1);
    double yA = AB(1)(2),yB = AB(2)(2),yC = C(2);
    double ps = (xB-xA)*(xC-xA)+(yB-yA)*(yC-yA); // prod scal des vecteurs AB et AC
    double t = ps / (module(AB)*module(AB));   // On repère P sur la droite dirigée par AB
    t = min(max(0.,t),1.);                        // On décale P sur le segment si il n'est pas dedans
    Sommet P(xA+t*(xB-xA),yA+t*(yB-yA)); Segment CP(C,P);
    return module(CP);
}

Sommet VecDir(const Segment& AB)
{
    double dirx = AB(2)(1)-AB(1)(1);
    double diry = AB(2)(2)-AB(1)(2);
    Sommet Dir(dirx,diry);
    return Dir;
}

bool exist(vector<Sommet> A,vector<Sommet> B)
{
    for (auto a : A)
    {if (find(B.begin(),B.end(),a) != B.end()) {return true;}}
    return false;
}

double ProduitVectoriel(const Segment& AB,const Segment& CD)
{
    //L'ordre des segments est important :
    Sommet N1 = VecDir(AB);
    Sommet N2 = VecDir(CD);
    double PV = N1(1)*N2(2)-N1(2)*N2(1);
    return PV;
}




//
////
////Classe Obstacle :
////
//

Obstacle::Obstacle(int N,const vector<Sommet>& V)
{
    int n = V.size();
    if(N!=n)
    {
        cout<<"Nombre de sommets et taille de l'obstacle incompatibles"<<endl;
        exit(-1);
    }
    if(N < 3)
    {
        cout<<"Un obstacle necessite au moins trois sommets"<<endl;
        exit(-1);
    }
    NbSommets=N;
    //Instanciation des sommets :
    CoorS.resize(N);
    for(int i=0;i<N;i++) CoorS[i]=V[i];
    //Instanciation des côtés avec un nom de la forme "i-i+1"
    for(int i=1;i<N;i++)
    {
        string s = to_string(i);
        string ss = to_string(i+1);
        string name = s+"-"+ss;
        Sommet S1=V[i-1],S2=V[i];
        Segment CT(S1,S2,name);
        Cotes.push_back(CT);
    }
    string s = to_string(N);
    string ss = to_string(1);
    string name = s+"-"+ss;
    Sommet S1=V[N-1],S2=V[0];
    Segment CT(S1,S2,name);
    Cotes.push_back(CT);

    //Calcul des normales stockées sous forme de segment avec un nom de la forme "Nrml_i-i+1"
    for(int i=1;i<N;i++)
    {
        string s = to_string(i);
        string ss = to_string(i+1);
        string nom = "Nrml_"+s+"-"+ss;
        //Rotation d'angle pi/2 :
        //le premier point de la normale est le milieu du segment en cours
        double x1 = (V[i-1](1)+V[i](1))/2.;
        double y1 = (V[i-1](2)+V[i](2))/2.;
        //Rotation d'angle pi/2 pour le premier point du sommet en cours
        //On calcule d'abord le vecteur reliant le milieu du segment en cours et le premier côté
        double x2 = V[i-1](1)-x1;
        double y2 = V[i-1](2)-y1;
        //On fait la rotation de ce vecteur puis on le somme au premier sommet pour avoir un segment formé par deux points distincts
        double x3 = -y2;
        double y3 = x2;
        double norme = sqrt(x3*x3+y3*y3); //calcul de la norme pour faire un vecteur normal de norme 1
        x3/=norme;
        y3/=norme;
        Sommet S1(x1,y1),S2(x3+x1,y3+y1);
        Segment CT(S1,S2,nom);
        Normales.push_back(CT);
    }
    s = to_string(N);
    ss = to_string(1);
    string nom = "Nrml_"+s+"-"+ss;
    //Rotation d'angle pi/2 :
    //le premier point de la normale est le milieu du segment en cours
    double x1 = (V[N-1](1)+V[0](1))/2.;
    double y1 = (V[N-1](2)+V[0](2))/2.;
    //Rotation d'angle pi/2 pour le premier point du sommet en cours
    //On calcule d'abord le vecteur reliant le milieu du segment en cours et le premier côté
    double x2 = V[N-1](1)-x1;
    double y2 = V[N-1](2)-y1;
    //On fait la rotation de ce vecteur puis on le somme au premier sommet pour avoir un segment formé par deux points distincts
    double x3 = -y2;
    double y3 = x2;
    double norme = sqrt(x3*x3+y3*y3); //calcul de la norme pour faire un vecteur normal de norme 1
    x3/=norme;
    y3/=norme;
    Sommet Z1(x1,y1),Z2(x3+x1,y3+y1);
    Segment ST(Z1,Z2,nom);
    Normales.push_back(ST);
}

bool Obstacle::inBoundary(const Sommet& S) const
{
    for (int i=0;i<NbSommets;i++)
    {if (abs(DistSeg(Cotes[i],S)) < 1E-10) {return true;}}
    return false;
}

bool Obstacle::Interior(const Sommet& S) const
{
    if (inBoundary(S)) {return false;}
    double horizx = rand() % 10000 + 10000; // Evite les mauvaises initialisations
    double horizy = rand() % 10000 + 10000;
    Sommet Horizon(horizx,horizy);  // On suppose qu'on se limite à une région de taille raisonnable
    Segment Demidroite(S,Horizon);
    Sommet INF(numeric_limits<double>::infinity(),numeric_limits<double>::infinity());
    vector<Sommet> List;
    for (int i=0;i<NbSommets;i++)
    {   Sommet P = InterSeg(Cotes[i],Demidroite);
        if (P != INF) {List.push_back(P);}}
    while(exist(CoorS,List))
    {
        Segment Demidroite = Rotation(Demidroite,acos(-1)/(sqrt(2)*100)); // On fait tourner la demi-droite par un petit angle tant qu'elle
        List.resize(0);                                                  // intersecte l'obstacle sur un de ses sommets + multiple irrationnel de pi
        for (int i=0;i<NbSommets;i++)                                    // pour ne pas retomber sur le 1er point.
        {   Sommet P = InterSeg(Cotes[i],Demidroite);
            if (P != INF) {List.push_back(P);}
        }}
    return (List.size()%2 == 1); // Le point est à l'intérieur ssi le nombre d'intersections avec la frontière sans les sommets est impair
}


//Puis on propose la fonction d'intersection avec l'obstacle et qui détermine sur quel côté la première intersection à lieu :
bool Obstacle::DetecIntersec(const Segment& S)
{
    for(int i=0;i<NbSommets;i++) {if (InclusSeg(S,Cotes[i])) {return false;}}
    bool int1 = Interior(S(1)), int2 = Interior(S(2));
    if (int1 || int2) {//cout << "Pas de trajectoire valide" << endl;
            return true;}
    bool b1 = inBoundary(S(1)), b2 = inBoundary(S(2));
    bool ext1 = (!b1 && !int1), ext2 = (!b2 && !int2);
    double eps = pow(10,-6);
    Sommet INF(numeric_limits<double>::infinity(),numeric_limits<double>::infinity());
    vector<Sommet> List;
    for(int i=0;i<NbSommets;i++)
    {
        Sommet P = InterSeg(Cotes[i],S);
        auto it = find(List.begin(),List.end(),P); // Pour tester si P est déjà dans List
        if ((P != INF && (it == List.end())))
        {List.push_back(P);}
    }
    if ((b1 || b2) && (ext1 || ext2) && (List.size()==1)) {return false;} // Cas 1 pt border 1 pt ext avec une seule inter à la frontière
    for (int j=0;j<int(List.size());j++)
    {
        Sommet ProcheG = eps*S(1)+(1-eps)*List[j];
        Sommet ProcheD = eps*S(2)+(1-eps)*List[j];                  // On regarde si on est dans l'intérieur sur un petit voisinage à gauche et à droite
        if (Interior(ProcheG) || Interior(ProcheD)) {return true;}  // pour chaque pt d'intersection
    }
    return false;
}

bool ObsCollide(const Obstacle& A, const Obstacle& B)
{
    int nA = A.NombreSommets(), nB = B.NombreSommets();
    for (int i=0;i<nA;i++)
    {
        Sommet pA = A.CoordonneesSommets()[i];
        bool int1 = B.Interior(pA);
        bool b1 = B.inBoundary(pA);
        if (int1 || b1) {return true;}
    }
    for (int j=0;j<nB;j++)
    {
        Sommet pB = B.CoordonneesSommets()[j];
        bool int2 = A.Interior(pB);
        bool b2 = A.inBoundary(pB);
        if (int2 || b2) {return true;}
    }
    return false;
}


void Obstacle::print(ostream& out) const
{
    out<<"Obstacle avec : "<<NbSommets<<" sommets/cotes"<<endl;
    out<<"Liste sommets : "<<endl;
    for (int i=0;i<NbSommets;i++)
    {
        out<<"Sommet "<<i+1<<" : "<<CoorS[i]<<endl;
    }
    out<<"Liste cotes : "<<endl;
    for (int i=0;i<NbSommets;i++)
    {
        out<<"Cote "<<i+1<<" : "<<Cotes[i];//<<endl;
    }
    out<<"Liste normales : "<<endl;
    for (int i=0;i<NbSommets;i++)
    {
        out<<"Normale "<<i+1<<" : "<<Normales[i];//<<endl;
    }
}

ostream& operator<<(ostream& out,const Obstacle& Obst)
{
    Obst.print(out);
    return out;
}

bool operator == (const Obstacle& Obs1,const Obstacle& Obs2)
{
    int n = Obs1.NombreSommets();
    int m = Obs2.NombreSommets();
    if(n!=m) return false;

    //On considère dans notre cadre d'étude que deux obstacles sont égaux ssi ils ont les mêmes sommets numérotés dans le même ordre.
    for(int i=0;i<n;i++)
    {
        if(Obs1.CoordonneesSommets()[i] != Obs2.CoordonneesSommets()[i]) return false;
    }
    return true;
}
bool operator != (const Obstacle& Obs1,const Obstacle& Obs2)
{
    return !(Obs1 == Obs2);
}
Obstacle FusionObstacle(const Obstacle& Obs1,const Obstacle& Obs2)
{
    vector<Sommet> NewListeSommetsObs;
    const Obstacle* ObstacleParcouru = &Obs1;
    const Obstacle* AutreObstacle = &Obs2;
    const Obstacle* ObstacleIntermediaire;

    Sommet Infinite(numeric_limits<double>::infinity(),numeric_limits<double>::infinity()); //On crée le point infini
    Sommet SommetInitial;
    int Position = 0; //On crée un curseur qui nous permettra de nous repérer sur un obstacle

    //On teste si le premier obstacle est inclus dans l'autre, ie si tous ses sommets sont inclus dans l'autre obstacle
    for(int i=0;i<Obs1.NombreSommets();i++)
    {
        //On test si le sommet i de l'obstacle 1 est dans l'obstacle 2
        if(((Obs2.Interior((Obs1.CoordonneesSommets()[i])))||(Obs2.inBoundary(Obs1.CoordonneesSommets()[i])))==false)
        {

            NewListeSommetsObs.push_back((Obs1.CoordonneesSommets()[i])); //on se positionne sur le premier sommet à l'extérieur du second obstacle
            Position = i;
            SommetInitial=(Obs1.CoordonneesSommets()[i]); //On repère définitivement le sommet initial pour déterminer ensuite lorsque l'on a fait le tour
            break; //On sort de la boucle si le sommet est à l'extérieur
        }
    }
    //Si tous les sommets de l'obstacle 1 sont à l'intérieur, alors l'obstacle 1 est contenu dans l'obstacle 2
    if(NewListeSommetsObs.size()==0)
    {
        return Obs2;
    }
    NewListeSommetsObs.pop_back(); //On retire le sommet ajouté

    //Si ce n'est pas le cas, on se place sur le sommet situé à l'extérieur de l'obstacle 2.
    //On parcourt ensuite l'obstacle 1. A chaque itération, on regarde si le sommet courant k est à l'intérieur de l'autre obstacle. Si ce n'est pas le
    //cas, on ajoute ce sommet à NewListeSommetsObs et on se place sur le sommet suivant et on refait le test. Si le sommet k sur lequel on se trouve est
    //à l'intérieur de l'obstacle, on calcule le ou les points d'intersection entre le côté de l'obstacle parcouru issu du sommet k-1,
    // avec l'autre obstacle. Parmi tous ces points d'intersection, on choisit celui qui minimise la distance avec le sommet k-1.
    //On itère ce procédè jusqu'à retourner sur le point initial.
    //On teste ensuite si il y a une intersection avec le second obstacle, si c'est le cas on se place sur le second obstacle.

    int Iteration=0;
    bool STOP = false; //Critère d'arrêt de la boucle while

    //On s'arrête lorsque que l'on est revenu sur le point initial :
    while((STOP != true))
    {
        Iteration+=1;

        //Test si le sommet sur lequel on se trouve est dans l'intérieur (ici cela inclus le bord) de l'autre obstacle
        //Si ce n'est pas  le cas, on l'ajoute à la nouvelle liste de sommets
        if(((AutreObstacle->Interior(ObstacleParcouru->CoordonneesSommets()[Position])) || (AutreObstacle->inBoundary(ObstacleParcouru->CoordonneesSommets()[Position]))) == false)
        {
            NewListeSommetsObs.push_back((ObstacleParcouru->CoordonneesSommets()[Position]));
            //cout<<ObstacleParcouru->CoordonneesSommets()[Position]<<endl;
            //On test si le sommet ajouté est égal au sommet initial pour savoir si on a bouclé dans le cas où nous ne sommes pas à la première itération :
            if((NewListeSommetsObs.back() == SommetInitial) && (Iteration > 1))
            {
                STOP = true;
                break;
            }
        }
        else //Si le sommet courant se trouve à l'intérieur de l'autre obstacle
        {
            int NB = ObstacleParcouru->NombreSommets();
            Position = (((Position - 1) % NB)+NB)%NB; //On s'assure de rester dans le bon intervalle dans la liste de sommets de l'obstacle parcouru
        }
        //On part du Sommet repéré dernièrement et on test si le côté issu de ce sommet intersecte l'autre obstacle.
        //Si c'est le cas, on calcule tous les points d'intersection avec l'autre obstacle et on choisit celui qui minimise la distance avec le sommet courant
        //On repère avec quel côté de l'autre cette intersection a lieu et ajoute ce sommet à la liste des sommets du nouvel obstacle.
        //On se place ensuite sur l'autre obstacle, donc inverse les rôles des ostacles.
        //Si il n'y a pas d'intersection avec l'autre obstacle, on passe au sommet suivant.
        //On itère ainsi.

        //On parcours l'autre obstacle (celui sur lequel on est pas)
        Sommet PointIntersection = Infinite;
        Sommet DerniereIntersection = Infinite; //On repère le dernier point d'intersection. Initialement, il n'y en a pas.
        double distancePrecedente =  numeric_limits<double>::infinity(); //On initialise une distance infinie qui servira de référence
        int PositionIntermediaire; //On crée un entier qui repèrera une position en attente de l'affecter à autre chose.

        for(int k=0;k<(AutreObstacle->NombreSommets());k++)
        {
            //On test si le côté de l'obstacle parcouru intersecte le côté k de l'autre obstacle
            PointIntersection = InterSeg(ObstacleParcouru->CotesObstacle()[Position],AutreObstacle->CotesObstacle()[k]);
            double distance = module((ObstacleParcouru->CoordonneesSommets()[Position]),PointIntersection);

            //On calcule ensuite le produit vectoriel entre le vecteur directeur du côté courant de l'obstacle parcouru et avec le vecteur directeur
            //du segment formé par PointIntersection et le sommet extrémité du côtés de l'autre obstacle avec lequel il y a intersection.
            Segment AutreCote(PointIntersection,AutreObstacle->CoordonneesSommets()[(k+1) % (AutreObstacle->NombreSommets())]); //On s'assure de rester dans les bonnes limites avec %
            double ModuleAutreCote = module(AutreCote);
            double PV = ProduitVectoriel(ObstacleParcouru->CotesObstacle()[Position],AutreCote);

            //On stock le point d'intersection si distance est finie et est plus petite que la distance précèdente.
            //On ajoute une condition supplémentaire : il ne faut pas rentrer dans l'obstacle parcouru, donc le produit vectoriel précèdent doit être <=0,
            //et il faut que segment AutreCote est une longueur non nulle.
            //Enfin, on considère le point d'intersection comme valide, si il correpond à un sommet de l'obstacle parcouru et que distance < distancePrecedente
            bool CUnSommetDeObstacleParcouru = false;
            for(int l=0;l<ObstacleParcouru->NombreSommets();l++)
            {
                if(PointIntersection == ObstacleParcouru->CoordonneesSommets()[l])
                {
                    CUnSommetDeObstacleParcouru = true;
                    break; //on sort de la boucle dès qu'il y a correspondance.

                }
            }
            if(((distance < distancePrecedente) && (PV <= 0) && (ModuleAutreCote !=0)) || ((CUnSommetDeObstacleParcouru == true) && (distance < distancePrecedente)&& (ModuleAutreCote !=0)))
            {
                int N = AutreObstacle->NombreSommets();
                PositionIntermediaire = (k+1) % N; //La position du nouveau sommet repéré est sur le côté k sur l'autre obstacle.
                //Donc on se place sur le sommet k+1 de l'autre obstacle pour ne pas considérer la même intersection par la suite.
                //La position est prise modulo le nombre de sommet de l'autre obstacle pour pouvoir repartir du point initial si jamais.
                distancePrecedente = distance; //On actualise la valeur de la distance précèdente
                DerniereIntersection = PointIntersection;//On actualise le dernier point d'intersection.
            }
        }
        //Si il y a eu une intersection valide
        if((DerniereIntersection != Infinite))
        {
            Position = PositionIntermediaire; //on affecte la position intermédiaire
            NewListeSommetsObs.push_back(DerniereIntersection); //On stock le "bon" point d'intersection
            //cout<<DerniereIntersection<<endl;
            //Comme il y a eu intersection, on se place sur l'autre obstacle, donc on échange leur rôle.
            ObstacleIntermediaire = ObstacleParcouru; //On fait bien attention lors du changement de rôle à passer par un intermédiaire
            ObstacleParcouru = AutreObstacle;
            AutreObstacle = ObstacleIntermediaire;

            //On test si le sommet ajouté est égal au sommet initial pour savoir si on a bouclé dans le cas où nous ne sommes pas à la première itération :
            if((NewListeSommetsObs.back() == SommetInitial) && (Iteration > 1))
            {
                STOP = true;
                //break;
            }
        }
        else //Si il n'y a pas eu d'intersection valide on se place sur le sommet suivant
        {
            Position = (Position + 1)%(ObstacleParcouru->NombreSommets()); //On fait attention à prendre un nombre compris entre 0 et
            //NombreSommets-1 de l'obstacle parcouru.
        }
    }//Fin while

    //On retire le dernier Sommet de la liste car c'est le même que le premier
    NewListeSommetsObs.pop_back();
    //On crée le nouvel obstacle :
    Obstacle ObsFusion(NewListeSommetsObs.size(),NewListeSommetsObs);
    return ObsFusion;
}


vector<Obstacle> FusionObstacleListe(vector<Obstacle>& ListeObstacles)
{

    int NbObstacles = ListeObstacles.size();


    //Boucle sur la liste des obstacles : On fait cette boucle qui est le pire des cas car il y a au plus NbObstacles intersections dans une liste d'obstacle
    for(int i=0;i<NbObstacles;i++)
    {
        bool TestFusion = false; //On crée un booléen qui contrôle si il y a eu une fusion
        vector<Obstacle>::iterator itl1=ListeObstacles.begin(); //iterateur pour la première boucle
        vector<Obstacle>::iterator itl2=ListeObstacles.begin(); //iterateur pour la deuxième boucle
        auto itend=ListeObstacles.end(); //On définit correctement la "borne" d'iteration de l'iterateur

        for(; itl1!=itend;itl1++)
        {
           // Obstacle Obs1 = *itl; //On stocke le premier obstacle
            //On fait une seconde boucle qui permet de tester/fusionner l'obstacle Obs1 avec les autres obstacles de la liste
            for(; itl2!=itend;itl2++)
            {
                bool TestPreFusion = ObsCollide(*itl1,*itl2);
                if((TestPreFusion == true) && (itl1!=itl2))//On s'assure de ne invoquer la fonction de fusion d'obstacle si les itérateurs pointent sur le même obstacle
                {
                    *itl1 = FusionObstacle(*itl1,*itl2); //on remplace Obs1 par la fusion des deux dans la liste
                    TestFusion = true;
                    ListeObstacles.erase(itl2); //On supprime le second obstacle de la liste
                    break; //on sort de la boucle après la fusion
                }
            }//Fin boucle itl2

            //Si l'on vient de faire une fusion, on sort aussi de la première boucle. Et l'on recommence depuis le début.
            //Il est important de sortir des deux boucles afin de repositionner correctement les iterateurs de début et de fin car la taille de la liste évolue
            //au cours du temps
            if(TestFusion == true)
            {
                break;
            }
        }//Fin boucle itl1

        //Si l'on a plus constaté d'autre fusion, on sort de la boucle sur i
        if(TestFusion == false)
        {
            break;
        }
    }//Fin boucle sur i

    //On renvoie la liste finale
    return ListeObstacles;

}










//
////
////Classe Arc :
////
//

Arc::Arc(const Sommet& S,const Sommet& T)
{
    S1=S;
    S2=T;
    //La longueur par défaut de l'arc est celle du segment [ST]
    Segment ST(S,T);
    longueur=module(ST);
}

Arc::Arc(const Segment& S)
{
    S1=S(1);
    S2=S(2);
    longueur=module(S);
}

Arc& Arc::operator= (const Arc& A)
{
    S1=A.S1;
    S2=A.S2;
    longueur=A.longueur;
    return *this;
}

void Arc::print(ostream& out) const
{
    out<<"S1 : "<<S1<<endl;
    out<<"S2 : "<<S2<<endl;
    out<<"Longueur : "<<longueur<<endl;
}



ostream& operator<<(ostream& out,const Arc& A)
{
    A.print(out);
    return out;
}






//
////
////Classe Graphe :
////
//
Graphe::Graphe(const vector<Arc>& L_Arcs,const string na,bool tri)
{
    nom=na;
    if(tri == true)
    {
        vector<Arc> NewL_Arcs;
        auto it=L_Arcs.begin();
        for(;it!=L_Arcs.end();it++)
        {
            if((*it).longueur!=numeric_limits<double>::infinity())
            {
                NewL_Arcs.push_back(*it);
            }
        }
        ListeArcs=NewL_Arcs;
    }
    else
    {
        ListeArcs=L_Arcs;
    }
}

void Graphe::print(ostream& out) const
{
    int n=ListeArcs.size();
    out<<"Graphe "<<nom<<" comportant "<<n<<" arcs"<<endl;
    for(int i=0;i<n;i++)
    {
        out<<"Arc "<<i+1<<" : "<<endl;
        out<<ListeArcs[i]<<endl;
    }
}



ostream& operator<<(ostream& out,const Graphe& G)
{
    G.print(out);
    return out;
}

