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

//3. CRYSTAL BALL DISTRIBUTION
class CrystalBallDistribution : public FiniteFunction {

public:
    //constructor: range, output name, and the 4 crystal ball parameters
    CrystalBallDistribution(double range_min, double range_max, std::string outfile, double xbar, double sigma, double alpha, double n);

    //override parent's virtual methods - checking it has a matching virtual function
    double callFunction(double x) override;     //formula for Crystal ball distribution.
    void printInfo() override;                  //prints the parents info +4 paramenters

private:

    //center of peak
    double m_xbar;
    //width of the Gaussian part (must be sigma>0)
    double m_sigma;
    //point where the tail starts in units of sigma (also must be alpha>0)
    double m_alpha;
    //the power of the tail (must be n>1)
    double m_n;

    //constants that are worked out once from the parameters in the constructor
    double m_A;
    double m_B;
    double m_N;
};