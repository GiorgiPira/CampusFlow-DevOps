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

static void simulateScenarios(Event e){
    const int offsets[] = {-20, -10, 0, 10, 20};
    puts("\nAttendance scenarios:");
    puts("No-show (%) | Attendance | Profit (EUR)");

    for (int i = 0; i < 5; i++){
        //keepin the no-show rate between 0 and 100
        double rate = fmax(
            0, fmin(100, e.noShow + offsets[i])
        );
        //calculating financial results for the current scenario
        Forecast f = calculateForecast(e, rate);
        //display scenario results
        printf("%11.2f | %10d | %12.2f\n",rate, f.attendance, f.profit);
    }
}

static int closeTo(double a, double b){
    return fabs(a - b) < 1e-7;
}

//executes automated unit tests
static int runTests(void){
    Event e = {80, 10, 200, 300, 5, 10};
    Forecast f = calculateForecast(e, e.noShow);

    Event loss = {80, 2, 0, 300, 5, 10};
    Event equal = {20, 10, 200, 300, 5, 0};
    Event costly = {80, 2, 400, 300, 5, 0};
    Event zero = {0, 0, 0, 0, 0, 0};
    Event small = {10, 10, 0, 300, 5, 0};

    double value;

    struct {
        const char *name;
        int passed;
    } tests[] = {
        {"Expected attendance", f.attendance == 72},
        {"Revenue", closeTo(f.revenue, 920)},
        {"Expenses", closeTo(f.expenses, 660)},
        {"Profit", closeTo(f.profit, 260)},
        {"Profit margin", closeTo(f.margin, 260.0 / 920 * 100)},
        {"Break-even attendance", calculateBreakEven(e) == 20},
        {"Minimum ticket price", closeTo(f.minPrice, 6.39)},

        {"Loss-making event", calculateForecast(loss, 10).profit < 0},
        {"Exact break-even", closeTo(calculateForecast(equal, 0).profit, 0)},
        {"All attendees absent", calculateForecast(e, 100).attendance == 0},
        {"Zero revenue margin", isnan(calculateForecast(zero, 0).margin)},
        {"Impossible break-even", calculateBreakEven(small) == -1},
        {"Sponsorship covers fixed costs", calculateBreakEven(costly) == 0},

        {"Invalid text", !parseNumber("abc", 100, &value)},
        {"Negative input", !parseNumber("-1", 100, &value)},
        {"Non-finite input", !parseNumber("nan", 100, &value)},
        {"Out-of-range input", !parseNumber("101", 100, &value)},


        {"Risk assessment", strcmp(riskLevel(loss), "HIGH") == 0}
    };

    //total number of tests
    size_t count = sizeof tests / sizeof tests[0];
    size_t passed = 0;

    //the result of each test
    for(size_t i = 0; i < count; i++){
        printf("%s: %s\n",
            tests[i].passed ? "PASS" : "FAIL",
            tests[i].name
        );

        if(tests[i].passed){
            passed++;
        }
    }

    printf("%zu/%zu tests passed\n", passed, count);

    if(passed == count){
        return 0;
    }

    return 1;
}

int main(int argc, char *argv[]){
    if(argc == 2 && strcmp(argv[1], "--test") == 0){
        return runTests();
    }
    Event e;
    if(argc != 7 || !parseEvent(argv, &e)){
        fprintf(stderr, "Error: expected six valid parameters.\n");
        fprintf(stderr,
            "Usage: campusflow attendees ticket "
            "sponsor fixed food noshow\n"
        );
        return 1;
    }

    Forecast f = calculateForecast(e, e.noShow);
    int breakEven = calculateBreakEven(e);
    puts("========== CAMPUSFLOW ==========");
    printf("Registered attendees: %d\n", e.registered);
    printf("Expected attendance: %d\n", f.attendance);
    printf("Total revenue: EUR %.2f\n", f.revenue);
    printf("Total expenses: EUR %.2f\n", f.expenses);
    printf("Expected profit: EUR %.2f\n", f.profit);

    if(isnan(f.margin)){
        puts("Profit margin: N/A");
    }
    else{
        printf("Profit margin: %.2f%%\n", f.margin);
    }
    if(breakEven < 0){
        puts("Break-even attendance: Not possible within capacity");
    }
    else{
        printf("Break-even attendance: %d\n", breakEven);
    }
    
    if(e.ticket < e.food && breakEven == 0){
        puts("Warning: extra attendees reduce profit.");
    }

    if(isnan(f.minPrice)){
        puts("Minimum ticket price: N/A");
    }
    else{
        printf("Minimum ticket price: EUR %.2f\n", f.minPrice);
    }

    if(f.profit > 1e-7){
        printf("Event status: PROFITABLE\n");
    }
    else if(f.profit < -1e-7){
        printf("Event status: UNPROFITABLE\n");
    }
    else{
        printf("Event status: BREAK-EVEN\n");
    }

    printf("Financial risk: %s\n", riskLevel(e));
    simulateScenarios(e);

    return 0;
}