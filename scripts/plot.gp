set term qt title "Quantum Wavepacket Simulation"

set xlabel 'Position'
set ylabel 'Probability density'

dt = 0.0001
N = 1000

do for [i=0:N-1] {
    plot './data/Potential.dat' using 1:2 with lines title 'Potential', \
         './data/wavepacket.dat' index i using 1:2 with lines title 'Wavefunction'
    pause dt
}


