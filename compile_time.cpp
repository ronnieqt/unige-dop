#include <format>
#include <iostream>
#include <array>
#include <vector>
#include <array>
#include <string>
#include <numbers>
#include <cmath>
#include <variant>
#include <format>
#include <ranges>
#include <algorithm>

#include "stencil.hpp"

// ============================================================
// abbreviated syntax of template

template <typename T1, typename T2>
int count_smaller_than_v1(const std::vector<T1>& items, T2 to_cmp)
{
    auto n = int{0};
    for (const auto& x : items) {
        if (x < to_cmp) {
            n += 1;
        }
    }
    return n;
}

/*
int count_smaller_than_v2(const std::vector<auto>& items, auto to_cmp)
{   // abbreviated syntax
    auto n = int{0};
    for (const auto& x : items) {
        if (x < to_cmp) {
            n += 1;
        }
    }
    return n;
}
*/

// ------------------------------------------------------------
// template specialization

template <typename T>
T iPow(T x, int n)
{
    auto res = T{1};
    for (int i = 0; i < n; ++i) {
        res *= x;
    }
    return res;
}

template <>
std::string iPow<std::string>(std::string x, int n)
{
    return x + "^" + std::to_string(n);
}

// ------------------------------------------------------------
// template with integer parameter(s)

template <typename T, int N>
T iPow(T x)
{   // this version receives the exponent (n) at compile time (instead of run time)
    auto res = T{1};
    for (int i = 0; i < N; ++i) res *= x;
    return res;
}

template <>
double iPow<double, 0>(double x)
{ 
    std::cout << "specialized iPow<double,0> called" << std::endl;
    return 0.0;
}

// ------------------------------------------------------------

void lec_template()
{
    std::cout << "--- Lecture: templates ---" << std::endl;

    auto v1 = std::vector<double>{1.0, 2.0, 3.0, 1.5, 5.0};
    std::cout << count_smaller_than_v1(v1, 2.3) << std::endl;
    // std::cout << count_smaller_than_v2(v1, 2.3) << std::endl;

    std::cout << iPow(std::string{"abc"}, 2) << std::endl;
    std::cout << iPow<int,2>(10) << std::endl;
    std::cout << iPow<double,0>(10) << std::endl;
}

// ============================================================

template <typename T>
constexpr T improved_sin(T x)
{
    // if constexpr (x == std::numbers::pi_v<T>) {
    if (x == std::numbers::pi_v<T>) {
        return T{};
    }
    else {
        return std::sin(x);
    }
}

// ------------------------------------------------------------
// compile-time function/loop

// series for exponential
constexpr float sexp(float x, int n)
{
    auto x_pow_n = float{1.f};
    auto i_fact = int{1};
    auto res = float{1.f};
    for (int i = 1; i <= n; ++i) {
        x_pow_n *= x;
        i_fact *= i;
        res += x_pow_n / i_fact;
    }
    return res;
}

// ------------------------------------------------------------
// compile-time polymorphism

using Velocity = std::array<float, 2>;

void print_vel(const Velocity& vel)
{
    std::cout << std::format("Velocity: ({},{})", vel[0], vel[1]) << std::endl;
}

// a social insect progressively adapts to the velocity of the surrounding insects
struct SocialInsect
{
    Velocity m_vel{0.0f, 0.0f};
    double m_k{1.e-3};

    void adapt(const Velocity& nbVel)
    {
        m_vel[0] += m_k * (nbVel[0] - m_vel[0]);
        m_vel[1] += m_k * (nbVel[1] - m_vel[1]);
    }
};

// an anti-social insect flees right away in the opposite direction
struct AntiSocialInsect
{
    Velocity m_vel{0.0f, 0.0f};

    void flee(const Velocity& nbVel)
    {
        m_vel[0] += -nbVel[0];
        m_vel[1] += -nbVel[1];
    }
};

template <class Insect>
void react_v1(Insect& insect, const Velocity& nbVel)
{}

template<>
void react_v1<SocialInsect>(SocialInsect& insect, const Velocity& nbVel)
{
    insect.adapt(nbVel);
}

template<>
void react_v1<AntiSocialInsect>(AntiSocialInsect& insect, const Velocity& nbVel)
{
    insect.flee(nbVel);
}

template <class Insect>
void react_v2(Insect& insect, const Velocity& nbVel)
{
    // The if constexpr statement can exclude some code from the compilation process
    if constexpr (std::is_same_v<Insect, SocialInsect>) {
        insect.adapt(nbVel);
    }
    else if constexpr (std::is_same_v<Insect, AntiSocialInsect>) {
        insect.flee(nbVel);
    }
}

// ------------------------------------------------------------
// loop unrolling

template <int N>
double stencil_v1(std::vector<double>& u, int i, const auto& ind, const auto& weight)
{
    auto sum = u[i+ind[0]] * weight[0];
    for (int i = 1; i < N; ++i) {
        sum += u[i+ind[i]] * weight[i];
    }
    return sum;
}

template <int N, typename F>
double unrolled_sum(F f)
{
    // F is a function object.
    // It is called repeatedly with the argument N, N-1, N-2, ..., 0
    if constexpr (N == 0) {
        return f(N);
    }
    else {
        return f(N) + unrolled_sum<N-1>(f);
    }
}

template <int N>
double stencil_v2(std::vector<double>& u, int i, const auto& ind, const auto& weight)
{
    return unrolled_sum<N-1>([&u, &ind, &weight, i](auto irel) { return weight[irel] * u[i+ind[irel]]; });
}

// ------------------------------------------------------------

