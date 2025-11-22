import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns

data = pd.read_excel('TOP500.xlsx')

data.drop(columns=['Previous Rank', 'First Appearance', 'First Rank', 'Name','Processor Generation'], inplace=True)

top10 = data['Manufacturer'].value_counts().head(10).index

grouped = data.groupby(['Manufacturer','Segment']).size().reset_index(name='Count')
grouped_top10 = grouped[grouped['Manufacturer'].isin(top10)]


plt.figure(figsize=(12,6))
sns.barplot(data=grouped_top10, x="Manufacturer", y="Count", hue="Segment")
plt.title("Top 10 Manufacturers by Segment")
plt.xticks(rotation=45)
plt.tight_layout()
plt.show()


