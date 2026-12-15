#include "lib.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

const int n_line = 10;
const float sq_dimension = 12;

static bool needle_crosses(float Ay, float By, float width);
static void floorboards(float *buffer, float width);
static void drop_needle(Grid *grid, float sq_dimension, float needle_len);
static float marsaglias_parameter();

void rng_seeder() {
    srand(time(NULL));
}

float random_float(float range[2]) {
    //i found the idea on stack overflow @ https://stackoverflow.com/questions/13408990/how-to-generate-random-float-number-in-c
    return ((range[1] - range[0]) * ((float)rand() / RAND_MAX)) + range[0];
}

Grid newGrid( 
    float* lines,
    float width,//width between floorboards
    int count,//number of iterations 
    float needle_len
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

float pi_approx(float probability, float width, float needle_len) {
    return (2*needle_len)/(probability*width);
}

float crossing_probability(int total_crosses, int total_drops) {
    return ((float)total_crosses)/total_drops;
}

int total_crosses(Grid grid) {
    return total_crosses_with_callback(grid, NULL, NULL);
}

//This function was written by AI, part of piping to python script
int total_crosses_with_callback(Grid grid, void (*on_needle)(Needle, void *), void *context) {
    int total_counter = 0;
    for(size_t i = 0; i < grid.n_needles; i++) {
        drop_needle(&grid, grid.dimensions.x, grid.needle_len);
        float Ay = grid.needle.endpts.A.y;
        float By = grid.needle.endpts.B.y;
        if (needle_crosses(Ay, By, grid.width)) {
            total_counter++;
        }
        if (on_needle != NULL)
            on_needle(grid.needle, context);
    }
    return total_counter;
}

static bool needle_crosses(float Ay, float By, float width) {
    //floorf basically checks which gap im in, for example Ay = 0.5, By = 1.2, width = 1.0 , gives 0 != 1 so returns true
    return floorf(Ay/width) != floorf(By/width);
}

static void floorboards(float *lines, float width) {
    float position = 0;
    for(int i = 0; i<n_line; i++) {
        position += width;
        if(position>sq_dimension) { lines[i] = 0; }
        else { lines[i] = position; }
    }
}

static void drop_needle(Grid *grid, float sq_dimension, float needle_len) {
    Needle rng_needle = rand_needle(sq_dimension, needle_len);
    grid->needle = rng_needle;
}

Needle rand_needle(float sq_dimension, float needle_len) {
    //create random A coords within dimensions, get marsaglias param and use it calculate resulting endpt
    float Ax_pos = random_float((float[]){0, sq_dimension});
    float Ay_pos = random_float((float[]){0, sq_dimension});
    float Bx_pos;
    float By_pos;
    float t = marsaglias_parameter();
    Bx_pos = Ax_pos + needle_len*((1-(t*t))/(1+(t*t)));
    By_pos = Ay_pos + needle_len*((2*t)/(1+(t*t)));
    Needle needle = {{{Ax_pos,Ay_pos},{Bx_pos,By_pos}}};
    return needle;
}

static float marsaglias_parameter() {
    float t;
    //gen u and v for marsaglias algo to get ideal paramater t
    while(1) {
        float v = random_float((float[]){-1, 1});
        float u = random_float((float[]){-1, 1});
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


