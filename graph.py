import numpy as np
import matplotlib.pyplot as plt

NP = [10, 50, 100, 200, 500]
Er = [0.010062, 0.0004, 0.0001, 0.000025, 0.000004]
tme_seq = [5, 7, 10, 20, 42]
tme_par = [2482, 2716, 2869, 3185, 4092]

plt.figure(figsize=(10, 5))

plt.subplot(1, 2, 1)
plt.plot(NP, Er, marker='o', color='blue')
plt.yscale('log')  # log scale for error
plt.xlabel('Number of Subintervals (N)')
plt.ylabel('Absolute Error')
plt.title('Error vs N (Midpoint Integration)')
plt.grid(True, which="both", ls="--", lw=0.5)

plt.subplot(1, 2, 2)
plt.plot(NP, tme_seq, marker='o', label='Sequential', color='green')
plt.plot(NP, tme_par, marker='s', label='Parallel (MPI)', color='red')
plt.xlabel('Number of Subintervals (N)')
plt.ylabel('Time (microseconds)')
plt.title('Computation Time: Sequential vs Parallel')
plt.legend()
plt.grid(True, ls="--", lw=0.5)

plt.tight_layout()
plt.show()
