set term qt title "Quantum Wavepacket Simulation"

set xlabel 'Position'
set ylabel 'Probability density'

dt = 0.0001
N = 1000

set style line 5 lt rgb "blue" lw 5 pt 6 
set style line 6 lt rgb "red" lw 5 pt 6 

do for [i=0:N-1] {
    plot './data/Potential.dat' using 1:2 with lines ls 5 title 'Potential', \
         './data/wavepacket.dat' index i using 1:2 with lines ls 6 title 'Wavefunction'
    pause dt
}


