#include <iostream>
#include <cmath>
#include <chrono>
#include <mpi.h>

using namespace std;
using namespace std::chrono;

double f(double x) {
    return cos(x);
}

double midpoint_integrate(double a, double b, int n, int rank, int size) {
    double h = (b - a) / n;
    double local_sum = 0.0;

    int local_n = n / size;
    int start = rank * local_n;
    int end = (rank == size - 1) ? n : start + local_n; 

    for (int i = start; i < end; ++i) {
        double mid = a + (i + 0.5) * h;
        local_sum += f(mid);
    }

    return local_sum * h;
}

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    double a = 0.0, b = 5.0;
    int n;

    if (rank == 0) {
        cout << "Enter number of subintervals n: ";
        cin >> n;
    }

    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    auto start_time = high_resolution_clock::now();

    double local_result = midpoint_integrate(a, b, n, rank, size);

    double total_result = 0.0;
    MPI_Reduce(&local_result, &total_result, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        auto stop_time = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(stop_time - start_time);

        double exact = sin(b) - sin(a);
        double diff = fabs(total_result - exact);

        cout << fixed;
        cout << "\nParallel Midpoint Integration (MPI)\n";
        cout << "----------------------------------\n";
        cout << "Approximate integral value = " << total_result << endl;
        cout << "Exact value               = " << exact << endl;
        cout << "Absolute error            = " << diff << endl;
        cout << "Computation time          = " << duration.count() << " microseconds\n";
        cout << "Number of processes       = " << size << endl;
    }

    MPI_Finalize();
    return 0;
}
