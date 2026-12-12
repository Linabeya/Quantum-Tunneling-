set title "Wavefunction"
plot './data/wavepacket.dat' using 1:2 with lines
replot './data/wavepacket.dat' using 1:3 with lines
pause -1