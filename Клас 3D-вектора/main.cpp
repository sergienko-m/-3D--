// main.cpp — 3 задачі: Vector3, Triangle, дружні числа
#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <limits>
#include <stdexcept>
#include <utility>

// wide-консоль (українська без "????")
#include <io.h>
#include <fcntl.h>

using namespace std;

// ---------- Задача 1: Vector3 ----------
struct Point3 { double x{}, y{}, z{}; };

class Vector3 {
    double dx{}, dy{}, dz{};
public:
    Vector3(double dx = 0, double dy = 0, double dz = 0) : dx(dx), dy(dy), dz(dz) {}

    // Вектор за кінцями відрізка A->B
    static Vector3 FromSegment(const Point3& A, const Point3& B) {
        return Vector3(B.x - A.x, B.y - A.y, B.z - A.z);
    }

    // Властивості
    double X() const { return dx; }
    double Y() const { return dy; }
    double Z() const { return dz; }

    // Довжина
    double length() const { return std::sqrt(dx * dx + dy * dy + dz * dz); }

    // Скалярний добуток
    double dot(const Vector3& o) const { return dx * o.dx + dy * o.dy + dz * o.dz; }

    // Косинус кута між векторами
    double cosAngle(const Vector3& o) const {
        double a = length(), b = o.length();
        if (a == 0.0 || b == 0.0) throw std::domain_error("Angle is undefined for zero-length vector");
        return dot(o) / (a * b);
    }

    // Арифметика
    Vector3 operator+(const Vector3& o) const { return Vector3(dx + o.dx, dy + o.dy, dz + o.dz); }
    Vector3 operator-(const Vector3& o) const { return Vector3(dx - o.dx, dy - o.dy, dz - o.dz); }
};

// ---------- Задача 2: Triangle ----------
struct Point2 { double x{}, y{}; };

static double dist(const Point2& a, const Point2& b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

class Triangle {
    Point2 A{}, B{}, C{};
public:
    Triangle() = default;
    Triangle(Point2 A, Point2 B, Point2 C) : A(A), B(B), C(C) {}

    // Периметр
    double perimeter() const { return dist(A, B) + dist(B, C) + dist(C, A); }

    // Площа (через векторний добуток / формулу шузів)
    double area() const {
        return 0.5 * std::abs((B.x - A.x) * (C.y - A.y) - (B.y - A.y) * (C.x - A.x));
    }

    // Точка перетину медіан (центроїд)
    Point2 centroid() const {
        return Point2{ (A.x + B.x + C.x) / 3.0, (A.y + B.y + C.y) / 3.0 };
    }

    bool isValid() const { return area() > 0.0; }
};

// ---------- Задача 3: Дружні числа ----------
static long long sumProperDivisors(long long n) {
    if (n <= 1) return 0;
    long long s = 1; // 1 — власний дільник для n>1
    long long r = (long long)llround(std::sqrt((long double)n));
    for (long long d = 2; d <= r; ++d) {
        if (n % d == 0) {
            long long q = n / d;
            s += d;
            if (q != d) s += q;
        }
    }
    return s;
}

static std::vector<std::pair<long long, long long>> amicableInRange(long long a, long long b) {
    std::vector<std::pair<long long, long long>> res;
    if (a > b) std::swap(a, b);
    for (long long m = a; m <= b; ++m) {
        long long n = sumProperDivisors(m);
        // уникаємо дублікатів: беремо лише n>m і в межах
        if (n > m && n >= a && n <= b && sumProperDivisors(n) == m) {
            res.emplace_back(m, n);
        }
    }
    return res;
}

// ---------- ГОЛОВНА ФУНКЦІЯ ----------
int main() {
    // Увімкнути UTF-16 вивід/ввід у консолі Windows
    (void)_setmode(_fileno(stdout), _O_U16TEXT);
    (void)_setmode(_fileno(stdin), _O_U16TEXT);

    std::wcout << std::fixed << std::setprecision(4);

    // ===== ЗАДАЧА 1 =====
    std::wcout << L"=== Задача 1: Vector3 ===\n";
    Point3 A{ 1,2,3 }, B{ 4,6,3 };         // v1 = (3,4,0)
    Point3 C{ -2,0,5 }, D{ 1,0,1 };        // v2 = (3,0,-4)
    Vector3 v1 = Vector3::FromSegment(A, B);
    Vector3 v2 = Vector3::FromSegment(C, D);

    std::wcout << L"v1 = (" << v1.X() << L"," << v1.Y() << L"," << v1.Z() << L"), |v1| = " << v1.length() << L"\n";
    std::wcout << L"v2 = (" << v2.X() << L"," << v2.Y() << L"," << v2.Z() << L"), |v2| = " << v2.length() << L"\n";

    Vector3 vsum = v1 + v2;
    Vector3 vdiff = v1 - v2;
    std::wcout << L"v1 + v2 = (" << vsum.X() << L"," << vsum.Y() << L"," << vsum.Z() << L")\n";
    std::wcout << L"v1 - v2 = (" << vdiff.X() << L"," << vdiff.Y() << L"," << vdiff.Z() << L")\n";
    std::wcout << L"v1 · v2 = " << v1.dot(v2) << L"\n";
    try {
        std::wcout << L"cos(angle(v1,v2)) = " << v1.cosAngle(v2) << L"\n";
    }
    catch (const std::exception& e) {
        std::wcout << L"cos(angle) error: " << e.what() << L"\n";
    }

    // ===== ЗАДАЧА 2 =====
    std::wcout << L"\n=== Задача 2: Triangle ===\n";
    Triangle t({ 0,0 }, { 4,0 }, { 0,3 }); // прямокутний 3-4-5
    std::wcout << L"Perimeter = " << t.perimeter() << L"\n";
    std::wcout << L"Area      = " << t.area() << L"\n";
    auto g = t.centroid();
    std::wcout << L"Centroid  = (" << g.x << L", " << g.y << L")\n";
    std::wcout << L"Is valid? = " << (t.isValid() ? L"yes" : L"no") << L"\n";

    // ===== ЗАДАЧА 3 =====
    std::wcout << L"\n=== Задача 3: Дружні числа [1;10000] ===\n";
    auto pairs = amicableInRange(1, 10000);
    for (const auto& p : pairs)
        std::wcout << p.first << L"  <->  " << p.second << L"\n";
    if (pairs.empty())
        std::wcout << L"Пар не знайдено\n";

    return 0;
}
