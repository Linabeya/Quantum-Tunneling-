set terminal gif animate delay 2 optimize size 1920,1080
set output './data/wavepacket.gif'

set xlabel 'Position'
set ylabel 'Probability density'
set title 'Quantum Wavepacket Simulation'

set key top right

N = 1000

set style line 5 lt rgb "blue" lw 5 pt 6 
set style line 6 lt rgb "red" lw 5 pt 6 

do for [i=0:N-1] {
    plot './data/Potential.dat' using 1:2 with lines ls 5 title 'Potential', \
         './data/wavepacket.dat' index i using 1:2 with lines ls 6 title'Wavefunction'
}

set output

