#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // El coordinador (rank 0) define el valor; los demás ponen un centinela
    int valor = -1;
    if (rank == 0) {
        // Permite pasar un valor por CLI, ejemplo: mpirun -np 4 ./parte3 123
        valor = (argc >= 2) ? atoi(argv[1]) : 42;
        printf("[root %d] valor inicial = %d\n", rank, valor);
        fflush(stdout);
    }

    // 1) Difusión: el root "empuja" este mismo 'valor' a todos los procesos
    MPI_Bcast(/*buffer*/ &valor,
              /*count*/ 1,
              /*datatype*/ MPI_INT,
              /*root*/ 0,
              /*comm*/ MPI_COMM_WORLD);

    // Imprimimos en orden para ver el resultado prolijo
    for (int i = 0; i < size; ++i) {
        MPI_Barrier(MPI_COMM_WORLD);
        if (rank == i) {
            printf("Rank %d recibió valor = %d\n", rank, valor);
            fflush(stdout);
        }
    }

    MPI_Finalize();
    return 0;
}
