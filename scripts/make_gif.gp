set terminal gif animate delay 2 optimize size 1920,1080
set output './data/wavepacket.gif'

set xlabel 'Position'
set ylabel 'Probability density'
set title 'Quantum Wavepacket Simulation'

set key top right

N = 1000

do for [i=0:N-1] {
    plot './data/Potential.dat' using 1:2 with lines title 'Potential', \
         './data/wavepacket.dat' index i using 1:2 with lines title 'Wavefunction'
}

set output

