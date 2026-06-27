#include <iostream>
#include <vector>   
#include <cmath>    
#include <random>   
#include <iomanip> 

using namespace std;
 int main()
 {
int numsimulation=10000;
int tradingdays=252;

double startingprice=243.85;
double expectedreturn=0.08;
double volatility=0.20;

double dailydrift=(expectedreturn - (0.5 * volatility * volatility)) / tradingdays;
double dailyvolatility=volatility / sqrt(tradingdays);

random_device rd;
mt19937 generator(rd());
normal_distribution<double> distribution(0.0,1.0);

vector<double>finalprices;
int profitablepaths=0;
for(int i=0;i<numsimulation;i++)
{
    double currentprice=startingprice;
    for(int j=0;j<tradingdays;j++)
    {
double randomshock=distribution(generator);
currentprice = currentprice * exp(dailydrift + (dailyvolatility * randomshock));
    }
    finalprices.push_back(currentprice);

    if(currentprice>startingprice)
    {
profitablepaths++;
    }
}
double sum=0;
for(int i=0;i<finalprices.size();i++)
{
    sum=sum+finalprices[i];
}
double expectedfinalprice=sum/numsimulation;
double winprobablity=(double(profitablepaths)/numsimulation)*100.0;

cout << "=========================================" << endl;
    cout << "   MONTE CARLO SIMULATION COMPLETE       " << endl;
    cout << "=========================================" << endl;
    cout << "Futures Simulated:  " << numsimulation << endl;
    cout << "Trading Days:       " << tradingdays << endl;
    cout << "Starting Price:     $" << fixed << setprecision(2) << startingprice << endl;
    cout << "-----------------------------------------" << endl;
    cout << "Expected End Price: $" << fixed << setprecision(2) << expectedfinalprice << endl;
    cout << "Win Probability:    " << fixed << setprecision(2) << winprobablity << "%" << endl;
    cout << "=========================================" << endl;

    return 0;
 }