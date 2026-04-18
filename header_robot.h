//mettre les include
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

// Définition des constantes


// Définition des types de données
typedef struct {
    int x;
    int y;
    int z;
} position;

typedef struct {  
    int o_x;
    int o_y;
    int o_z;
} angle;

typedef struct {
    position position;
    angle orientation;
    bool a_position;
    bool a_orientation;
} point_robot;

typedef struct {
    int diam;
    int nb_pas;
    int larg;
    int nb_points;
    point_robot point_origine;
    point_robot point_fin;
    point_robot *points;
} robot;
