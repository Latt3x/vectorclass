#include <iostream>
#include <string>

#include "Vector.h"
#include "StaticArray.h"

void test_vector()
{
    std::cout << "=== Vector<int> ===\n";
    Vector<int> vi;
    for (int i = 0; i < 5; ++i)
    {
        vi.push_back(i * 10);
    }
    for (int x : vi)
    {
        std::cout << x << " ";
    }
    std::cout << "\nsize=" << vi.size() << " capacity=" << vi.capacity() << "\n\n";

    std::cout << "=== Vector<double> ===\n";
    Vector<double> vd;
    for (int i = 0; i < 5; ++i)
    {
        vd.push_back(i * 1.5);
    }
    for (double x : vd)
    {
        std::cout << x << " ";
    }
    std::cout << "\nsize=" << vd.size() << " capacity=" << vd.capacity() << "\n\n";

    std::cout << "=== Vector<std::string> ===\n";
    Vector<std::string> vs{ "one", "two", "three" };
    vs.push_back("four");
    for (const auto& s : vs)
    {
        std::cout << s << " ";
    }
    std::cout << "\nfront=" << vs.front() << " back=" << vs.back() << "\n\n";

    // Перевірка копіювання
    Vector<int> vi_copy = vi;
    vi_copy.push_back(999);
    std::cout << "original size=" << vi.size() << ", copy size=" << vi_copy.size() << "\n\n";
}

void test_static_array()
{
    std::cout << "=== StaticArray<int, 5> ===\n";
    StaticArray<int, 5> arr{ 1, 2, 3, 4, 5 };
    for (int x : arr)
    {
        std::cout << x << " ";
    }
    std::cout << "\nsize=" << arr.size() << "\n";

    arr.fill(7);
    std::cout << "after fill(7): ";
    for (int x : arr)
    {
        std::cout << x << " ";
    }
    std::cout << "\n\n";

    std::cout << "=== StaticArray<double, 3> ===\n";
    StaticArray<double, 3> darr{ 1.1, 2.2, 3.3 };
    std::cout << "front=" << darr.front() << " back=" << darr.back() << "\n";

    try
    {
        darr.at(10);
    }
    catch (const std::out_of_range& e)
    {
        std::cout << "Очікуваний виняток: " << e.what() << "\n";
    }
}

int main()
{
    test_vector();
    test_static_array();
    return 0;
}