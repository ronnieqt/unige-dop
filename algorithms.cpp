#include <vector>
#include <cassert>
#include <ranges>
#include <numeric>
#include <algorithm>

using namespace std;

// ============================================================

void multiply_by_two_q1_v1(vector<int>& data) {
    for (size_t i = 0; i < data.size(); ++i) {
        data[i] *= 2;
    }
}

void multiply_by_two_q1_v2(vector<int>& data) {
	for_each(begin(data), end(data), [](auto& x){ x *= 2; });
}

// ------------------------------------------------------------

constexpr int N = 10;

vector<int> multiply_by_two_q2_v1(const vector<int>& data) {
    assert((int)data.size() == N);
    vector<int> result(N);
    for (size_t i = 0; i < N; ++i) {
        result[i] = data[i] * 2 ;
    }
   return result;
}

vector<int> multiply_by_two_q2_v2(const vector<int>& data) {
    assert((int)data.size() == N);
    vector<int> result(N);
    auto idx = views::iota(0, N);
    for_each(idx.begin(), idx.end(), [&](int i) {
        result[i] = data[i] * 2 ;
    });
   return result;
}

// ------------------------------------------------------------

vector<int> multiply_by_two_q3_v1(vector<int>& data) {
    assert((int)data.size() == N * N);
    vector<int> result(data.size());
    for (size_t i = 0; i < N; ++i) {
        for (size_t j = 0; j < N; ++j) {
            result[i*N + j] = data[i*N + j] * 2 ;
        }
    }
   return result;
}

vector<int> multiply_by_two_q3_v2(vector<int>& data) {
    assert((int)data.size() == N * N);
    vector<int> result(data.size());
    auto id_i = views::iota(0, N);
    auto id_j = views::iota(0, N);
    auto idx  = views::cartesian_product(id_i, id_j);
    for_each(idx.begin(), idx.end(), [&](auto id) {
        auto[i, j] = id;
        result[i*N + j] = data[i*N + j] * 2 ;
    });
   return result;
}

// ============================================================

int main()
{
    return 0;
}

// ============================================================

