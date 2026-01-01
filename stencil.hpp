#include <vector>
#include <array>

template <int N, typename F>
double unrolled_reduction(F f)
{
    // F is a function object.
    // It is called repeatedly with the argument N, N-1, N-2, ..., 0
    if constexpr (N == 0) {
        return f(N);
    }
    else {
        return f(N) + unrolled_reduction<N-1>(f);
    }
}

template<int N>
double stencil(std::vector<double>& u, int i, const auto& ind, const auto& w)
{
    return unrolled_reduction<N-1>([&u, &ind, &w, i](auto irel) { return w[irel] * u[i+ind[irel]]; });
}

struct DirichletNode
{
    double uconst{0.};
    double apply(std::vector<double>& u, int i, double dt) const { return uconst; }
};

struct O2Node
{
    double a{1.};  // a constant that multiplies the discrete operator
    double apply(std::vector<double>& u, int i, double dt) const
    {
        constexpr auto ind2 = std::array<int,3>{-1, 0, 1};
        constexpr auto weight2 = std::array<double,3>{1., -2., 1.};
        auto delta = stencil<3>(u, i, ind2, weight2);
        return a * delta * dt;
    }
};

struct O4Node
{
    double a{1.};
    double apply(std::vector<double>& u, int i, double dt) const
    {
        constexpr auto ind4 = std::array<int,5>{-2, -1, 0, 1, 2};
        constexpr auto weight4 = std::array<double,5>{-1./12., 4./3., -5./2., 4./3., -1./12.};
        auto delta = stencil<5>(u, i, ind4, weight4);
        return a * delta * dt;
    }
};

