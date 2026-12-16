//AI-help (1-8) (as well as learning about UNITY and how to use it for unit tests)
#include "../Unity/src/unity.h"
#include "../Unity/src/unity_internals.h"
#include "lib.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
// #include <stdlib.h>

static Needle *needles = NULL;

void setUp(void) {}
void tearDown(void) {
    free(needles);
    needles = NULL;
}
//Ai-help (1-8)

void test_random_gen(void) {
    rng_seeder();
    double rand_float = random_float((double[]){-10,10});
    printf("\n--test_random_gen()--\n");
    printf("rng_float: %f\n", rand_float);
    TEST_ASSERT_TRUE(rand_float>=-10);
    TEST_ASSERT_TRUE(rand_float<=10);
}

void test_random_needle(void) {
    double sq_dimension = 10;
    double needle_len = 1.2;
    Needle rng_needle = rand_needle(sq_dimension, needle_len);
    double run_diff = fabs(rng_needle.endpts.A.x - rng_needle.endpts.B.x);
    double rise_diff = fabs(rng_needle.endpts.A.y - rng_needle.endpts.B.y);
    double distance_squared = ((run_diff*run_diff)+(rise_diff*rise_diff));
    double needle_len_squared = needle_len * needle_len;
    double offset = 0.02;
    double distance = sqrt(distance_squared);

    double Ax = rng_needle.endpts.A.x;
    double Ay = rng_needle.endpts.A.y;
    double Bx = rng_needle.endpts.B.x;
    double By = rng_needle.endpts.B.y;

    //check to see that not both coords are = at the same time (would mean A = B)
    TEST_ASSERT_TRUE(
        Ax != Bx 
        || 
        Ay != By
    );
    //The starting endpoint must be inside the grid. The other may extend past it.
    TEST_ASSERT_TRUE(
        Ax >= 0 && Ax <= sq_dimension
        &&
        Ay >= 0 && Ay <= sq_dimension
    );
    //check distance between two pts == needle length
    TEST_ASSERT_TRUE(
        (distance_squared > needle_len_squared - offset) 
        && 
        (distance_squared < needle_len_squared + offset)
    );

    printf("\n--test_random_needle()--\n");
    printf(
        "A = (%.2f, %.2f) , B = (%.2f, %.2f)\nDistance AB = %.2f , compared to needle length = %.2f\n",
        Ax,
        Ay,
        Bx,
        By,
        distance,
        needle_len
    );
} 

void test_needle_drop(void) {
    long long count = 100000000;
    double width = 1.5f;
    double needle_len = width;
    double lines[n_line];

    srand(42);
    Grid grid = newGrid(lines, width, count, needle_len);
    long long n_cross = total_crosses(grid);
    double calculated_prob = crossing_probability(n_cross, count);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.63662f, calculated_prob);

    if(count<=10) {
        printf("\n--test_needle_drop()--\n");
        printf("\n## Needles ##\n");
        for(long long i = 0; i<count; i++) {
            double Ax = (needles + i)->endpts.A.x;
            double Ay = (needles + i)->endpts.A.y;
            double Bx = (needles + i)->endpts.B.x;
            double By = (needles + i)->endpts.B.y;
            printf(
                "A = (%.2f, %.2f) , B = (%.2f, %.2f)\n",
                Ax,
                Ay,
                Bx,
                By
            );
        }

        printf("\n## Grid Lines ##\n");
        for(int i = 0; i<8; i++) {
            double line_i = *(grid.lines + i);
            printf(
                "line[%d] : y = %.2f\n",
                i,
                line_i
            );
        }
    } else {
        printf("\n## Crossing calculations ##\n");
        printf("Total crosses = %lld\n", n_cross);
        printf("Calculated probability = %.6f\n", calculated_prob);
    }
}

int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_random_gen);
    RUN_TEST(test_random_needle);
    RUN_TEST(test_needle_drop);

    return UNITY_END();
}
