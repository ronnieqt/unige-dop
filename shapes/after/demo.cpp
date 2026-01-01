#include "color.h"
#include "shape.h"
#include <vector>
#include <iostream>
#include <chrono>

/* Object-Oriented to Data-Oriented
 * (1) avoid virtual methods
 * (2) inline data (use MyStruct instead of MyStruct*)
 * (3) factorize common data
 * (4) favor dense data-structures
 */

int main(void)
{
  Color red = {255, 0, 0};
  Color purple = {128, 0, 128};

  auto candidates = std::vector<Shape> {
    Shape(1, red, Kind::Square),
    Shape(0.25, purple, Kind::Square),
    Shape(1.5, red, Kind::Circle),
    Shape(0.25, purple, Kind::Circle),
  };

  std::vector<Shape> shapes;
  for (int i = 0; i < 100'000'000; ++i) {
    shapes.push_back(candidates[i % candidates.size()]);
  }

  float total_perimeter {};
  float total_area {};
  auto ts_beg = std::chrono::system_clock::now();
  for( Shape s: shapes ) {
    total_perimeter += s.perimeter();
    total_area += s.area();
  }
  auto ts_end = std::chrono::system_clock::now();
  std::cout << "Elapsed Time: "
            << std::chrono::duration_cast<std::chrono::microseconds>(ts_end-ts_beg).count()
            << std::endl;

  std::cout << (total_area/total_perimeter) << std::endl;
}
