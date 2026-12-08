#include <iostream>
#include <string>
#include <vector>
#include "FiniteFunctions.h"
#include <filesystem> //To check extensions in a nice way

#include <random>
#include <algorithm>

#include "gnuplot-iostream.h" //Needed to produce plots (not part of the course)

using std::filesystem::path;

// Empty constructor
FiniteFunction::FiniteFunction()
{
  m_RMin = -5.0;
  m_RMax = 5.0;
  this->checkPath("DefaultFunction");
  m_Integral = NULL;
}

// initialised constructor
FiniteFunction::FiniteFunction(double range_min, double range_max, std::string outfile)
{
  m_RMin = range_min;
  m_RMax = range_max;
  m_Integral = NULL;
  this->checkPath(outfile); // Use provided string to name output files
}

// Plots are called in the destructor
// SUPACPP note: They syntax of the plotting code is not part of the course
FiniteFunction::~FiniteFunction()
{
  Gnuplot gp;             // Set up gnuplot object
  this->generatePlot(gp); // Generate the plot and save it to a png using "outfile" for naming
}

/*
###################
//Setters
###################
*/
void FiniteFunction::setRangeMin(double RMin) { m_RMin = RMin; };
void FiniteFunction::setRangeMax(double RMax) { m_RMax = RMax; };
void FiniteFunction::setOutfile(std::string Outfile) { this->checkPath(Outfile); };

/*
###################
//Getters
###################
*/
double FiniteFunction::rangeMin() { return m_RMin; };
double FiniteFunction::rangeMax() { return m_RMax; };

/*
###################
//Function eval
###################
*/
double FiniteFunction::invxsquared(double x) { return 1 / (1 + x * x); };
double FiniteFunction::callFunction(double x) { return this->invxsquared(x); }; //(overridable)

/*
###################
Integration by hand (output needed to normalise function when plotting)
###################
*/

// the following is the incomplete class from the assignment 2
// fixing it with integration using the trapezoidal rule
// splitting the range into Ndiv thin slices and adding up their areas
// integral = sum (from i=0 to N-1) {(f(x_i)+f(x_i+1))}* h / 2
double FiniteFunction::integrate(int Ndiv)
{ // private

  // width of each slice (full range split into Ndiv pieces)
  //  h = (b-a)/N
  double width = (m_RMax - m_RMin) / static_cast<double>(Ndiv); // adding static_cast<double> to ensure decimal division

  // total area starting at 0
  double sum = 0;

  // going through every slice from i = 0 (left) to i=NDiv-1 (right)
  for (int i = 0; i < Ndiv; i++)
  {

    // x_i = a + i*h
    double xLeft = m_RMin + i * width;
    // x_i+1 = x_i +h
    double xRight = xLeft + width;

    // the sum over i=0...N-1
    //{(f(x_i) + f(x_i+1)}* h/ 2)
    sum += (callFunction(xLeft) + callFunction(xRight)) / 2 * width;
  }

  // hand over the total area back (integral() stores it in m_Integral)
  return sum;
}
double FiniteFunction::integral(int Ndiv)
{ // public
  if (Ndiv <= 0)
  {
    std::cout << "Invalid number of divisions for integral, setting Ndiv to 1000" << std::endl;
    Ndiv = 1000;
  }
  if (m_Integral == NULL || Ndiv != m_IntDiv)
  {
    m_IntDiv = Ndiv;
    m_Integral = this->integrate(Ndiv);
    return m_Integral;
  }
  else
    return m_Integral; // Don't bother re-calculating integral if Ndiv is the same as the last call
}

/*
###################
//Helper functions
###################
*/
// Generate paths from user defined stem
void FiniteFunction::checkPath(std::string outfile)
{
  path fp = outfile;
  m_FunctionName = fp.stem();
  m_OutData = m_FunctionName + ".data";
  m_OutPng = m_FunctionName + ".png";
}

// Print (overridable)
void FiniteFunction::printInfo()
{
  std::cout << "rangeMin: " << m_RMin << std::endl;
  std::cout << "rangeMax: " << m_RMax << std::endl;
  std::cout << "integral: " << m_Integral << ", calculated using " << m_IntDiv << " divisions" << std::endl;
  std::cout << "function: " << m_FunctionName << std::endl;
}

/*
##################
//Sampling
##################
*/

