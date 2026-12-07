"""Genera los gráficos del Laboratorio 11 a partir de resultados_lab11.csv.
Uso (desde la carpeta build):  python3 ../scripts/graficar.py
"""
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

df = pd.read_csv("resultados_lab11.csv")
orden = ["Baja", "Media", "Alta"]
metricas = {
    "Aprovechamiento": "%", "Desperdicio": "%", "Cobertura": "%",
    "Distancia": "km", "EquidadJain": "índice 0-1",
}

for metrica, unidad in metricas.items():
    media = df.groupby(["Escenario", "Estrategia"])[metrica].mean().unstack().loc[orden]
    err = df.groupby(["Escenario", "Estrategia"])[metrica].std().unstack().loc[orden]
    ax = media.plot(kind="bar", yerr=err, capsize=3, figsize=(7, 4), rot=0,
                    title=f"{metrica}: promedio ± desv. est. (n=10) - FIFO vs Multicriterio")
    ax.set_ylabel(unidad)
    ax.set_xlabel("Escenario de demanda")
    ax.grid(axis="y", linestyle="--", alpha=0.5)
    plt.tight_layout()
    plt.savefig(f"grafico_{metrica.lower()}.png", dpi=150)
    plt.close()
print("Gráficos generados correctamente.")
