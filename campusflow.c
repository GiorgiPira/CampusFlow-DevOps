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

//reads and validates all six event parameters
//and stores them in the Event structure
static int parseEvent(char *argv[], Event *e)
{
    double n;
    //attendance must be a non-negative integer
    if (!parseNumber(argv[1], 100000, &n) ||
        floor(n) != n)
    {
        return 0;
    }

    e->registered = (int)n;

    return parseNumber(argv[2], 1000000, &e->ticket) &&
           parseNumber(argv[3], 1000000, &e->sponsor) &&
           parseNumber(argv[4], 1000000, &e->fixed) &&
           parseNumber(argv[5], 1000000, &e->food) &&
           parseNumber(argv[6], 100, &e->noShow);
}

static Forecast calculateForecast(Event e, double noShow)
{
    Forecast f;
    //calculating expected attendance after no-shows
    f.attendance = (int)floor(
        e.registered * (100.0 - noShow) / 100.0 + 1e-9
    );

    f.revenue = f.attendance * e.ticket + e.sponsor;
    f.expenses = e.fixed + f.attendance * e.food;
    f.profit = f.revenue - f.expenses;

    //calculate profit margin.
    //avoid division by zero when revenue is zero.
    if (f.revenue > 0)
    {
        f.margin = 100.0 * f.profit / f.revenue;
    }
    else
    {
        f.margin = NAN;
    }

//the minimum sustainable ticket price
//round upwards to the nearest cent
    if (f.attendance > 0)
    {
        double remainingExpenses = fmax(
            0, f.expenses - e.sponsor
        );
        f.minPrice = ceil(
            remainingExpenses / f.attendance * 100.0 - 1e-9
            //multiplying by 100 converts euros into cents
        ) / 100.0;
        //dividng by 100 converts it back to euro
    }
    else
    {
        f.minPrice = NAN;
    }
    return f;
}

static int calculateBreakEven(Event e){
    for (int n = 0; n <= e.registered; n++)
    {
        double profit = e.sponsor - e.fixed + n * (e.ticket - e.food);
        if (profit >= -1e-7) //avoids floating-point rounding errors
        {
            return n;
        }
    }
    return -1;
}

static const char *riskLevel(Event e){
    Forecast expected = calculateForecast(
        e, e.noShow
    );
    Forecast stress = calculateForecast(
        //test profitability with 20 percentage points more no-shows
        e, fmin(100, e.noShow + 20)
    );
    if (expected.profit < -1e-7){
        return "HIGH";
    }
    if (stress.profit < -1e-7){
        return "MODERATE";
    }
    return "LOW";
}

