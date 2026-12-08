#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;
double R(double x, double y)
{
	return (cbrt(x) * sin(x)) / (exp(3 * x) + exp(3 * y));
}
double S(double x, double y)
{
	return sin(x / y) / cos(x / y);
}
double C(double x, double y)
{
	return max(R(x, y), S(x, y));
}
int main()
{
	return 0;
}