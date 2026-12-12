#include <stdio.h>
#include "lib/lib.h"
#include <stdlib.h>
#include <string.h>

//inputs : needle length, width of paralines, number of iterations

//grid size = floorboard_num(default==10) * width 


void get_inputs(float* length, float* width, int* iterations);

int main() {
    //get random seed based on time for rng gen
    rng_seeder();

    float lines[n_line];
    float nd_len = 1.0, width = 1.0;
    int n_needles = 1000;
    get_inputs(&nd_len, &width, &n_needles);
    while(n_needles > 10000000) {
        printf("\ninvalid inputs! try again\n\n");
        n_needles = 1000;
        get_inputs(&nd_len, &width, &n_needles);
    }

    Grid grid = newGrid(lines, width, n_needles, nd_len);

    return 0;
}

void get_inputs(float* length, float* width, int* iterations) {
    //use ptrs for access to data from main
    //declare buffer for fgets
    char buff[100];

    printf("Enter needle length (default=%.1f): ", *length);
    fgets(buff, sizeof(buff), stdin);
    //if not enter then assign value
    if(*buff!='\n'){*length=atof(buff);}
    memset(buff, 0, sizeof(buff));

    printf("Enter width between floorboards (default=%.1f): ", *width);
    fgets(buff, sizeof(buff), stdin);
    if(*buff!='\n'){*width=atof(buff);}
    memset(buff, 0, sizeof(buff));

    printf("Enter # of needle drops (default=1,000, max=10,000,000): ");
    fgets(buff, sizeof(buff), stdin);
    //use atoll for int
    if(*buff!='\n'){*iterations=atoll(buff);}
}
