//une fct pour la lecture du fichier
//une fct pour le calcul de trajectoire (avec sous-fct)
//une fct pour afficher le résultat

// une struct position du robot (x,y,z)
// une struct angle du robot
// une struct infos du robot ()

// nb de pas en translation : diamètre = 75 mm, périmètre = 75 * π mm = 235.62 mm nb de pas par rotation = 100 => 1 pas = 2.3562 mm
// nb de pas en rotation : L_arc : theta(angle de rotation) * 2πr = environ 2,36 mm par pas => theta = 360*L_arc/(2πr) = 1,08°
//translation : moteur droit +, moteur gauche -
//rotation : moteur droit +, moteur gauche + pour tourner à gauche, moteur droit -, moteur gauche - pour tourner à droite

#include "header_robot.h"

// fct de lecture du fichier (v1)
void lecture_fichier() {
    // code pour lire le fichier et stocker les données dans les structures
    FILE *fichier;
    double diam = 0, pas = 0, largeur = 0;
    char ligne[500];
    char *p;
    char separateur[]=" ";
    fichier = fopen("trajectoire.txt", "r");
    while (fgets(ligne, 499, fichier) != NULL)
    {
    p = strtok(ligne, separateur);

    while (p != NULL)
    {
        printf("%s\n", ligne);
        if (strcmp(p, "DIAM") == 0)
        {
            p = strtok(NULL, separateur);
            diam = atof(p);
        }
        else if (strcmp(p, "NB_PAS") == 0)
        {
            p = strtok(NULL, separateur);
            pas = atof(p);
        }
        else if (strcmp(p, "LARGEUR") == 0)
        {
            p = strtok(NULL, separateur);
            largeur = atof(p);
        }
        else
        {
            p = strtok(NULL, separateur);
        }
    }
}
    fclose(fichier);
    printf("%lf %lf %lf\n", diam, pas, largeur);
}


// fct de lecture du fichier (v2)
void lecture_fichier_2(robot *mon_robot, const char *nom_fichier) {
    //Déclaration du pointeur pour la lecture du fichier
    FILE *fp = fopen(nom_fichier, "r");
    
    // Déclaration des variables pour lecture et le découpage ligne par ligne
    char ligne[200];
    char sep[] = " "; 
    char *p = NULL; 
    int i = 0;

    // Lecture ligne par ligne du fichier
    while (fgets(ligne, 200, fp) != NULL) {
        
        //découpage de la ligne
        p = strtok(ligne, sep);
        
        // Attribution des valeurs en fonction des mots clés en début de ligne
        if (strcmp(p, "DIAM") == 0) {
            p = strtok(NULL, sep); // On passe au jeton suivant
            mon_robot->diam = atoi(p); // Transformation en entier 
        }
        else if (strcmp(p, "NB_PAS") == 0) { 
            /*while(p != NULL && atoi(p) == 0) */ p = strtok(NULL, sep);
            if (p != NULL) mon_robot->nb_pas = atoi(p);
        }

        else if (strcmp(p, "LARG") == 0) {
            /*while(p != NULL && atoi(p) == 0) */ p = strtok(NULL, sep);
            if (p != NULL) mon_robot->larg = atoi(p);
        }

        else if (strcmp(p, "P_ORI") == 0) {
            p = strtok(NULL, sep); mon_robot->point_origine.position.x = atoi(p);
            p = strtok(NULL, sep); mon_robot->point_origine.position.y = atoi(p);
            p = strtok(NULL, sep); mon_robot->point_origine.position.z = atoi(p);
            mon_robot->point_origine.a_position = true;
        }

        else if (strcmp(p, "O_ORI") == 0) {
            p = strtok(NULL, sep); mon_robot->point_origine.orientation.o_x = atoi(p);
            p = strtok(NULL, sep); mon_robot->point_origine.orientation.o_y = atoi(p);
            p = strtok(NULL, sep); mon_robot->point_origine.orientation.o_z = atoi(p);
            mon_robot->point_origine.a_orientation = true;
        }

        else if (strcmp(p, "NB_POINTS") == 0) {
            p = strtok(NULL, sep);
            if (p != NULL) {
                mon_robot->nb_points = atoi(p);
                // Allocation dynamique avec le nb de points
                mon_robot->points = (point_robot *) malloc(mon_robot->nb_points * sizeof(point_robot));
            }
        }

        else if (strcmp(p, "P_FIN") == 0) {
            p = strtok(NULL, sep); mon_robot->point_fin.position.x = atoi(p);
            p = strtok(NULL, sep); mon_robot->point_fin.position.y = atoi(p);
            p = strtok(NULL, sep); mon_robot->point_fin.position.z = atoi(p);
            mon_robot->point_fin.a_position = true;
        }

        else if (strcmp(p, "O_FIN") == 0) {
            p = strtok(NULL, sep);mon_robot->point_fin.orientation.o_x = atoi(p);
            p = strtok(NULL, sep); mon_robot->point_fin.orientation.o_y = atoi(p);
            p = strtok(NULL, sep); mon_robot->point_fin.orientation.o_z = atoi(p);
            mon_robot->point_fin.a_orientation = true;
        }


        else if (p[0] == 'P' && p[1] != '_') { //Pour détecter les points intermédiaires
            // On ne sort pas de la taille du tableau alloué
            if (i < mon_robot->nb_points && mon_robot->points != NULL) {
                p = strtok(NULL, sep); if (p != NULL) mon_robot->points[i].position.x = atoi(p);
                p = strtok(NULL, sep); if (p != NULL) mon_robot->points[i].position.y = atoi(p);
                p = strtok(NULL, sep); if (p != NULL) mon_robot->points[i].position.z = atoi(p);
                mon_robot->points[i].a_position = true;
                i++; // On incrémente pour le prochain point
            }
        }
    }

    // Fermeture du fichier à la fin
    fclose(fp);
}




