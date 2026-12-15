This module scores the route from an input origin city to every other Bay Area city out of 100 by subtracting points for distance, travel time, density, and SF Bay water crossings while timing the loop in microseconds. It implements a fast calculation feature and shows the C++ speed efficiency as data grows.

distance:       -0.65 points per kilometer
travel time:    -8.0 points per estimated hour
density:        -6.0 points if the average density of both cities is over 3000 people/km^2
bay crossing:   -5.0 points if the line of displacement between the two cities crosses SF Bay.