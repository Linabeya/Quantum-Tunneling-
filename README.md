# Quantum Tunneling

A numerical simulation of one-dimensional quantum wavepacket dynamics, written in C.

![Wavepacket tunneling simulation](data/wavepacket.gif)

## Overview

**Quantum Tunneling** is a computational physics project exploring the numerical evolution of a quantum wavepacket interacting with a potential barrier.

The program solves the time-dependent Schrödinger equation numerically, allowing the user to observe wavepacket propagation, reflection and quantum tunneling.

Written in C, the project implements its own numerical solver, using the Crank–Nicolson time integration scheme and the Thomas algorithm for solving tridiagonal linear systems.

## Features

- Gaussian wavepacket initialization.
- Configurable rectangular potential barrier.
- Adjustable spatial and temporal discretization.
- Numerical normalization of the wavefunction.
- Crank–Nicolson time evolution.
- Thomas algorithm for efficient linear system solving.
- Export of probability density data.
- Gnuplot-based visualization and GIF generation.

## Mathematical Background

### 1. Time-dependent Schrödinger equation

The simulation is based on the one-dimensional time-dependent Schrödinger equation:

$$i\hbar \frac{\partial \psi(x,t)}{\partial t} = \hat{H}\psi(x,t)$$

where the Hamiltonian is given by:

$$
\hat{H}=
-\frac{\hbar^2}{2m}
\frac{\partial^2}{\partial x^2}
+V(x)
$$

The objective is to numerically calculate the evolution of the wavefunction over time.

### 2. Initial wavepacket

The initial state is a Gaussian wavepacket:

$$
\psi(x,0)=
A\exp\left[-\frac{(x-x_0)^2}{4\sigma^2}\right]
e^{ik_0x}
$$

where:

- $x_0$ is the initial position.
- $\sigma$ controls the spatial width.
- $k_0$ is the initial wave number.
- $A$ is a normalization constant.

The wavefunction is normalized numerically such that:

$$
\int_{-\infty}^{+\infty}
|\psi(x,0)|^2\,dx=1
$$

### 3. Potential barrier

The potential is defined as a rectangular barrier:

$$
V(x)=
\begin{cases}
V_0 & |x-x_1|<\dfrac{\Delta}{2}\\
0 & \text{otherwise}
\end{cases}
$$

where $V_0$, $x_1$ and $\Delta$ respectively control the barrier height, position and width.

### 4. Numerical time evolution

The spatial domain is discretized into a finite grid, transforming the Hamiltonian into a matrix representation.

Time evolution is performed using the **Crank–Nicolson method**, an implicit, second-order time integration scheme.

The discretized evolution equation is:

$$\left(I+\frac{i\Delta t}{2\hbar}H\right)\psi^{n+1}=\left(I-\frac{i\Delta t}{2\hbar}H\right)\psi^n$$

The implementation uses units where $\hbar=1$.

Defining:

$$
M_1=I+\frac{i\Delta t}{2}H
$$

$$
M_2=I-\frac{i\Delta t}{2}H
$$

each time step requires solving:

$$
M_1\psi^{n+1}=M_2\psi^n
$$

The resulting tridiagonal linear system is solved using the **Thomas algorithm**, avoiding the computational cost of a general-purpose matrix solver.

## Project Structure

```text
Quantum-Tunneling/
├── bin/          # Compiled executable
├── config/       # Simulation parameters
├── data/         # Simulation data and GIF
├── include/      # Header files
├── scripts/      # Execution and plotting scripts
├── src/          # C source files
└── Makefile      # Build configuration
```

## Requirements

- GCC (C99 support)
- GNU Make
- Gnuplot
- Bash

## Installation and Usage

Clone the repository:

```bash
git clone https://github.com/Linabeya/Quantum-Tunneling.git
cd Quantum-Tunneling
```

Compile the project:

```bash
make
```

Run the simulation:

```bash
bash scripts/exec.sh
```

## Configuration

Simulation parameters can be modified in `config/simulation.conf`.

The available parameters include:

| Parameter | Description |
|---|---|
| `NX` | Number of spatial grid points |
| `NT` | Number of time steps |
| `XMIN`, `XMAX` | Spatial domain boundaries |
| `DT` | Time step |
| `X0` | Initial wavepacket position |
| `SIGMA` | Initial wavepacket width |
| `K0` | Initial wave number |
| `V0` | Potential barrier height |
| `X1` | Potential barrier position |
| `DELTA` | Potential barrier width |
| `GIF` | Select GIF generation or direct plotting |

## Visualization

The simulation exports the spatial probability density:

$$
\rho(x,t)=|\psi(x,t)|^2
$$

The resulting data can be visualized using the provided Gnuplot scripts.

The project includes both direct plotting and animated GIF generation.

## Future Improvements
- cleaning up code
- Improved simulation performance.
- Support for additional potential profiles.
- More visualization options.
- Extension to additional spatial dimensions.

---

*Developed as a personal computational physics project.*
