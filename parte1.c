#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);  // id del proceso
    MPI_Comm_size(MPI_COMM_WORLD, &size);  // total de procesos

    // Impresión ordenada: 0,1,2,...,size-1
    for (int i = 0; i < size; ++i) {
        MPI_Barrier(MPI_COMM_WORLD);      // sincroniza antes de decidir quién imprime
        if (rank == i) {
            if (rank == 0) {
                printf("Rank %d comunicador\n", rank);
            } else {
                printf("Rank %d con size %d\n", rank, size);
            }
            fflush(stdout);
        }
    }

    MPI_Finalize();
    return 0;
}
