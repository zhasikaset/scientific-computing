import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns

data = pd.read_excel('TOP500.xlsx')

df = data[["Year", "Manufacturer", "Processor Speed (MHz)"]].dropna()

avg_speed = data.groupby("Year")["Processor Speed (MHz)"].mean().reset_index()

# Plot
plt.figure(figsize=(10,6))
plt.plot(avg_speed["Year"], avg_speed["Processor Speed (MHz)"], 
         marker="o", linestyle="-", linewidth=2)

plt.xlabel("Year")
plt.ylabel("Average Processor Speed (MHz)")
plt.title("Evolution of Processor Speeds in TOP500")
plt.grid(True, linestyle="--", alpha=0.6)
plt.tight_layout()
plt.show()



