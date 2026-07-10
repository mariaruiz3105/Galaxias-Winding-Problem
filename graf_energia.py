import numpy as np
import matplotlib.pyplot as plt


y=np.loadtxt("energias_linshu.dat")


tiempo= (1000*0.05)/1000  #Gyr
#si es para los datos con la masa total de la región central, como escogí que los pasos de guardado son 500 descomentar la siguiente linea y comentar la anterior
#tiempo= (500*0.05)/1000  #Gyr

x=np.arange(len(y))*tiempo

fig, ax=plt.subplots(figsize=(8, 5))

ax.plot(x, y, color="green", linewidth=1.5, label="Energía por unidad de masa reescalado (E/m)'")

ax.set_xlabel("Gyr")
ax.set_ylabel("(E/m)'")
ax.grid(True, linestyle='dotted', alpha=0.6)

ax.ticklabel_format(useOffset=False, style='plain', axis='y')

ax.legend(loc='best', fontsize=11)
plt.tight_layout()

fig.savefig("energia_linshu.png", dpi=300)

plt.show()