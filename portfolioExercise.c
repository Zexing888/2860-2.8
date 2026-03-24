//
// Starting code for the portfolio exercise. Some required routines are included in a separate
// file (ending '_extra.h'); this file should not be altered, as it will be replaced with a different
// version for assessment.
//
// Compile as normal, e.g.,
//
// > gcc -o portfolioExercise portfolioExercise.c
//
// and launch with the problem size N and number of threads p as command line arguments, e.g.,
//
// > ./portfolioExercise 12 4
//


//
// Includes.
//
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#include "portfolioExercise_extra.h"        // Contains routines not essential to the assessment.

int N_global;
int nThreads_global;
float **M_global;
float *u_global;
float *v_global;
float dotProduct_global = 0.0;

pthread_mutex_t lock;

// Thread function for matrix-vector multiplication 
void *matVecMult(void *arg) {
    long tid = (long)arg;
    // Split rows evenly 
    int start = tid * (N_global / nThreads_global);
    int end = (tid + 1) * (N_global / nThreads_global);
    
    if (tid == nThreads_global - 1) {
        end = N_global;
    }

    for (int row = start; row < end; row++) {
        v_global[row] = 0.0;  // Reset first, or values are wrong
        for (int col = 0; col < N_global; col++) {
            v_global[row] += M_global[row][col] * u_global[col];
        }
    }

    pthread_exit(NULL);
}

// Thread function for dot product calculation
void *dotProductCalc(void *arg) {
    long tid = (long)arg;
    int start = tid * (N_global / nThreads_global);
    int end = (tid + 1) * (N_global / nThreads_global);

    if (tid == nThreads_global - 1) {
        end = N_global;
    }

    for (int i = start; i < end; i++) {
        pthread_mutex_lock(&lock); 
        dotProduct_global += v_global[i] * v_global[i];
        pthread_mutex_unlock(&lock); // 
    }

    pthread_exit(NULL);
}

//
// Main.
//
int main( int argc, char **argv )
{
    //
    // Initialisation and set-up.
    //

    // Get problem size and number of threads from command line arguments.
    int N, nThreads;
    if( parseCmdLineArgs(argc,argv,&N,&nThreads)==-1 ) return EXIT_FAILURE;

    // Initialise (i.e, allocate memory and assign values to) the matrix and the vectors.
    float **M, *u, *v;
    if( initialiseMatrixAndVector(N,&M,&u,&v)==-1 ) return EXIT_FAILURE;

    // For debugging purposes; only display small problems (e.g., N=8 and nThreads=2 or 4).
    if( N<=12 ) displayProblem( N, M, u, v );

    // Start the timing now.
    struct timespec startTime, endTime;
    clock_gettime( CLOCK_REALTIME, &startTime );

    //
    // Parallel operations, timed.
    //
    float dotProduct = 0.0f;        // You should leave the result of your calculation in this variable.

    N_global = N;
    nThreads_global = nThreads;
    M_global = M;
    u_global = u;
    v_global = v;
    dotProduct_global = 0.0;

    // Allocate thread array
    pthread_t *threads = (pthread_t*)malloc(nThreads * sizeof(pthread_t));
    if (threads == NULL) {
        printf("Out of memory—can't create threads\n");
        return EXIT_FAILURE;
    }

    pthread_mutex_init(&lock, NULL);

    // Step 1. Matrix-vector multiplication Mu = v.
    // Create threads for matrix-vector multiply
    for (int i = 0; i < nThreads; i++) {
        if (pthread_create(&threads[i], NULL, matVecMult, (void*)(long)i) != 0) {
            printf("Failed to create thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < nThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    // After completing Step 1, you can uncomment the following line to display M, u and v, to check your solution so far.
    // if( N<=12 ) displayProblem( N, M, u, v );

    // Step 2. The dot product of the vector v with itself.
    // Create threads for dot product
    for (int i = 0; i < nThreads; i++) {
        if (pthread_create(&threads[i], NULL, dotProductCalc, (void*)(long)i) != 0) {
            printf("Failed to create dot product thread %d\n", i);
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < nThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    dotProduct = dotProduct_global;


    // DO NOT REMOVE OR MODIFY THIS PRINT STATEMENT AS IT IS REQUIRED BY THE ASSESSMENT.
    printf( "Result of parallel calculation: %f\n", dotProduct );

    //
    // Check against the serial calculation.
    //

    // Output final time taken.
    clock_gettime( CLOCK_REALTIME, &endTime );
    double seconds = (double)( endTime.tv_sec + 1e-9*endTime.tv_nsec - startTime.tv_sec - 1e-9*startTime.tv_nsec );
    printf( "Time for parallel calculations: %g secs.\n", seconds );

    // Step 1. Matrix-vector multiplication Mu = v.
    for( int row=0; row<N; row++ )
    {
        v[row] = 0.0f;              // Make sure the right-hand side vector is initially zero.

        for( int col=0; col<N; col++ )
            v[row] += M[row][col] * u[col];
    }

    // Step 2: The dot product of the vector v with itself
    float dotProduct_serial = 0.0f;
    for( int i=0; i<N; i++ ) dotProduct_serial += v[i]*v[i];

    // DO NOT REMOVE OR MODIFY THIS PRINT STATEMENT AS IT IS REQUIRED BY THE ASSESSMENT.
    printf( "Result of the serial calculation: %f\n", dotProduct_serial );

    //
    // Clear up and quit.
    //
    free(threads);
    pthread_mutex_destroy(&lock);  // Clean up the mutex
    freeMatrixAndVector( N, M, u, v );

    return EXIT_SUCCESS;
}