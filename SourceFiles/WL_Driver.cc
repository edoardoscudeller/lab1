#include <iostream>
#include <cstdlib>
#include "WL_Data.hh"
#include "WL_Greedy.hh"

int main(int argc, char* argv[])
{
  if (argc != 2)
    {
      cerr << "Usage: " << argv[0] << " <input_file>" << endl;
      exit(1);
    }

  WL_Input in(argv[1]);
  WL_Output out(in);

  GreedyWLSolver(in, out);

  if (in.Warehouses() <= 50) // print the solution only if small enough
    cout << out << endl;
  cout << "Number of violations: " << out.ComputeViolations() << endl;
  cout << "Cost: " << out.ComputeCost() << endl;
  return 0;
}

