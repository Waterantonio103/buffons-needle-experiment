#include "lib.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

const int n_line = 10;
const double sq_dimension = 12;

static bool needle_crosses(double Ay, double By, double width);
static void floorboards(double *buffer, double width);
static void drop_needle(Grid *grid, double sq_dimension, double needle_len);
static double marsaglias_parameter();

void rng_seeder() {
    srand(time(NULL));
}

double random_float(double range[2]) {
    //i found the idea on stack overflow @ https://stackoverflow.com/questions/13408990/how-to-generate-random-float-number-in-c
    return ((range[1] - range[0]) * ((double)rand() / RAND_MAX)) + range[0];
}

Grid newGrid( 
    double* lines,
    double width,//width between floorboards
    long long count,//number of iterations 
    double needle_len
) {
    //needs lines[n_line-1] + width to determine max y
    //x then equals y as well for square grid
    //initialized .needles to endpts (0,0) with {0}
    floorboards(lines, width);
    Grid grid = {
        {sq_dimension, sq_dimension},
        width,
        lines, 
        n_line,
        {{{0.0f, 0.0f}, {0.0f, 0.0f}}},
        needle_len,
        count,
    };
    return grid;
}

double pi_approx(double probability, double width, double needle_len) {
    return (2*needle_len)/(probability*width);
}

double crossing_probability(long long total_crosses, long long total_drops) {
    return ((double)total_crosses)/total_drops;
}

long long total_crosses(Grid grid) {
    return total_crosses_with_callback(grid, NULL, NULL);
}

long long total_crosses_with_callback(Grid grid, void (*on_needle)(Needle, void *), void *context) {
    long long total_counter = 0;
    for(long long i = 0; i < grid.n_needles; i++) {
        drop_needle(&grid, grid.dimensions.x, grid.needle_len);
        double Ay = grid.needle.endpts.A.y;
        double By = grid.needle.endpts.B.y;
        if (needle_crosses(Ay, By, grid.width)) {
            total_counter++;
        }
        if (on_needle != NULL)
            on_needle(grid.needle, context);
    }
    return total_counter;
}

static bool needle_crosses(double Ay, double By, double width) {
    //floorf basically checks which gap im in, for example Ay = 0.5, By = 1.2, width = 1.0 , gives 0 != 1 so returns true
    return floor(Ay/width) != floor(By/width);
}

static void floorboards(double *lines, double width) {
    double position = 0;
    for(int i = 0; i<n_line; i++) {
        position += width;
        if(position>sq_dimension) { lines[i] = 0; }
        else { lines[i] = position; }
    }
}

static void drop_needle(Grid *grid, double sq_dimension, double needle_len) {
    Needle rng_needle = rand_needle(sq_dimension, needle_len);
    grid->needle = rng_needle;
}

Needle rand_needle(double sq_dimension, double needle_len) {
    //create random A coords within dimensions, get marsaglias param and use it calculate resulting endpt
    double Ax_pos = random_float((double[]){0, sq_dimension});
    double Ay_pos = random_float((double[]){0, sq_dimension});
    double Bx_pos;
    double By_pos;
    double t = marsaglias_parameter();
    Bx_pos = Ax_pos + needle_len*((1-(t*t))/(1+(t*t)));
    By_pos = Ay_pos + needle_len*((2*t)/(1+(t*t)));
    Needle needle = {{{Ax_pos,Ay_pos},{Bx_pos,By_pos}}};
    return needle;
}

static double marsaglias_parameter() {
    double t;
    //gen u and v for marsaglias algo to get ideal paramater t
    while(1) {
        double v = random_float((double[]){-1, 1});
        double u = random_float((double[]){-1, 1});
        //reject if u = 0 to avoid undefined div
        //conditions for good u v are: u^2 + v^2 <=1 and both v!=0 u!=0, will ignore second anyways
        if(u==0) {continue;}
        else if(((u*u)+(v*v) > 1)) {continue;}
        else {
            t = v/u;
            break;
        }
        
    }
    return t;
}


