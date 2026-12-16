#ifndef LIB_H
#define LIB_H

#include <stddef.h>

//AI helped with linker issue
extern const int n_line;
extern const double sq_dimension;

typedef struct {
    double x;
    double y;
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
    double width;

    double* lines;
    size_t linesLen;

    Needle needle;
    double needle_len;
    long long n_needles;
} Grid ;

void rng_seeder();
double random_float(double range[2]);
Grid newGrid( 
    double* lines,
    double width,//width between floorboards
    long long count,//number of iterations 
    double needle_len
);
double pi_approx(double probability, double width, double needle_len);
double crossing_probability(long long total_crosses, long long total_drops);
long long total_crosses(Grid grid);
long long total_crosses_with_callback(Grid grid, void (*on_needle)(Needle, void *), void *context);
Needle rand_needle(double sq_dimension, double needle_len);

#endif
