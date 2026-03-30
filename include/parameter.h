//
// Created by Christian Jetter on 14.11.24.
//

#ifndef PARAMETER_H
#define PARAMETER_H

/** define debug level to enable additional output:
 * 0: Sand
 * 1: Flame
 * 2: Car
 * 3: Ising
**/
//TODO: adjust description
#define SIM 1

/// possible values
//TODO: specify which values are possible
#define MAX_STATES 4

/// possible values integers with zero
#define GHOST_CELL_FRAME 1

/** define which boundary conditions should be employed:
 * 0: none
 * 1: periodic
 * 2:
**/
//TODO: adjust description
#define PERIODIC_CONDITION 0

/** define debug level to enable additional output:
 * 0: no debug additions
 * 1: uniti checks
 * 2: console dumps
**/
//TODO: adjust description
#define DEBUG_LVL -1

/// possible values 2 for 2D simulations
//TODO: 3D
#define DIM 2

// to be (fully) implemented flags
//TODO: check if all flags are needed



#endif //PARAMETER_H
