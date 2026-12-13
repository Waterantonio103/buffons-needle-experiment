#ifndef LIB_H
#define LIB_H

#include <stddef.h>

//AI helped with linker issue
extern const int n_line;
extern const float sq_dimension;

typedef struct {
    float x;
    float y;
} Position;

typedef struct {
    Position A;
    Position B;
} EndPoints;

typedef struct {
    EndPoints endpts;
} Needle;

typedef struct {
    Position dimensions;
    float width;

    float* lines;
    size_t linesLen;

    Needle needle;
    float needle_len;
    size_t n_needles;
} Grid ;

void rng_seeder();
float random_float(float range[2]);
Grid newGrid( 
    float* lines,
    float width,//width between floorboards
    int count,//number of iterations 
    float needle_len
);
float pi_approx(float probability, float width, float needle_len);
float crossing_probability(int total_crosses, int total_drops);
int total_crosses(Grid grid);
int total_crosses_with_callback(Grid grid, void (*on_needle)(Needle, void *), void *context);
Needle rand_needle(float sq_dimension, float needle_len);

#endif
