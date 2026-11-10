#include "shape.hpp"
#include <ostream>
#include <utility>

Shape::Shape(Point center, std::string name)
    : center(center), name(std::move(name)) {
}

void Shape::print(std::ostream& out) const {
    out << name
        << " at (" << center.x << ", " << center.y << ")"
        << " area = " << area()
        << '\n';
}