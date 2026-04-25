#include <iostream>
#include <stdexcept>
#include <string>

class UnitCubePoint {
private:
    double x, y, z;

public:
    UnitCubePoint(double x_val, double y_val, double z_val)
        : x(x_val), y(y_val), z(z_val)
    {
        if (x < 0.0 || x > 1.0 || y < 0.0 || y > 1.0 || z < 0.0 || z > 1.0) {
            throw InvalidPointException(x_val, y_val, z_val);
        }
    }

    double getX() const { return x; }
    double getY() const { return y; }
    double getZ() const { return z; }

    void print() const {
        std::cout << "Point(" << x << ", " << y << ", " << z << ")" << std::endl;
    }

    class InvalidPointException : public std::out_of_range {
    private:
        double ex, ey, ez;

    public:
        InvalidPointException(double x, double y, double z)
            : std::out_of_range("Coordinates must be in [0, 1]"),
              ex(x), ey(y), ez(z) {}

        void print() const {
            std::cout << "Exception: " << what() << std::endl;
            std::cout << "Invalid point: Point(" << ex << ", " << ey << ", " << ez << ")" << std::endl;
        }
    };
};

int main() {
    try {
        UnitCubePoint p1(0.5, 0.3, 1.0);
        std::cout << "Successfully created point: ";
        p1.print();
    } catch (const UnitCubePoint::InvalidPointException& e) {
        e.print();
    }

    try {
        UnitCubePoint p2(1.2, 0.5, 0.8);
        std::cout << "This line will not be printed" << std::endl;
    } catch (const UnitCubePoint::InvalidPointException& e) {
        e.print();
    }

    try {
        UnitCubePoint p3(-0.1, 0.7, 0.3);
    } catch (const UnitCubePoint::InvalidPointException& e) {
        e.print();
    }

    return 0;
}