void lec_constexpr()
{
    std::cout << "--- Lecture: constexpr ---" << std::endl;

    // constant expression function
    std::cout << "sin(0)    = " << improved_sin(0.0) << std::endl;
    std::cout << "sin(pi/2) = " << improved_sin(0.5 * std::numbers::pi_v<float>) << std::endl;
    std::cout << "sin(pi)   = " << improved_sin(std::numbers::pi_v<float>) << std::endl;

    // constant expression variable
    // the body of sexp is executed by the compiler
    constexpr float e = sexp(1.f, 12);
    std::cout << "exp(1)    = " << e << std::endl;

    // constant expression if conditions (react_v2)
    auto nbVel = Velocity{1.0f, 1.0f};
    auto insect_s = SocialInsect{};
    react_v1(insect_s, nbVel); print_vel(insect_s.m_vel);
    react_v2(insect_s, nbVel); print_vel(insect_s.m_vel);
    auto insect_as = AntiSocialInsect{};
    react_v1(insect_as, nbVel); print_vel(insect_as.m_vel);
}

// ============================================================

void div_by_two_v1(std::variant<int, double, std::string>& n)
{
    // thanks to the runtime type information, it's possible to inspect the data type
    // holds_alternative function tells us if the variant currently holds a given data type
    // a variant is a polymorphic data type
    // - during execution, it can switch from 1 data type to another
    // - furthermore, it's possible to execute actions that depend on the currently stored type
    // - it implements runtime polymorphism that does not rely on virtual function calls
    if (std::holds_alternative<double>(n)) {
        std::get<double>(n) /= 2.0;
    }
    else if (std::holds_alternative<int>(n)) {
        std::get<int>(n) >>= 1;
    }
    else if (std::holds_alternative<std::string>(n)) {
        auto v = std::stod(std::get<std::string>(n));
        std::get<std::string>(n) = std::to_string(v / 2.0);
    }
}

struct DivByTwo
{
    void operator()(int& n)
    {
        n >>= 1;
    }

    void operator()(double& n)
    {
        n /= 2.0;
    }

    void operator()(std::string& n)
    {
        auto v = std::stod(n);
        n = std::to_string(v / 2.0);
    }
};

void div_by_two_v2(std::variant<int, double, std::string>& n)
{
    std::visit(DivByTwo{}, n);
}

// ------------------------------------------------------------

struct Animal 
{
    virtual ~Animal() = default;
    virtual std::string communicate() const = 0;
};

struct Horse: public Animal
{
    virtual std::string communicate() const { return "neigh"; }
};

struct Cat: public Animal 
{
    virtual std::string communicate() const { return "meow"; }
};

struct Dog: public Animal
{
    virtual std::string communicate() const { return "bark"; }
};

void makeSound(const Animal& animal) 
{
    animal.communicate();
}

// ------------------------------------------------------------

struct HorseV2
{
    std::string communicate() const { return "neigh"; }
};

struct CatV2
{
    std::string communicate() const { return "meow"; }
};

struct DogV2
{
    std::string communicate() const { return "bark"; }
};

using AnimalV2 = std::variant<HorseV2, CatV2, DogV2>;

void makeSoundV2(const AnimalV2& animal)
{
    // run-time polymorphism w/o pointers, w/o indirection, w/o virtual function calls
    std::visit([](const auto& a){ std::cout << a.communicate() << std::endl; }, animal);
}

// ------------------------------------------------------------

void lec_variant()
{
    std::cout << "--- Lecture: variant ---" << std::endl;

    // variant packs multiple data types into a single type
    // variant is like a C-style union, but type safe
    auto num1 = std::variant<int, double>{4};
    std::cout << std::format("num = {}", std::get<int>(num1)) << std::endl;
    num1 = 3.14159;
    std::cout << std::format("num = {:.3f}", std::get<double>(num1)) << std::endl;

    auto num2 = std::variant<int, double, std::string>{10};
    div_by_two_v1(num2); std::cout << std::format("num = {}\n", std::get<int>(num2));
    num2 = 9.0;
    div_by_two_v1(num2); std::cout << std::format("num = {}\n", std::get<double>(num2));
    num2 = std::string{"11"};
    div_by_two_v1(num2); std::cout << std::format("num = {}\n", std::get<std::string>(num2));
    
    num2 = 10  ; div_by_two_v2(num2); std::cout << std::format("num = {}\n", std::get<int>(num2));
    num2 = 9.0 ; div_by_two_v2(num2); std::cout << std::format("num = {}\n", std::get<double>(num2));
    num2 = "11"; div_by_two_v2(num2); std::cout << std::format("num = {}\n", std::get<std::string>(num2));

    using Node = std::variant<O2Node, O4Node, DirichletNode>;
    const auto M = int{10};
    const auto dt = double{0.1};
    auto u = std::vector<double>(M);
    auto nodes = std::vector<Node>(M, O2Node{});
    nodes[0] = nodes[M-1] = DirichletNode{};
    auto ids = std::views::iota(0, M);
    // initialize u with one period of a sine wave
    std::ranges::for_each(ids, [dx = 1./(M+1), &u](int i){ u[i] = i * dx * 2. * std::numbers::pi_v<double>; });
    std::cout << "u: "; for (double x: u) { std::cout << x << " "; }; std::cout << std::endl;
    // run one update cycle of the numerical scheme
    std::ranges::for_each(ids, [dt, &u, &nodes](int i) {
        std::visit([i, dt, &u](auto& node){ u[i] = node.apply(u, i, dt); }, nodes[i]);
    });
    std::cout << "u: "; for (double x: u) { std::cout << x << " "; }; std::cout << std::endl;

    makeSoundV2(HorseV2{});
    makeSoundV2(CatV2{});
    makeSoundV2(DogV2{});
}

// ============================================================

int main()
{
    std::cout << "Week 2: compile-time code execution" << std::endl;

    lec_template();
    lec_constexpr();
    lec_variant();

    return 0;
}

// ============================================================

