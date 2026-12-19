# Spiral Galaxy Dynamics (Lin–Shu Theory)

C++ and Python simulation of a 4,000-star Milky Way disk using the Velocity Verlet integrator in dimensionless rescaled units. The project contrasts differential rotation (the winding problem) against Lin–Shu density-wave theory, and evaluates how refining the central gravitational potential affects both spiral stability and the Solar orbital period.

> **Note:** The full technical report (`Informe Galaxias espirales.pdf`) is written in Spanish.

## Key Features & Results
- **Numerical Integration (C++):** Integrates stellar trajectories ($N = 4000$, 2,000 stars per arm) with Velocity Verlet in dimensionless units rescaled to the Solar galactocentric distance ($c = 8\text{ kpc}$) and central mass.
- **Differential Rotation vs. Density Waves:** Contrasts circular-orbit differential rotation initialized on a logarithmic spiral (`Winding/`) against tilted elliptical orbits ($\delta = ka$) that sustain quasi-stationary spiral arms via Lin–Shu density waves (`Linshu/`).
- **Central Mass Comparison:** Using only Sagittarius A* ($4.15 \times 10^6\,M_\odot$) gives an unrealistic Solar orbital period (~33 Gyr). Replacing it with the total central Milky Way mass ($10^{11}\,M_\odot$, in `Winding2/` and `Linshu2/`) recovers a realistic period of $211.9\text{ Myr}$ (close to the observed $225\text{--}250\text{ Myr}$) and clearly shows the winding problem over $13.8\text{ Gyr}$.
- **Energy Conservation:** Tracks the rescaled energy per unit mass over time, verifying that it stays conserved throughout the simulations with only small numerical fluctuations from the fixed time step.


## Selected Results

![Winding problem with realistic central mass](Winding2/winding2.gif)
Differential rotation model ($`M = 10^{11}\,M_\odot`$): inner stars orbit faster than outer stars, rapidly winding and erasing the initial spiral arms within a few Gyr.

![Lin-Shu density waves with realistic central mass](Linshu2/linshu2.gif)
Lin–Shu density-wave model ($M = 10^{11}\,M_\odot$): tilted elliptical orbits ($\delta = ka$) preserve a stable two-arm spiral pattern over $13.8\text{ Gyr}$ as stars pass through the density wave.

## Repository Structure

```text
.
├── Winding/       # Differential rotation with Sgr A* mass (data, plots & animation)
├── Linshu/        # Lin–Shu density-wave model with Sgr A* mass (data, plots & animation)
├── Winding2/     # Differential rotation with total central Milky Way mass (10^11 M_sun)
└── Linshu2/       # Lin–Shu model with total central Milky Way mass (10^11 M_sun)
```

*(C++ simulation source files and Python plotting/animation scripts are included in the repository.)*


<!-- # Voluntario galaxias espirales

En este repositorio están incluidos los códigos en c++ con los cuales he obtenido los datos necesarios y los códigos en python para las gráficas y animaciones.

En las carpetas Winding y Linshu están los respectivos datos junto a los gráficos y una animación de la galaxia. En las carpetas Winding 2 y Linshu2 los contenidos son los mismos pero para el caso donde he tenido en cuenta toda la masa de la región central de la Vía Láctea.
-->

