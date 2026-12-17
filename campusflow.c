//all the libraries which are essential 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <errno.h>

typedef struct {
    //creating the variables that will be used in this class
    int registered;
    double ticket;
    double sponsor;
    double fixed;
    double food;
    double noShow;

} Event;

//stores the calculated financial results
typedef struct {
    int attendance;
    double revenue;
    double expenses;
    double profit;
    double margin;
    double minPrice;

} Forecast;