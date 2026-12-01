/*
Paulina Ulahelova
01/12/2026
C++ SUPA COURSE
ASSIGNMENT 2: Definitions of the distributions that inherit from FiniteFunction class
*/

#include <iostream>
#include <cmath>        //for std::exp, std::sqrt, M_PI
#include <string>
#include "Distributions.h"


//1. NORMAL DISTRIBUTION

//constructor
 NormalDistribution::NormalDistribution(double range_min, double range_max, std::string outfile, double mu, double sigma) : FiniteFunction(range_min, range_max, outfile)
 {
    m_mu = mu;
    m_sigma = sigma;
 }

 //formula for Normal distribution: f(x) = 1/(sigma*sqrt(2pi)) * exp(-1/2 * ((x-mu)/sigma)^2)
 double NormalDistribution::callFunction(double x){
    double z = (x - m_mu) / m_sigma; 
    return 1.0 / (m_sigma * std::sqrt(2.0 * M_PI)) * std::exp(-0.5 * z * z);
 }

 //print the parent's info (range, integral, name) then normal parameters
 void NormalDistribution::printInfo(){
    FiniteFunction::printInfo();        //this calls the parent's version of printInfo
    std::cout << "mu: " << m_mu << std::endl;
    std::cout << "sigma: " << m_sigma << std::endl;
 }
