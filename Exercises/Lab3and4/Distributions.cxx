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

 //2. CAUCHY-LORENTZ DISTRIBUTION

 //constructor
 CauchyLorentzDistribution::CauchyLorentzDistribution(double range_min, double range_max, std::string outfile, double x0, double gamma) : FiniteFunction(range_min, range_max, outfile)
 {
    m_x0 = x0;
    
    //gamma has to be positive because the formula requires gamma>0
    if (gamma<=0){
      std::cout << "WARNING! Gamma MUST be bigger than 0. Setting gamma = 1." << std::endl;
      gamma=1.0;
    }
   
    m_gamma = gamma;
 }

 //formula for CauchyLorentz Distribution: f(x)=1/ (pi*gamma*[1+((x-x0)/gamma)^2])
 //where gamma>0
 double CauchyLorentzDistribution::callFunction(double x){
   //(x-x0)/gamma,
   double z = (x - m_x0)/ m_gamma ;
   return 1.0 / (M_PI * m_gamma * ( 1.0 + z * z));
 }


 //print the parent's info (range, integral, name) then cauchy-lorentz parameters
 void CauchyLorentzDistribution::printInfo(){
    FiniteFunction::printInfo();        //this calls the parent's version of printInfo
    std::cout << "x0: " << m_x0 << std::endl;
    std::cout << "gamma: " << m_gamma << std::endl;
 }

 //3. CRYSTAL BALL DISTRIBUTION

 //constructor - pass range and name to the parents, then check and store the parameters, and calculate the constants A,B,N ONCE (they dont depend on x)
    CrystalBallDistribution::CrystalBallDistribution(double range_min, double range_max, std::string outfile, double xbar, double sigma, double alpha, double n) : FiniteFunction(range_min, range_max, outfile) 
    {

      //check parameters meet the conditions!
      if (sigma <=0){
         std::cout << "WARNING! Sigma MUST be bigger than 0. Setting sigma = 1." << std::endl;
         sigma = 1.0;
      }
      if (alpha <=0){
         std::cout << "WARNING! Alpha MUST be bigger than 0. Setting alpha = 1." << std::endl;
         alpha = 1.0;
      }
      if (n <=1){
         std::cout << "WARNING! n MUST be bigger than 1. Setting n = 2." << std::endl;
         n = 2.0;
      }

      m_xbar = xbar;
      m_sigma = sigma;
      m_alpha = alpha;
      m_n = n;


      //constants, taking |alpha| = alpha as alpha>0 anyway
      //A=(n/alpha)^n * exp(-alpha^2/2)
      m_A = std::pow(n/ alpha, n) * std::exp(-alpha * alpha / 2.0);
      //B= n/alpha - alpha
      m_B = n/alpha - alpha;
      //C= n/alpha * 1/(n-1) * exp(-alpha^2/2)
      double C = n/alpha * 1.0 / (n-1.0)* std::exp(-alpha * alpha / 2.0);
      //D = sqrt(pi/2) * (1 + erf(alpha/sqrt(2)))
      double D = std::sqrt(M_PI / 2.0) * (1.0 + std::erf(alpha / std::sqrt(2.0)));
      // N = 1/(sigma*(C+D))
      m_N = 1.0 / (sigma * (C + D));
    }

    //formula for Crystal Ball Distribution
    double CrystalBallDistribution::callFunction(double x){

      //let z be the shortcut for the exponent
      double z = (x - m_xbar) / m_sigma;

      //equation for when z is > - alpha
      if (z > -m_alpha){
         //f(x)= N*exp(-z^2/2)
         return m_N * std::exp(-z * z / 2);
      }
      //equation for when z is <= -alpha
      else {
         //f(x)=N*A*(B-z)^(-n)
         return m_N * m_A * std::pow(m_B - z, -m_n);
      }
    }

    //print the parent's info then the Crystal Ball parameters
    void CrystalBallDistribution::printInfo(){
      FiniteFunction::printInfo();
      std::cout << "xbar: " << m_xbar << std::endl;
      std::cout << "sigma: " << m_sigma << std::endl;
      std::cout << "alpha: " << m_alpha << std::endl;
      std::cout << "n: " << m_n << std::endl;
    }