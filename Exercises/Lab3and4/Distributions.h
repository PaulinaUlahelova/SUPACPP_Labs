/*
Paulina Ulahelova
01/12/2026
C++ SUPA COURSE
ASSIGNMENT 2: Declarations of the distributions that inherit from FiniteFunction class
*/

#pragma once                        //only read this file once per compile

#include <string>
#include "FiniteFunctions.h"        //the parent class that is inherited from


//1. NORMAL DISTRIBUTION
//public FiniteFunction -> NormalDistribution inherits from FiniteFunction
//it inherits: range, integral, plotting, destructor for free
class NormalDistribution : public FiniteFunction {

public:
    //constructor: range, output name, +2 normal parameters
    NormalDistribution(double range_min, double range_max, std::string outfile, double mu, double sigma);


    //override parent's virtual methods - checking it has a matching virtual function
    double callFunction(double x) override;     //formula for Normal distr.
    void printInfo() override;                  //prints the parents info + mu & sigma

private:
    
    //mean (center of bell curve)
    double m_mu;
    //standard deviation (width of bell curve)        
    double m_sigma;
};

//2. CAUCHY-LORENTZ DISTRIBUTION
//ALSO inherits from FiniteFunction, same as 1. Normal distr.
//it inherits: range, integral, plotting, destructor for free
class CauchyLorentzDistribution : public FiniteFunction {

public:
    //constructor: range, output name, +2 cauchy-lorentz parameters
    CauchyLorentzDistribution(double range_min, double range_max, std::string outfile, double x0, double gamma);


    //override parent's virtual methods - checking it has a matching virtual function
    double callFunction(double x) override;     //formula for Cauchy-Lorentz distr.
    void printInfo() override;                  //prints the parents info + x0 & gamma

private:
    
    //center of peak
    double m_x0;
    //half-width of peak (has to be bigger than 0)        
    double m_gamma;
};