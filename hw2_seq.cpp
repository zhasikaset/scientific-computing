#include <iostream>
#include <cmath>
#include <chrono> 

using namespace std;
using namespace std::chrono;

double f(double x) {
    return cos(x); 
}

double midpoint_integrate(double a, double b, int n) {
    double h = (b - a) / n; 
    double sum = 0.0;
    for (int i = 0; i < n; ++i) {
        double mid = a + (i + 0.5) * h; 
        sum += f(mid);
    }
    return sum * h;
}

int main() {
    double a = 0, b = 5;
    int n;

    cout << "Enter number of subintervals n: ";
    cin >> n;

    auto start = high_resolution_clock::now();

    double result = midpoint_integrate(a, b, n);

    double exact = sin(b) - sin(a);
    double diff = fabs(result - exact);

    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);

    cout << fixed;
    cout << "Approximate integral value = " << result << endl;
    cout << "Exact value               = " << exact << endl;
    cout << "Absolute error            = " << diff << endl;
    cout << "Computation time          = " << duration.count() << " microseconds" << endl;

    return 0;
}

