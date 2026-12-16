#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <err.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "lib/lib.h"

enum { MAX_PLOTTED_NEEDLES = 10000 };

typedef struct {
    int fd;
    long long remaining;
} NeedlePlot;

//inputs : needle length, width of paralines, number of iterations
//grid size = floorboard_num(default==10) * width

const double PiReal = 3.14159265358979323;

void get_inputs(double* length, double* width, long long* iterations);
int pipe_and_run(Grid grid);
static void write_pipe(int fd, const void *data, size_t remaining);
static void send_needle(Needle needle, void *context);

int main() {
    //get random seed based on time for rng gen
    rng_seeder();

    double lines[n_line];
    double nd_len = 1.0, width = 1.0;
    long long n_needles = 100000;
    get_inputs(&nd_len, &width, &n_needles);

    Grid grid = newGrid(lines, width, n_needles, nd_len);
    double probability = crossing_probability(total_crosses(grid), grid.n_needles);
    if(probability != 0) {
    	double piApprox = pi_approx(
            probability, 
            grid.width, 
            grid.needle_len
    	);
    	printf("\nRESULTS\n");
    	printf("Approximation of π : %.6f\n", piApprox);
    	printf("Real value of π : %lf\n", PiReal);
    	printf("Approximation error : %lf\n",fabs(piApprox - PiReal));
    } else {
	printf("No crosses detected, experiment unsuccessful, try again with different inputs\n");
    }
    return pipe_and_run(grid);
}

void get_inputs(double* length, double* width, long long* iterations) {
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

    printf("Enter # of needle drops (default=1,000,000): ");
    fgets(buff, sizeof(buff), stdin);
    //use atoll for int
    if(*buff!='\n'){*iterations=atoll(buff);}
}

int pipe_and_run(Grid grid) {
    //credit : https://man7.org/linux/man-pages/man2/pipe.2.html
    //and AI was used as help for execlp
    int    pipefd[2];
    pid_t  cpid;

    if (pipe(pipefd) == -1) {
        err(EXIT_FAILURE, "pipe");
    }

    cpid = fork();
    if (cpid == -1) {
        err(EXIT_FAILURE, "fork");
    }

    if (cpid == 0) {
        if (close(pipefd[1]) == -1)
            err(EXIT_FAILURE, "close");
        if (dup2(pipefd[0], STDIN_FILENO) == -1)
            err(EXIT_FAILURE, "dup2");
        if (pipefd[0] != STDIN_FILENO && close(pipefd[0]) == -1)
            err(EXIT_FAILURE, "close");
        execlp("python3", "python3", "graph.py", (char *)NULL);
        err(EXIT_FAILURE, "execlp");
    } else {
        if (close(pipefd[0]) == -1)  /* Close unused read end */
            err(EXIT_FAILURE, "close");

        long long plotted = grid.n_needles < MAX_PLOTTED_NEEDLES
                        ? grid.n_needles : MAX_PLOTTED_NEEDLES;
        NeedlePlot plot = {pipefd[1], plotted};
        const long long counts[] = {grid.linesLen, grid.n_needles, plotted};
        const double dimensions[] = {grid.dimensions.x, grid.dimensions.y};

        /* Send the counts, grid size, and floorboards before the needles. */
        write_pipe(pipefd[1], counts, sizeof counts);
        write_pipe(pipefd[1], dimensions, sizeof dimensions);
        write_pipe(pipefd[1], grid.lines, grid.linesLen * sizeof *grid.lines);
        total_crosses_with_callback(grid, send_needle, &plot);

        if (close(pipefd[1]) == -1)  /* Reader will see EOF */
            err(EXIT_FAILURE, "close");

        int status;
        pid_t finished;
        do {
            finished = waitpid(cpid, &status, 0);
        } while (finished == -1 && errno == EINTR);
        if (finished == -1)
            err(EXIT_FAILURE, "waitpid");
        return WIFEXITED(status) ? WEXITSTATUS(status) : EXIT_FAILURE;
    }
}

//AI
static void write_pipe(int fd, const void *data, size_t remaining) {
    const unsigned char *bytes = data;
    while (remaining > 0) {
        ssize_t written = write(fd, bytes, remaining);
        if (written == -1 && errno == EINTR)
            continue;
        if (written == -1)
            err(EXIT_FAILURE, "write");
        if (written == 0)
            errx(EXIT_FAILURE, "write transferred no bytes");
        bytes += (size_t)written;
        remaining -= (size_t)written;
    }
}

//AI
static void send_needle(Needle needle, void *context) {
    NeedlePlot *plot = context;
    if (plot->remaining == 0)
        return;

    const double endpoints[] = {
        needle.endpts.A.x, needle.endpts.A.y,
        needle.endpts.B.x, needle.endpts.B.y,
    };
    write_pipe(plot->fd, endpoints, sizeof endpoints);
    plot->remaining--;
}
