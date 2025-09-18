# -*- coding: utf-8 -*-
"""
Created on Tue Jan 31 15:08:30 2023

@author: Dylan
"""
import numpy as np
from matplotlib import pyplot as plt
from shapely.geometry.polygon import Polygon
from descartes import PolygonPatch

File="D:\Cours\Master 1\Semestre 2\SIM202 - Projet de Simulation Numérique\Projet\Test40S-AP.txt"
    #MonFlux.txt"

with open(File,"r") as Data:
    content = Data.read()
    

#On divise la liste en morceau
DataString=content.split()
#print(DataString)

##Recuperation des points de départ et d'arrivée
x0=float(DataString[1])
y0=float(DataString[2])

xf=float(DataString[4])
yf=float(DataString[5])





TailleListe=len(DataString)
#On se positionne sur le 8ieme élément de DataString qui sera TOUJOURS le nombre d'obstacles.
PositionnementLigne = 7
NombreObstacles=int(DataString[PositionnementLigne])

#On récupère ensuite les obstacles :
PositionnementLigne = PositionnementLigne+1

Obstacles=[] #On crée un liste vide qui gérera les obstacles
#On fait une boucle sur les obstacles
for i in range(1,NombreObstacles+1):
    
    #Positionnement sur le nombre de côté -> ligne suivante :
    PositionnementLigne = PositionnementLigne+1
    NbCote=int(DataString[PositionnementLigne])
    Sommets=np.zeros((NbCote,2))
    
    #On fait une boucle sur les côtés de l'obstacle courant et on récupère chaque coordonnées
    for j in range(NbCote):
        #On se positionne sur la coordonnées des abscisses :
        PositionnementLigne=PositionnementLigne+1
        Sommets[j,0]=float(DataString[PositionnementLigne])
        
        #On se positionne sur la coordonnées des ordonnées :
        PositionnementLigne=PositionnementLigne+1
        Sommets[j,1]=float(DataString[PositionnementLigne])
    
    #On se positionne sur "Obstacle..." -> ligne suivante :
    PositionnementLigne=PositionnementLigne+1 
    #On ajoute l'obstacle courant à la liste qui gère les obstacles
    Obstacles.append(Sommets)



#On teste si il existe un chemin (c'est à dire si il reste des données dans la liste)
#Si c'est le cas, on récupère ce chemin :
if(PositionnementLigne != TailleListe):
    #On crée une matrice contenant les coordonnées du chemin :
    #Le chemin est composé de n points où n vaut la différence entre le nombre d'éléments total de la liste 
    #et le nombre d'éléments restants, le tout divisé par deux (car chaque point à deux coordonnées)
    n = (TailleListe - PositionnementLigne)/2
    n = int(n) #conversion en un entier (car sinon le type par défaut est un float)
    CheminX=np.zeros((n,1)) #vecteur des abscisses
    CheminY=np.zeros((n,1)) #vecteur des ordonnées
    k=0 #indice de ligne dans la matrice Chemin
    
    while (PositionnementLigne < TailleListe-1):
        
        #On se positionne sur l'élément suivant - on récupère les abscisses :
        PositionnementLigne=PositionnementLigne+1
        CheminX[k,0]=float(DataString[PositionnementLigne])
        
        #On se positionne sur l'élément suivant - on récupère les ordonnées :
        PositionnementLigne=PositionnementLigne+1
        CheminY[k,0]=float(DataString[PositionnementLigne])
        
        k=k+1 #on incrémente la ligne de la matrice
    
    #Si il n'y a pas de chemin, on initialise tout de même un chemin avec le point de départ pour la suite
else:
    CheminX=x0
    CheminY=y0
        

"""
On réalise maintenant le plot de la situation :
"""

def Plot(xDepart,yDepart,xArrivee,yArrivee,NbObs, ListeObstacles,CheminX,CheminY):
    
    
    

    fig = plt.figure(1,figsize=(15,15), dpi=90)
    ax=fig.add_subplot(111)
    for Obs in ListeObstacles:
        #Generation d'une couleur aléatoirement
        couleur= tuple(np.random.choice(range(0, 2), size=3))
        ObsGrph=Polygon(Obs)
        
        ObsGrphPatch=PolygonPatch(ObsGrph,fc=couleur,ec='black',alpha=0.6,linewidth=2)
        ax.add_patch(ObsGrphPatch)
    
    
    plt.plot(CheminX,CheminY,color='green',label='Plus court Chemin',linewidth=3)
    plt.plot(xDepart,yDepart,'.r',markersize=30,linewidth=10,label='Point de départ')
    plt.plot(xArrivee,yArrivee,'.b',markersize=30,linewidth=10,label='Point d\'arrivée')
    plt.grid()
    plt.axis()
    plt.legend(fontsize=20)
    #Si jamais on a besoin de redimensionner le graphe
    #xrange = [-1, xlim]
    #yrange = [-1, ylim]
    #ax.set_xlim(*xrange)
    #ax.set_ylim(*yrange)
    ax.set_aspect(1)
    plt.savefig('SituationPlusCoursChemin.png')
    return plt.show()

Plot(x0,y0,xf,yf,NombreObstacles,Obstacles,CheminX,CheminY)






