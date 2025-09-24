
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // ----- ETAPA 1: trabajo independiente antes de la barrera -----
    // Simula tiempos distintos por proceso
    unsigned int seed = (unsigned int)time(NULL) ^ (rank * 2654435761u);
    useconds_t delay = (useconds_t)(50000 + (rand_r(&seed) % 200000)); // 50–250 ms
    usleep(delay);

    printf("[Etapa 1][ANTES de barrera] rank %d de %d (delay=%u us)\n",
           rank, size, (unsigned)delay);
    fflush(stdout);

    // ----- BARRERA: nadie puede pasar a la Etapa 2 hasta que TODOS lleguen -----
    MPI_Barrier(MPI_COMM_WORLD);

    // ----- ETAPA 2: después de la barrera -----
    // Para visualizarlo claramente, imprimimos en orden de rank.
    for (int i = 0; i < size; ++i) {
        MPI_Barrier(MPI_COMM_WORLD); // sincroniza cada turno de impresión
        if (rank == i) {
            printf("[Etapa 2][DESPUÉS de barrera] rank %d de %d\n", rank, size);
            fflush(stdout);
        }
    }

    MPI_Finalize();
    return 0;
}