/*
int main() {
    //initilisation de la structure
    robot mon_robot;
    mon_robot.points = NULL;

    //Appel de la fct
    lecture_fichier_2(&mon_robot, "trajectoire.txt");

    //Affichage infos robot
    printf("Diametre : %d mm\n", mon_robot.diam);
    printf("Nb pas par tour : %d\n", mon_robot.nb_pas);
    printf("Ecartement : %d mm\n", mon_robot.larg);

    //Affichage position et orientation pt d'origine
        printf("\n  Origine \n");

        printf("Position : X=%d, Y=%d, Z=%d\n",mon_robot.point_origine.position.x, mon_robot.point_origine.position.y,mon_robot.point_origine.position.z);

        printf("Orientation : o_x=%d, o_y=%d, o_z=%d\n",mon_robot.point_origine.orientation.o_x,mon_robot.point_origine.orientation.o_y, mon_robot.point_origine.orientation.o_z);

    //Affichage de tous les points
    printf("\n nb de points : %d \n", mon_robot.nb_points);

    for (int i = 0; i < mon_robot.nb_points; i++) {
        if (mon_robot.points[i].a_position) {
            printf("P%d : X=%d, Y=%d, Z=%d\n", i+1,mon_robot.points[i].position.x,mon_robot.points[i].position.y,mon_robot.points[i].position.z);
        }
    }

    //Affichage position et orientation d'arrivée
    printf("\n Arrivee\n");

    printf("Position : X=%d, Y=%d, Z=%d\n",mon_robot.point_fin.position.x, mon_robot.point_fin.position.y,mon_robot.point_fin.position.z);

    printf("Orientation : o_x=%d, o_y=%d, o_z=%d\n",mon_robot.point_fin.orientation.o_x,mon_robot.point_fin.orientation.o_y,mon_robot.point_fin.orientation.o_z);
    
    free(mon_robot.points); // Liberation de la memoire

    return 0;
}
*/