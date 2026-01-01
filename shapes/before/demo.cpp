#include "color.h"
#include "shape.h"
#include "square.h"
#include "circle.h"
#include <vector>
#include <iostream>
#include <memory>
#include <chrono>

using namespace std;

int main(void)
{
  auto red = make_shared<Color>(Color {255, 0, 0} );
  auto purple = make_shared<Color>(Color {128, 0, 128 });

  auto candidates = std::vector<shared_ptr<Shape>> {
    make_shared<Square>(2, red),
    make_shared<Square>(0.5, purple),
    make_shared<Circle>( 1.5, red ),
    make_shared<Circle>( 0.25, purple ),
  };

  std::vector<shared_ptr<Shape>> shapes;
  for (int i = 0; i < 100'000'000; ++i) {
    shapes.push_back(candidates[i % candidates.size()]);
  }

  float total_perimeter {};
  float total_area {};
  auto ts_beg = chrono::system_clock::now();
  for( shared_ptr<Shape> s: shapes ) {
    total_perimeter += s->perimeter();
    total_area += s->area();
  }
  auto ts_end = chrono::system_clock::now();
  cout << "Elapsed Time: "
       << chrono::duration_cast<std::chrono::microseconds>(ts_end-ts_beg).count()
       << endl;

  cout << (total_area/total_perimeter) << endl;
}
