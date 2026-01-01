#include <iostream>
#include <format>
#include <vector>
#include <algorithm>
#include <ranges>
#include <execution>

using namespace std;

int main()
{
    // Define domain size and number of iterations
    constexpr int N = 100;
    constexpr int M = 100;
    constexpr int maxT = 1000;
    
    // Initialize data
    auto T = vector<float>(N * M);
    auto tmp = vector<float>(N * M);
    auto iBulk = views::iota(1, M-1);
    auto jBulk = views::iota(1, N-1);
    auto ids = views::cartesian_product(iBulk, jBulk);
    
    auto lin = [N](int i, int j) { return j + N * i; };
    
    // Start main time iteration
    for (int iT = 0; iT < maxT; ++iT) {
        // Execute Laplace operator: read from T, write to tmp.
        for_each(execution::par, begin(ids), end(ids), [&lin, T = T.data(), tmp = tmp.data()](auto ij) {
            auto[i, j] = ij;
            tmp[lin(i, j)] = 0.25f * (
            T[lin(i-1, j)] + T[lin(i+1, j)] +
            T[lin(i, j-1)] + T[lin(i, j+1)] );
        });
        
        T.swap(tmp);
        
        // Set the left and right boundary to 0.
        auto is = views::iota(0, M);
        for_each(execution::par, begin(is), end(is), [&lin, T = T.data()](auto i) {
            T[lin(i, 0)] = T[lin(i, N-1)] = 0.;
        });
        
        // Set the top boundary to 0 and bottom boundary to 1.
        auto js = views::iota(0, N);
        for_each(execution::par, begin(js), end(js), [&lin, T = T.data()](auto j) {
            T[lin(0  , j)] = 0.0;
            T[lin(M-1, j)] = 1.0;
        });
    }

    // Print values around the center
    int center_i = M / 2, center_j = N / 2;
    for (int i = center_i-5; i < center_i+5; ++i) {
        for (int j = center_j-5; j < center_j+5; ++j) {
            std::cout << std::format("{:.4f}", T[lin(i,j)]) << " ";
        }
        std::cout << std::endl;
    }
}