// METROPOLIS SAMPLING: generates numberOfSamples points distribued like f(x)
// because it uses callFunction it can work for any child class like Normal, Cauchy or Crystal Ball
std::vector<double> FiniteFunction::metropolisSample(int numberOfSamples, double normalWidth)
{

  // hold sampled points x_i
  std::vector<double> samples;

  // RANDOM NUMBERS: random_device seeds the Mersenne Twister engine
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<double> uniformRange(m_RMin, m_RMax); // step 1: uniform within the range
  std::normal_distribution<double> normalDist(0.0, normalWidth);       // step 2: normal distribution for y
  std::uniform_real_distribution<double> uniform01(0.0, 1.0);          // step 4: uniform between 0 and 1 for T

  // STEP 1: generating a random number x_i within the range where the func is def., sampled from a uniform function
  double x_i = uniformRange(gen);

  // count how many of hte generated y values were accepted
  int acceptedCount = 0;

  for (int i = 0; i < numberOfSamples; i++)
  {

    // STEP 2: generating y from a normal distribution centered on x_i with standard deviation normalWidth
    double y = x_i + normalDist(gen);

    // the func. is only defined within the range so if y is out this range, it will not be accepted
    if (y >= m_RMin && y <= m_RMax)
    {

      // STEP 3: computing A=min(f(y)/f(x_i), 1)
      double A = std::min(callFunction(y) / callFunction(x_i), 1.0);

      // STEP 4: generating T between 0 and 1
      // if T<A then accept y
      double T = uniform01(gen);
      if (T < A)
      {
        // STEP 5: y was accepted then x_(i+1) = y
        x_i = y;
        acceptedCount++;
      }
    }

    // STEP 5: storing x_(i+1) if y is accepted, otherwise setting x_(i+1)=x_i (unchanged)
    samples.push_back(x_i);
  }

  // fraction of generated y values that were accepted (for choosing normalWidth)
  std::cout << "Metropolis acceptance rate: " << static_cast<double>(acceptedCount) / numberOfSamples << std::endl;

  return samples;
}

/*
###################
//Plotting
###################
*/

// Hack because gnuplot-io can't read in custom functions, just scan over function and connect points with a line...
void FiniteFunction::plotFunction()
{
  m_function_scan = this->scanFunction(10000);
  m_plotfunction = true;
}

// Transform data points into a format gnuplot can use (histogram) and set flag to enable drawing of data to output plot
// set isdata to true (default) to plot data points in black, set to false to plot sample points in blue
void FiniteFunction::plotData(std::vector<double> &points, int Nbins, bool isdata)
{
  if (isdata)
  {
    m_data = this->makeHist(points, Nbins);
    m_plotdatapoints = true;
  }
  else
  {
    m_samples = this->makeHist(points, Nbins);
    m_plotsamplepoints = true;
  }
}

/*
  #######################################################################################################
  ## SUPACPP Note:
  ## The three helper functions below are needed to get the correct format for plotting with gnuplot
  ## In theory you shouldn't have to touch them
  ## However it might be helpful to read through them and understand what they are doing
  #######################################################################################################
 */

// Scan over range of function using range/Nscan steps (just a hack so we can plot the function)
std::vector<std::pair<double, double>> FiniteFunction::scanFunction(int Nscan)
{
  std::vector<std::pair<double, double>> function_scan;
  double step = (m_RMax - m_RMin) / (double)Nscan;
  double x = m_RMin;
  // We use the integral to normalise the function points
  if (m_Integral == NULL)
  {
    std::cout << "Integral not set, doing it now" << std::endl;
    this->integral(Nscan);
    std::cout << "integral: " << m_Integral << ", calculated using " << Nscan << " divisions" << std::endl;
  }
  // For each scan point push back the x and y values
  for (int i = 0; i < Nscan; i++)
  {
    function_scan.push_back(std::make_pair(x, this->callFunction(x) / m_Integral));
    x += step;
  }
  return function_scan;
}

