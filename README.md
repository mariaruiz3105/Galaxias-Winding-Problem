# Spiral Galaxy Dynamics (Lin–Shu Theory)

C++ and Python simulation of a 4,000-star Milky Way disk using the Velocity Verlet integrator in dimensionless rescaled units. The project contrasts differential rotation (the winding problem) against Lin–Shu density-wave theory, and evaluates how refining the central gravitational potential affects both spiral stability and the Solar orbital period.

> **Note:** The full technical report (in Spanish) is included in the repository.

## Key Features & Results
- **Numerical Integration (C++):** Integrates stellar trajectories ($N = 4000$, 2,000 stars per arm) with Velocity Verlet in dimensionless units rescaled to the Solar galactocentric distance ($c = 8\text{ kpc}$) and central mass.
- **Differential Rotation vs. Density Waves:** Contrasts circular-orbit differential rotation initialized on a logarithmic spiral (`Winding/`) against tilted elliptical orbits ($\delta = ka$) that sustain quasi-stationary spiral arms via Lin–Shu density waves (`Linshu/`).
- **Central Potential Refinement:** Comparing a Sagittarius A*-only potential ($4.15 \times 10^6\,M_\odot$, yielding an unrealistic Solar period of $32{,}896.6\text{ Myr}$) against the total central Milky Way mass ($10^{11}\,M_\odot$, in `Winding 2/` and `Linshu2/`) recovers a realistic Solar orbital period of **$211.9\text{ Myr}$** (vs. $225\text{--}250\text{ Myr}$ observed) and reproduces rapid winding over $13.8\text{ Gyr}$.
- **Energy Conservation & Diagnostics:** Monitors rescaled specific mechanical energy $(E/m)' = \frac{1}{2}v'^2 - \frac{1}{r'}$ over time, confirming bounded energy conservation and analyzing time-step sensitivity at higher central masses.

## Selected Results

![Winding problem with realistic central mass](Winding_2/nombre_animacion.gif)
Differential rotation model ($`M = 10^{11}\,M_\odot`$): inner stars orbit faster than outer stars, rapidly winding and erasing the initial spiral arms within a few Gyr.

![Lin-Shu density waves with realistic central mass](Linshu_2/nombre_animacion.gif)
Lin–Shu density-wave model ($M = 10^{11}\,M_\odot$): tilted elliptical orbits ($\delta = ka$) preserve a stable two-arm spiral pattern over $13.8\text{ Gyr}$ as stars pass through the density wave.

## Repository Structure

```text
.
├── Winding/       # Differential rotation with Sgr A* mass (data, plots & animation)
├── Linshu/        # Lin–Shu density-wave model with Sgr A* mass (data, plots & animation)
├── Winding_2/     # Differential rotation with total central Milky Way mass (10^11 M_sun)
└── Linshu_2/       # Lin–Shu model with total central Milky Way mass (10^11 M_sun)
```

*(C++ simulation source files and Python plotting/animation scripts are included in the repository.)*


<!-- # Voluntario galaxias espirales

En este repositorio están incluidos los códigos en c++ con los cuales he obtenido los datos necesarios y los códigos en python para las gráficas y animaciones.

En las carpetas Winding y Linshu están los respectivos datos junto a los gráficos y una animación de la galaxia. En las carpetas Winding 2 y Linshu2 los contenidos son los mismos pero para el caso donde he tenido en cuenta toda la masa de la región central de la Vía Láctea.
-->

