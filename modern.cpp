#include <cmath>
#include <iostream>
#include <vector>
#include <array>
#include <functional>
#include <algorithm>
#include <numeric>
#include <random>
#include <ranges>  // for views
#include <memory>

// ============================================================

template <typename T>
void printv(const std::vector<T>& v)
{
    for (const auto& x : v) { std::cout << x << " "; }
    std::cout << std::endl;
}

// ============================================================

std::vector<int> sequence(int first, int last)
{
    auto res = std::vector<int>(last-first);
    for (int i = 0; i < res.size(); ++i) {
        res[i] = first + i;
    }
    return res;
}

void lec_vectors()
{
    std::cout << "\n------ Lecture: vectors ------" << std::endl;
    printv(sequence(10,16));
}

void lec_arrays()
{
    std::cout << "\n------ Lecture: arrays ------" << std::endl;

    // Declare a 2D array with 3 rows and 4 columns.
    auto a1 = std::array<std::array<int,4>,3>{};  // init to 0
    for (const auto& row : a1) {
        for (auto x : row) {
            std::cout << x << " ";
        }
        std::cout << std::endl;
    }
}

// ============================================================

void lec_ranges()
{
    std::cout << "\n------ Lecture: ranges ------" << std::endl;

    // Using the std::iota and ranges::transform algorithm, 
    //   generate a vector v containing the first 20 multiples of 7.
    // 1 + til 20
    auto v1 = std::vector<int>(20);
    std::iota(v1.begin(), v1.end(), 1);
    std::ranges::transform(v1, v1.begin(), [](auto i){ return i * 7; });
    printv(v1);
    // Then, with ranges::any_of(v,lambda) and the appropriate lambda function,
    //   check if there is at least one multiple of 28 in v.
    std::cout << "At least one multiple of 28: " 
        << std::boolalpha
        << std::ranges::any_of(v1, [](auto x){ return (x % 28) == 0; })
        << std::endl;

    // By using the algortihms std::transform_reduce() and ranges::generate(), 
    //   determine the average and standard deviation of 100000 integer random numbers, 
    //   uniformly generated between 1 and 99.
    auto engine = std::mt19937{42};
    auto uniform = std::uniform_int_distribution<int>{1, 99};
    auto rand_int = [&uniform, &engine](){ return uniform(engine); };
    auto v2 = std::vector<int>(100'000);
    std::ranges::generate(v2, rand_int);
    auto avg = [&v2](double x){ return x / v2.size(); };
    double m = std::transform_reduce(v2.begin(), v2.end(), double{}, std::plus{}, avg);
    auto var = [&v2, m](double x){ double x0 = x - m; return x0*x0 / v2.size(); };
    double v = std::transform_reduce(v2.begin(), v2.end(), double{}, std::plus{}, var);
    std::cout << "Mean: " << m << ", " << "Stdev: " << std::sqrt(v) << std::endl;

    // Let us assume that a ranges::transform(v,v.begin,lambda) is given,
    //   where lambda returns the square of its input argument.
    // Write the same operation with ranges::for_each().
    auto v3 = std::vector<int>{1,2,3,4,5};
    std::ranges::transform(v3, v3.begin(), [](int x){ return x*x; });
    printv(v3);
    std::ranges::for_each(v3, [](int& x){ x *= x; });
    printv(v3);

    // For a given vector v of size n write a ranges::for_each() algorithm that 
    //   computes a vector w such that w[i]=0.5*(v[i-1] + v[i+1]), for i=1 to n-2.
    int n = 11;
    auto v4 = std::vector<double>(n);
    std::iota(v4.begin(), v4.end(), 0.0);
    auto w4 = std::vector<double>(n);
    auto idx4 = std::vector<int>(n - 2);
    std::iota(idx4.begin(), idx4.end(), 1);
    std::ranges::for_each(idx4, [&v4, &w4](int i){ w4[i] = 0.5 * (v4[i-1] + v4[i+1]); });
    printv(w4);
}

// ============================================================

void lec_views()
{
    std::cout << "\n------ Lecture: views ------" << std::endl;

    // Without using ranges::reverse, use ranges::for_each and view::iota 
    //   to reverse the order of the elements in a vector v.
    auto v1 = std::vector<int>(10);
    std::ranges::iota(v1, 1);
    int n1 = v1.size();
    auto transpose = [&v1,n1](int i) { std::swap(v1[i], v1[n1-1-i]); };
    std::ranges::for_each(std::views::iota(0, n1/2), transpose);
    printv(v1);

    // Write a composition of views which takes a view on the multiples of 18,
    //   filter those that are multiple of 27, and 
    //   select the first 2 elements that verify this property.
    auto data_transform2
        = std::views::iota(1)
        | std::views::transform([](auto x) { return 18*x; })
        | std::views::filter([](auto x) { return x % 27 == 0; })
        | std::views::take(2);
    std::ranges::for_each(data_transform2, [](auto x) { std::cout << x << " "; });
    std::cout << std::endl;

    // Write a composition of views that describe the coordinates x of n grid points 
    //   covering the interval [0,1].
    double lb = 0.0, ub = 1.0;
    int n = 9;
    auto rescale = [lb,ub,n](double x) { return lb + x * (ub-lb)/(n-1); };
    auto data_transform3 = std::views::iota(0, n) | std::views::transform(rescale);
    std::ranges::for_each(data_transform3, [](auto x) { std::cout << x << " "; });
    std::cout << std::endl;
}

// ============================================================

void lec_smart_ptrs()
{
    std::cout << "\n------ Lecture: smart pointers ------" << std::endl;

    // a vector of unique pointers to an array
    auto n = int{4};
    auto v1 = std::vector<std::unique_ptr<std::array<float,2>>>(n);
    auto x = std::vector<float>{2.f, 4.f, 1.f, 7.f};
    auto y = std::vector<float>{0.f, 8.f, 3.f, 2.f};
    for (int i = 0; i < n; ++i) {
        v1[i] = std::make_unique<std::array<float,2>>(std::array<float,2>{x[i], y[i]});
    }
    for (auto& p : v1) {
        std::cout << "(" << (*p)[0] << "," << (*p)[1] << ")";
    }
    std::cout << std::endl;
    auto rotate = [](auto& ptr_array) 
    {
        auto tmp = (*ptr_array)[0];
        (*ptr_array)[0] = -(*ptr_array)[1];
        (*ptr_array)[1] = tmp;
    };
    std::ranges::for_each(v1, rotate);
    for (auto& p : v1) {
        std::cout << "(" << (*p)[0] << "," << (*p)[1] << ")";
    }
    std::cout << std::endl;

    // Allocate a vector through a smart pointer.
    // How do you invoke the push_back() and size() method for this vector?
    auto v2_ptr = std::make_shared<std::vector<int>>(std::vector<int>{1,2,3,4,5});
    v2_ptr->push_back(6);
    for (int i: *v2_ptr) { std::cout << i << " "; } std::cout << std::endl;

    // Declare an array p of 10 unique pointers to integers.
    // auto p2 = std::array<std::unique_ptr<int>,10>{};
    auto p2 = std::array<std::unique_ptr<int>,10>{};
    // Initialize this array p with a ranges::for_each algorithm so that each pointer points to int{1}.
    std::ranges::for_each(p2, [](std::unique_ptr<int>& p){ p = std::make_unique<int>(1); });
    std::ranges::for_each(p2, [](const auto& p){ std::cout << (*p) << " "; }); std::cout << std::endl;
    // Declare a function f that takes as argument an array p of 10 unique pointers to integers, and adds 1 to each pointed int.
    auto f2_error = [](std::array<std::unique_ptr<int>,10> p){ for (auto& i : p) *i += 1; };
    // Can you call this function with the array p previously declared? If not what should be changed?
    auto f2 = [](std::array<std::unique_ptr<int>,10>& p){ for (auto&& i : p) *i += 1; };
    // Note the double && as i is a reference on a reference. Otherwise, shared pointers can be passed by value, as a copy.
    f2(p2);
    std::ranges::for_each(p2, [](const auto& p){ std::cout << (*p) << " "; }); std::cout << std::endl;

    // Consider a vector p of pointers on 2-element arrays, so that p[i] points to array {i, i+1}.
    int n3 = 5;
    auto p3 = std::vector<std::unique_ptr<std::array<int,2>>>(n3);
    for (int i = 0; i < p3.size(); ++i) {
        p3[i] = std::make_unique<std::array<int,2>>(std::array<int,2>{i,i+1});
    }
    std::ranges::for_each(p3, [](const auto& ptr){ std::cout << "(" << (*ptr)[0] << "," << (*ptr)[1] << ")"; }); std::cout << std::endl;
    // Create a vector q of unique pointers so that each element of q points to a copy of the arrays pointed by each element of p.
    auto q3 = std::vector<std::unique_ptr<std::array<int,2>>>(p3.size());
    for (int i = 0; i < q3.size(); ++i) {
        q3[i] = std::make_unique<std::array<int,2>>(*p3[i]);
    }
    std::ranges::for_each(q3, [](const auto& ptr){ std::cout << "(" << (*ptr)[0] << "," << (*ptr)[1] << ")"; }); std::cout << std::endl;
}

// ============================================================

struct Person
{
    int m_age{};
    float m_height{};
    std::string m_name{"NoBoday"};

    void print() const
    {
        std::cout 
            << "Name=" << m_name 
            << ", Age=" << m_age
            << ", Height=" << m_height
            << std::endl;
    }
};

// ------------------------------------------------------------

// a function object
struct FuncCounter
{
    int m_count{};

    int operator()(int increment)
    {
        m_count += increment;
        return m_count;
    }
};

struct FuncIdx
{
    int m_nx{0};

    int operator()(int i, int j)
    {
        return i * m_nx + j;
    }
};

// ------------------------------------------------------------

struct Shape
{
    virtual ~Shape() = default;

    virtual bool left_of(double x) const = 0;
    virtual void print() const = 0;
};

struct Circle : public Shape
{
    double m_x{}, m_y{}, m_r{};

    Circle(double x, double y, double r)
        : m_x{x}, m_y{y}, m_r{r}
    {}

    bool left_of(double x) const override { return m_x + m_r < x; }

    void print() const override
    {
        std::cout << "Circle(x=" << m_x << ",y=" << m_y << ",r=" << m_r << ")" << std::endl;
    }
};

struct Rectangle : public Shape
{
    double m_x1{}, m_y1{}, m_x2{}, m_y2{};

    Rectangle(double x1, double y1, double x2, double y2)
        : m_x1{x1}, m_y1{y1}, m_x2{x2}, m_y2{y2}
    {}

    bool left_of(double x) const override { return m_x2 < x; }

    void print() const override
    {
        std::cout 
            << "Rectangle(x1=" << m_x1 << ",y1=" << m_y1
            << ",x2=" << m_x2 << ",y2=" << m_y2 << ")" 
            << std::endl;
    }
};

// ------------------------------------------------------------

// Define an abstract interface class Person, and two specialized derived classes, 
//   "Adult" and "Child", that inherit from Person.
// Propose a virtual method, "behavior()", that differs for an "Adult" object and a "Child" object.
struct Human
{
    virtual ~Human() = default;
    virtual void behavior() = 0;
};

// For instance, for a child, this function increments the variable "count_children". 
struct Adult : public Human
{
    static int m_count_adults;
    void behavior() override { m_count_adults++; }
};

int Adult::m_count_adults{0};

// For adults, it increments the variable "count_adults". 
struct Child : public Human
{
    static int m_count_children;
    void behavior() override { m_count_children++; }
};

int Child::m_count_children{0};

// ------------------------------------------------------------

void lec_classes()
{
    std::cout << "\n------ Lecture: classes ------" << std::endl;

    // NOTE: in a name list, some values can be omitted, but the order should be preserved
    auto john = Person{ .m_height=0.52, .m_name="John" };
    john.print();

    // a stateful function
    auto f_cnt = FuncCounter{10};
    for (int i = 0; i < 5; ++i) {
        std::cout << "Counter: " << f_cnt(1) << std::endl;
    }
    auto f_idx = FuncIdx{5};
    std::cout << "Index: " << f_idx(3,4) << std::endl;

    // Let us have a vector "persons" of instances of the structure Person. 
    auto people = std::vector<Person>{Person{15,1.70,"Abc"}, Person{21,1.80,"Def"}, Person{10,1.65,"Ghi"}};
    // Write a view which describe the persons whose age is less than 20.
    auto data = people | std::views::filter([](const auto& p) { return p.m_age < 20; });
    std::ranges::for_each(data, [](const Person& p){ std::cout << p.m_name << " "; });
    std::cout << std::endl;

    // Based on the example of Circle and Rectangle, 
    //   define a virtual function "left_of(double x)" which return true 
    //   if the object is entirely on the left of the given x-coordinate, and false otherwise.
    std::vector<std::unique_ptr<Shape>> shapes{};
    shapes.push_back(std::make_unique<Circle>(1, 3, 4));
    shapes.push_back(std::make_unique<Rectangle>(0, 0, 4, 5));
    shapes.push_back(std::make_unique<Circle>(3, 5, 1));
    for (auto& ptr : shapes) ptr->print();
    // Write a view called "shapeLeftOfX", specifying the objects (circles or rectangles) that 
    //   lies entirely on the left of x=5.
    auto xLimit = double{5.};
    auto shapeLeftOfX 
        = shapes 
        | std::views::filter([xLimit](std::unique_ptr<Shape>& ptr){ return ptr->left_of(xLimit); });
    // With a ranges::for_each() algorithm, call the method "whoAmI()" for each element of the view.
    std::ranges::for_each(shapeLeftOfX, [](auto& ptr){ ptr->print(); });

    // Consider an arbitrary collection of adults and children and 
    //   count the number of individual in each group using the polymorphism approach.
    auto people2 = std::vector<std::unique_ptr<Human>>{};
    people2.push_back(std::make_unique<Child>());
    people2.push_back(std::make_unique<Adult>());
    people2.push_back(std::make_unique<Child>());
    people2.push_back(std::make_unique<Child>());
    for (const auto& ptr : people2) ptr->behavior();
    std::cout << "#Children=" << Child::m_count_children << ", "
              << "#Adults=" << Adult::m_count_adults << std::endl;
}

// ============================================================

int main()
{
    std::cout << "====== DOP Week1 ======" << std::endl;

    lec_vectors();
    lec_arrays();
    lec_ranges();
    lec_views();
    lec_smart_ptrs();
    lec_classes();

    return 0;
}

// ============================================================

