import pandas as pd
import matplotlib.pyplot as plt

try: 
    df = pd.read_csv('points.csv', header = None, names = ['x', 'y','cluster'])
    df ['cluster']= pd.to_numeric(df['cluster'], errors = 'coerce')

    plt.figure(figsize= (8,6))
    plt.scatter (df['x'],df['y'], c = df['cluster'], cmap= 'viridis' , s = 10)

    plt.title('K-Means Cluster Plot')
    plt.xlabel ('X Ekseni')
    plt.ylabel ('Y Ekseni')
    plt.colorbar (label = 'Küme Numarası')
    plt.show()

except FileNotFoundError:
    print ("Hata: points.csv bulunamadı.")