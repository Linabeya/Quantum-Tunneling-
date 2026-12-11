set title "Wavefunction"
plot './Data/wavepacket.dat' using 1:2 with lines
replot './Datawavepacket.dat' using 1:3 with lines
pause -1