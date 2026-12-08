/*
Paulina Ulahelova
30/10/2026
c++ SUPA COURSE
ASSIGNMENT 2: Testing the FiniteFunction against the mystery data
*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "FiniteFunctions.h" //Assignment's pre-written base class
#include "Distributions.h"

int main()
{

    // reading the mysetry data - file has one number per line, no header
    std::vector<double> data;
    std::ifstream dataFile("Outputs/data/MysteryData24210.txt");

    if (!dataFile.is_open())
    {
        std::cout << "ERROR! Couldn't open the mystery file." << std::endl;
        return -1;
    }

    double value;
    while (dataFile >> value)
    {
        data.push_back(value);
    }

    dataFile.close();

    // check that everything wsa read
    std::cout << "Read" << data.size() << " data points." << std::endl;

    // creating the function object using the constructor: (range min, range max, output name)
    // range min and max run from -10 to 10
    FiniteFunction defaultFunction(-10.0, 10.0, "DefaultFunction");

    // telling the object what to draw
    defaultFunction.plotFunction();     // the function itself, f(x) = 1/(1+x^2)
    defaultFunction.plotData(data, 50); // the data as a histogram with 50 bins

    // print the information about the function: range, integral, name
    // integral is used to normalize the curve on the plot
    defaultFunction.printInfo();

    // 1. NORMAL DISTRIBUTION: range min, range max, plot name, mu, sigma
    // mu, sigma needs tuning to get the fit centered on the data
    // or working it out from the formula...
    NormalDistribution normal(-10.0, 10.0, "NormalDistribution", 2.0, 2.1);
    normal.integral(10000);    // calculate integral using 10000 slices
    normal.printInfo();        // range, integral, name, mu, sigma
    normal.plotFunction();     // draw the normal curve
    normal.plotData(data, 50); // draw the mystery data on the same plot

    // 2. CAUCHY-LORENTZ DISTRIBUTION: range min, range max, plot name, x0, gamma
    // x0, gamma needs tuning to get the fit centered on data
    // or working it out from the formula...
    CauchyLorentzDistribution cauchy(-10.0, 10.0, "CauchyLorentzDistribution", 2.0, 1.9);
    cauchy.integral(10000);    // calculate integral using 10000 slices
    cauchy.printInfo();        // range, integral, name, x0, gamma
    cauchy.plotFunction();     // draw the cauchy curve
    cauchy.plotData(data, 50); // draw the mystery data on the same plot

    // 3. CRYSTAL BALL DISTRIBUTION: range min, range max, plot name, xbar, sigma, alpha, n
    // xbar, sigma, alpha, n needs tuning to get the fit centered on data
    // or working it out from the formula...
    // THIS is the distribution the data was sampled from! with xbar=2, sigma=2, alpha=1.5, n=2
    CrystalBallDistribution crystal(-10.0, 10.0, "CrystalBallDistribution", 2.0, 2.0, 1.5, 2.0);
    crystal.integral(10000);    // calculate integral using 10000 slices
    crystal.printInfo();        // range, integral, name, xbar, sigma, alpha, n
    crystal.plotFunction();     // draw the crystal bar curve
    crystal.plotData(data, 50); // draw the mystery data on the same plot

    // METROPOLIS ALGORITHM
    // sampling new data from the crystal ball distribution and adding them to the plot
    std::vector<double> samples = crystal.metropolisSample(100000, 3.0);
    crystal.plotData(samples, 20, false); // false means plot as sampled data

    return 0;
} // the defaultFunction is destroyed here so its destructor runs and saves the plot