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

//a method that convenrts the 
//given string into a number and checks if it is valid
static int parseNumber(const char *text, double max, double *value){
    char *end;
    errno = 0;
    double n = strtod(text, &end);
    if(end == text || *end != '\0' || errno == ERANGE || !isfinite(n) || n < 0 || n > max){
        return 0;
    }

    *value = n;
    return 1;
}