// Function to make histogram out of sampled x-values - use for input data and sampling
std::vector<std::pair<double, double>> FiniteFunction::makeHist(std::vector<double> &points, int Nbins)
{

  std::vector<std::pair<double, double>> histdata; // Plottable output shape: (midpoint,frequency)
  std::vector<int> bins(Nbins, 0);                 // vector of Nbins ints with default value 0
  int norm = 0;
  for (double point : points)
  {
    // Get bin index (starting from 0) the point falls into using point value, range, and Nbins
    int bindex = static_cast<int>(floor((point - m_RMin) / ((m_RMax - m_RMin) / (double)Nbins)));
    if (bindex < 0 || bindex >= Nbins)
    {
      continue;
    }
    bins[bindex]++; // weight of 1 for each data point
    norm++;         // Total number of data points
  }
  double binwidth = (m_RMax - m_RMin) / (double)Nbins;
  for (int i = 0; i < Nbins; i++)
  {
    double midpoint = m_RMin + i * binwidth + binwidth / 2; // Just put markers at the midpoint rather than drawing bars
    double normdata = bins[i] / ((double)norm * binwidth);  // Normalise with N = 1/(Ndata*binwidth)
    histdata.push_back(std::make_pair(midpoint, normdata));
  }
  return histdata;
}

// Function which handles generating the gnuplot output, called in destructor
// If an m_plot... flag is set, the we must have filled the related data vector
// SUPACPP note: They syntax of the plotting code is not part of the course
void FiniteFunction::generatePlot(Gnuplot &gp)
{

  std::filesystem::create_directories("Outputs/png");

  gp << "set output 'Outputs/png/" << m_FunctionName << ".png'\n";
  if (m_plotfunction == true && m_plotdatapoints == true && m_plotsamplepoints == true)
  {
    gp << "set terminal pngcairo\n";
    gp << "set output 'Outputs/png/" << m_FunctionName << ".png'\n";
    gp << "set xrange [" << m_RMin << ":" << m_RMax << "]\n";
    gp << "set style line 1 lt 1 lw 2 pi 1 ps 0\n";
    gp << "plot '-' with linespoints ls 1 title '" << m_FunctionName << "', '-' with points ps 2 lc rgb 'blue' title 'sampled data', '-' with points ps 1 lc rgb 'black' pt 7 title 'data'\n";
    gp.send1d(m_function_scan);
    gp.send1d(m_samples);
    gp.send1d(m_data);
  }
  else if (m_plotfunction == true && m_plotdatapoints == true)
  {
    gp << "set terminal pngcairo\n";
    gp << "set output 'Outputs/png/" << m_FunctionName << ".png'\n";
    gp << "set xrange [" << m_RMin << ":" << m_RMax << "]\n";
    gp << "set style line 1 lt 1 lw 2 pi 1 ps 0\n";
    gp << "plot '-' with linespoints ls 1 title '" << m_FunctionName << "', '-' with points ps 1 lc rgb 'black' pt 7 title 'data'\n";
    gp.send1d(m_function_scan);
    gp.send1d(m_data);
  }
  else if (m_plotfunction == true && m_plotsamplepoints == true)
  {
    gp << "set terminal pngcairo\n";
    gp << "set output 'Outputs/png/" << m_FunctionName << ".png'\n";
    gp << "set xrange [" << m_RMin << ":" << m_RMax << "]\n";
    gp << "set style line 1 lt 1 lw 2 pi 1 ps 0\n";
    gp << "plot '-' with linespoints ls 1 title '" << m_FunctionName << "', '-' with points ps 2 lc rgb 'blue' title 'sampled data'\n";
    gp.send1d(m_function_scan);
    gp.send1d(m_samples);
  }
  else if (m_plotfunction == true)
  {
    gp << "set terminal pngcairo\n";
    gp << "set output 'Outputs/png/" << m_FunctionName << ".png'\n";
    gp << "set xrange [" << m_RMin << ":" << m_RMax << "]\n";
    gp << "set style line 1 lt 1 lw 2 pi 1 ps 0\n";
    gp << "plot '-' with linespoints ls 1 title 'function'\n";
    gp.send1d(m_function_scan);
  }

  else if (m_plotdatapoints == true)
  {
    gp << "set terminal pngcairo\n";
    gp << "set output 'Outputs/png/" << m_FunctionName << ".png'\n";
    gp << "set xrange [" << m_RMin << ":" << m_RMax << "]\n";
    gp << "plot '-' with points ps 1 lc rgb 'black' pt 7 title 'data'\n";
    gp.send1d(m_data);
  }

  else if (m_plotsamplepoints == true)
  {
    gp << "set terminal pngcairo\n";
    gp << "set output 'Outputs/png/" << m_FunctionName << ".png'\n";
    gp << "set xrange [" << m_RMin << ":" << m_RMax << "]\n";
    gp << "plot '-' with points ps 2 lc rgb 'blue' title 'sampled data'\n";
    gp.send1d(m_samples);
  }
}
