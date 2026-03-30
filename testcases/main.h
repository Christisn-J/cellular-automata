//
// Created by Christian Jetter on 15.11.24.
//
#ifndef UTEST_H
#define UTEST_H

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

#include "../include/global.h"
#include "../include/parameter.h"

int main(void);
void allocate(int*** ptr, int rows, int columns);
void initialize(int** ptr, int rows, int columns);
void printValueOf(int** ptr, int rows, int columns);
void printPointerOf(int** ptr, int rows, int columns);
void destroy(int** ptr, int rows);

#if SIM == 1
void determineNearestNeighbors(int** ptr, int** arr, int row, int column, int numNN,  int method);
#endif //SIM

#endif //UTEST_H
