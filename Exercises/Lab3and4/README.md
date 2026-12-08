# SUPA C++ ASSIGNMENT 2
# Paulina Ulahelova

Using mystery data to identify what distribution it fits (Normal, Cauchy, or Crystal Ball), using the `FiniteFunction` class, 3 child classes that inherit from it and the Metropolis algorithm.

## FILES
- `FiniteFunctions.h` and `FiniteFunctions.cxx` = these are the provided files, they provide the base class; 2 things were added - `integrate()` (to fix the normalisation of the plots by using the trapezoidal rule) and `metropolisSample()` (the metropolis algorithm that works for every child class)
- `Distributions.h`, `Distributions.cxx` = has the three classes that inherit from the `FiniteFunction`, `NormalDistribution`, `CauchyLorentzDistribution`, and `CrystalBallDistribution`
- `TestFiniteFunctions.cxx` = this is the main test program - it reads the data, creates each function, calculates its integral, prints its information, and then samples from the Crystal Ball (since thats the distribution that has been identified to fit the mystery data), makes the plots 
- `Makefile` = this builds everything
- `Outputs/data/MysteryData24210.txt` = the mystery data that is generated and used to identify the distribution
- `Outputs/png/` = the plots are produced in this folder by the code

## HOW TO RUN THE CODE
From the `Exercises/Lab3and4` folder type the following into the terminal:
```
make
./TestFiniteFunctions
```

Can type `make cleantarget` as well to delete the executable.

## NOTE ON THE RESULTS

The mystery data is asymmetric - it has a long tail on the left hand side and drops off quick on the right hand side. Both the normal and cauchy-lorentz distributions are symmetric so they did not fit the data. However, the Crystal Ball distribution fit the whole range, which meant that the mystery data was sampled from this distribution with $\bar x = 2 $, $\sigma = 1.5$, $ \alpha = 1.5 $ and n = 2.

The Metropolis algorithm works well. 100000 points were sampled from the Crystal Ball and plotted with the function and the mystery data. Multiple different widths were tested out to tune the plots, namely 0.1, 1.0, 3.0 and 10.0. However, the width of 3 gave the best fit and is therefore used in the final code. The plots for all the different widths are also included in the `Outputs/png` folder to demonstrate. These plots can be reproduced by changing the width and plot name in `TestFiniteFunctions.cxx`, under the section labelled //METROPOLIS ALGORITHM in the line  `std::vector<double> samples = crystal.metropolisSample(100000, 3.0)` where the last number in the brackets signifies the width.