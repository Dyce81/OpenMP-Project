#include "student.h"
#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

/* Parallelize this implementation. You may add includes and helper functions. */
double student_nbody(unsigned nbodies, double (*pos)[3], double cut2,
                     double (*forces)[3])
{
    if (nbodies == 0)
        return 0.0;

    int thread_count = omp_get_max_threads();

    //allocate a buffer for each thread to store the forces it computes
    double ene = 0.0;
    double (*thread_forces)[3] =
        calloc((size_t)thread_count * nbodies, sizeof(*thread_forces));
    if (thread_forces == NULL) {
        fprintf(stderr, "Unable to allocate the single-thread force buffers.\n");
        return NAN;
    }

    // Use one OpenMP thread team for both interaction calculation and force merging.
    #pragma omp parallel num_threads(thread_count) reduction(+:ene)
    {
        int thread_id = omp_get_thread_num();
        double (*local_forces)[3] =
            thread_forces + (size_t)thread_id * nbodies;

        #pragma omp for schedule(dynamic, 32)
        //nbodies iterations
        for (unsigned i = 0; i < nbodies; ++i) {
            //for each iteration of the above for loop, there are
            //nbodies-i-1 iterations
            for (unsigned j = i + 1; j < nbodies; ++j) {
                double rij[3], d2 = 0.0;

                //3 iterations
                for (unsigned k = 0; k < 3; ++k) {
                    rij[k] = pos[i][k] - pos[j][k];
                    d2 += rij[k] * rij[k];
                }
                if (d2 <= cut2) {
                    double d = sqrt(d2), d3 = d * d2;

                    // Compute reciprocals once per pair instead of dividing per component.
                    double inv_d = 1.0 / d;
                    double inv_d3 = 1.0 / d3;

                    //3 iterations
                    for (unsigned k = 0; k < 3; ++k) {
                        double f = -rij[k] * inv_d3;
                        local_forces[i][k] += f;
                        local_forces[j][k] -= f;
                    }

                    ene -= inv_d;
                }
            }
        }

        #pragma omp for schedule(static)
        for (unsigned i = 0; i < nbodies; ++i) {
            for (unsigned k = 0; k < 3; ++k) {
                for (int t = 0; t < thread_count; ++t)
                    forces[i][k] += thread_forces[(size_t)t * nbodies + i][k];
            }
        }
    }

    // Free the buffers for thread forces
    free(thread_forces);
    return ene;
}