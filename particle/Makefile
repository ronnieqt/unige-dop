default: particle

particle: particle.cpp
	g++-12 -DNDEBUG -O3 -march=native --fast-math -Wall --std=c++23 -o particle particle.cpp -ltbb

particle_debug: particle.cpp
	g++-12 -g -O1 -Wall --std=c++23 -o particle particle.cpp -ltbb

run:
	./particle

octave:
	octave plotall.m

animation:
	ffmpeg -r 20 -i pos_%04d.png out.mp4

clean:
	 rm -f *.png *.txt *.mp4 ./particle
