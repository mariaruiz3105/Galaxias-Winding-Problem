import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation

N=4000
datos=np.loadtxt("galaxias_linshu2.dat")
guardar_cada=1000
# guardar_cada=500

num_frames=len(datos)//N
print(num_frames)

#ponemos los datos del txt en forma de matriz 3D [fotograma, estrella, posición (x,y)]
posiciones=datos.reshape((num_frames, N, 2))

fig, ax =plt.subplots(figsize=(8, 8))

ax.set_facecolor('black')
fig.patch.set_facecolor('black')

lim=3.5
ax.set_xlim(-lim, lim)
ax.set_ylim(-lim, lim)
ax.set_aspect('equal')

ax.set_xlabel("x'", color='white', fontsize=11)
ax.set_ylabel("y'", color='white', fontsize=11)

ax.tick_params(colors='white')

for spine in ax.spines.values():
    spine.set_edgecolor('white')


#frame inicial t=0
agujero_negro, =ax.plot(0, 0, marker='o', color='yellow', markersize=6, zorder=3)
scatter=ax.scatter(posiciones[0, :, 0], posiciones[0, :, 1], s=1.5, c='white', alpha=0.6, zorder=2)

tiempo_texto = ax.text(0.05, 0.95, '', transform=ax.transAxes, color='white', fontsize=12, verticalalignment='top')


#animación
def actualizar(frame):
    scatter.set_offsets(posiciones[frame])

    tiempo=frame*guardar_cada*0.05 #en Myr

    if tiempo>=1000:
        tiempo=tiempo/1000 #en Gyr
        tiempo_texto.set_text(f'Tiempo: {tiempo:.2f} Gyr')
    else:
        tiempo_texto.set_text(f'Tiempo: {tiempo:.2f} Myr')
    
    return scatter, agujero_negro, tiempo_texto


#1 fotograma= guardar_cada*0.05 Myr
fotogramas_objetivo={
    "linshu_0_Gyr.png": 0, #nombre: frame_obj
    "linshu_7_Gyr.png": int(7000/(guardar_cada*0.05)),
    "linshu_13_8_Gyr.png": int(13800/(guardar_cada*0.05)),
    "linshu_30_Gyr.png": int(30000/(guardar_cada*0.05))
    # "winding2_0_Gyr.png": 0, #nombre: frame_obj
    # "winding2_7_Gyr.png": int(7000/(guardar_cada*0.05)),
    # "winding2_13_8_Gyr.png": int(13800/(guardar_cada*0.05)),
    # "winding2_30_Gyr.png": int(30000/(guardar_cada*0.05))
}



for nombre, frame_obj in fotogramas_objetivo.items():
    if frame_obj < num_frames:
        actualizar(frame_obj)
        fig.savefig(nombre, dpi=300, facecolor='black', bbox_inches='tight')


ani=animation.FuncAnimation(fig, actualizar, frames=num_frames, interval=30, blit=True)
ani.save("linshu.gif", writer='pillow', fps=30)

#plt.show()