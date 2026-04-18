#include "lecture_fichier_robot.c"

// nb de pas en translation : diamètre = 75 mm, périmètre = 75 * π mm = 235.62 mm nb de pas par rotation = 100 => 1 pas = 2.3562 mm
// nb de pas en rotation : L_arc : theta(angle de rotation) * 2πr = environ 2,36 mm par pas => theta = 360*L_arc/(2πr) = 1,08°
//translation : moteur droit +, moteur gauche -
//rotation : moteur droit +, moteur gauche + pour tourner à gauche, moteur droit -, moteur gauche - pour tourner à droite



typedef struct {
    double angle_cible_deg;
    int pas_orientation_1;
    int pas_orientation_2;
    double orientation_1_deg;
    double orientation_2_deg;
    int pas_moteur_droit_1;
    int pas_moteur_gauche_1;
    int pas_moteur_droit_2;
    int pas_moteur_gauche_2;
    bool valide;
} resultat_orientation;

resultat_orientation calcul_angle_et_orientations_proches(const robot *mon_robot,
                                                          const point_robot *point_actuel,
                                                          const point_robot *point_suivant) {
    const double pi = 3.14159265358979323846;
    double dx;
    double dy;
    double angle_par_pas_deg;
    double delta_angle_deg;
    double pas_reel;
    int pas_inf;
    int pas_sup;
    resultat_orientation resultat = {0.0, 0, 0, 0.0, 0.0, 0, 0, 0, 0, false};

    if (mon_robot == NULL || point_actuel == NULL || point_suivant == NULL ||
        mon_robot->nb_pas <= 0 || mon_robot->diam <= 0 || mon_robot->larg <= 0) {
        return resultat;
    }

    dx = (double) point_suivant->position.x - (double) point_actuel->position.x;
    dy = (double) point_suivant->position.y - (double) point_actuel->position.y;

    resultat.angle_cible_deg = atan2(dy, dx) * 180.0 / pi;

    /* Angle robot par pas de roue (rotation sur place) */
    angle_par_pas_deg = (360.0 * (double) mon_robot->diam) /
                        ((double) mon_robot->nb_pas * (double) mon_robot->larg);

    delta_angle_deg = resultat.angle_cible_deg - (double) point_actuel->orientation.o_z;
    while (delta_angle_deg > 180.0) {
        delta_angle_deg -= 360.0;
    }
    while (delta_angle_deg <= -180.0) {
        delta_angle_deg += 360.0;
    }

    pas_reel = delta_angle_deg / angle_par_pas_deg;

    pas_inf = (int) floor(pas_reel);
    pas_sup = (int) ceil(pas_reel);

    /* Si angle exact sur un pas, on renvoie 2 orientations distinctes */
    if (pas_inf == pas_sup) {
        pas_sup = pas_inf + 1;
    }

    resultat.pas_orientation_1 = pas_inf;
    resultat.pas_orientation_2 = pas_sup;

    resultat.orientation_1_deg = (double) point_actuel->orientation.o_z + (double) pas_inf * angle_par_pas_deg;
    while (resultat.orientation_1_deg > 180.0) {
        resultat.orientation_1_deg -= 360.0;
    }
    while (resultat.orientation_1_deg <= -180.0) {
        resultat.orientation_1_deg += 360.0;
    }

    resultat.orientation_2_deg = (double) point_actuel->orientation.o_z + (double) pas_sup * angle_par_pas_deg;
    while (resultat.orientation_2_deg > 180.0) {
        resultat.orientation_2_deg -= 360.0;
    }
    while (resultat.orientation_2_deg <= -180.0) {
        resultat.orientation_2_deg += 360.0;
    }

    /* Convention rotation: gauche => droit +, gauche + ; droite => droit -, gauche - */
    resultat.pas_moteur_droit_1 = resultat.pas_orientation_1;
    resultat.pas_moteur_gauche_1 = resultat.pas_orientation_1;
    resultat.pas_moteur_droit_2 = resultat.pas_orientation_2;
    resultat.pas_moteur_gauche_2 = resultat.pas_orientation_2;

    resultat.valide = true;
    return resultat;
}

int main(void) {
    robot mon_robot;
    point_robot point_actuel;
    point_robot point_suivant;
    resultat_orientation res;

    mon_robot.points = NULL;
    lecture_fichier_2(&mon_robot, "trajectoire.txt");

    point_actuel = mon_robot.point_origine;
    if (mon_robot.nb_points > 0 && mon_robot.points != NULL) {
        point_suivant = mon_robot.points[0];
    } else {
        point_suivant = mon_robot.point_fin;
    }

    res = calcul_angle_et_orientations_proches(&mon_robot, &point_actuel, &point_suivant);

    if (res.valide) {
        printf("Angle cible (atan2) : %.2f deg\n", res.angle_cible_deg);
        printf("Orientation proche 1 : %d pas (%.2f deg)\n", res.pas_orientation_1, res.orientation_1_deg);
        printf("  Moteurs option 1 : droit=%d, gauche=%d\n", res.pas_moteur_droit_1, res.pas_moteur_gauche_1);
        printf("Orientation proche 2 : %d pas (%.2f deg)\n", res.pas_orientation_2, res.orientation_2_deg);
        printf("  Moteurs option 2 : droit=%d, gauche=%d\n", res.pas_moteur_droit_2, res.pas_moteur_gauche_2);
    } else {
        printf("Calcul impossible: parametres invalides.\n");
    }

    free(mon_robot.points);
    return 0;
}