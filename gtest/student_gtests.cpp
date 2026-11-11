// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for the shapes and Picture. It is graded: the autograder runs it
// against a correct implementation and against several with one bug each. A test is worth
// something only when it passes on the correct implementation and fails on a broken one, so a
// test that always fails (or that tests nothing) earns nothing.
//
// Two examples are given. Add tests of your own for the areas, for print_all and draw_all,
// for total_area, and for copying a Picture.
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include "circle.hpp"
#include "picture.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include "square.hpp"
#include "triangle.hpp"

#include <sstream>
#include <numbers>
#include <memory>

TEST(ShapeTests, RectangleAreaIsWidthTimesHeight) {
    EXPECT_NEAR(Rectangle({0, 0}, "R", 7, 3).area(), 21.0, 0.001);
}

TEST(PictureTests, AnEmptyPictureHasNoArea) {
    const Picture p;
    EXPECT_DOUBLE_EQ(p.total_area(), 0.0);
}

// ADD YOUR TESTS HERE:
TEST(StudentShapeTests, CircleArea) {
    Circle c({0, 0}, "circle", 3);
    EXPECT_NEAR(c.area(), 9 * std::numbers::pi, 1e-10);
}

TEST(StudentShapeTests, RectangleArea) {
    Rectangle r({0, 0}, "rect", 4, 7);
    EXPECT_DOUBLE_EQ(r.area(), 28.0);
}

TEST(StudentShapeTests, TriangleArea) {
    Triangle t({0, 0}, "triangle", 3, 5);
    EXPECT_DOUBLE_EQ(t.area(), 7.5);
}

TEST(StudentShapeTests, SquareArea) {
    Square s({0, 0}, "square", 6);
    EXPECT_DOUBLE_EQ(s.area(), 36.0);
}

TEST(StudentShapeTests, DegenerateShapes) {
    Circle c({0, 0}, "zero_circle", 0);
    Rectangle r({0, 0}, "zero_rect", 0, 5);
    Triangle t({0, 0}, "zero_triangle", 0, 5);
    Square s({0, 0}, "zero_square", 0);

    EXPECT_DOUBLE_EQ(c.area(), 0.0);
    EXPECT_DOUBLE_EQ(r.area(), 0.0);
    EXPECT_DOUBLE_EQ(t.area(), 0.0);
    EXPECT_DOUBLE_EQ(s.area(), 0.0);
}

// ---------- Shape Drawing Tests ----------

TEST(StudentShapeTests, RectangleDraw) {
    Rectangle r({0, 0}, "rect", 4, 5);
    std::ostringstream out;

    r.draw(out);

    EXPECT_EQ(out.str(), "****\n****\n****\n");
}

TEST(StudentShapeTests, TriangleDraw) {
    Triangle t({0, 0}, "triangle", 5, 5);
    std::ostringstream out;

    t.draw(out);

    EXPECT_EQ(out.str(), "  *\n ***\n*****\n");
}

TEST(StudentShapeTests, DegenerateDrawing) {
    Circle c({0, 0}, "circle", 0);
    Rectangle r({0, 0}, "rect", 0, 3);
    Triangle t({0, 0}, "triangle", 0, 0);

    std::ostringstream circle_out;
    std::ostringstream rect_out;
    std::ostringstream triangle_out;

    c.draw(circle_out);
    r.draw(rect_out);
    t.draw(triangle_out);

    EXPECT_EQ(circle_out.str(), "*\n");
    EXPECT_EQ(rect_out.str(), "\n\n");
    EXPECT_EQ(triangle_out.str(), "");
}

// ---------- Clone Tests ----------

TEST(StudentShapeTests, CircleClone) {
    Circle original({2, 3}, "original", 4);
    std::unique_ptr<Shape> copy(original.clone());

    EXPECT_NE(copy.get(), &original);
    EXPECT_DOUBLE_EQ(copy->area(), original.area());

    std::ostringstream a;
    std::ostringstream b;

    original.print(a);
    copy->print(b);

    EXPECT_EQ(a.str(), b.str());
}

TEST(StudentShapeTests, OtherShapeClones) {
    Rectangle r({0, 0}, "rect", 3, 7);
    Triangle t({0, 0}, "triangle", 4, 5);
    Square s({0, 0}, "square", 6);

    std::unique_ptr<Shape> rc(r.clone());
    std::unique_ptr<Shape> tc(t.clone());
    std::unique_ptr<Shape> sc(s.clone());

    EXPECT_NE(rc.get(), &r);
    EXPECT_NE(tc.get(), &t);
    EXPECT_NE(sc.get(), &s);

    EXPECT_DOUBLE_EQ(rc->area(), 21.0);
    EXPECT_DOUBLE_EQ(tc->area(), 10.0);
    EXPECT_DOUBLE_EQ(sc->area(), 36.0);
}

// ---------- Picture Tests ----------

TEST(StudentPictureTests, EmptyPicture) {
    Picture p;
    std::ostringstream out;

    EXPECT_DOUBLE_EQ(p.total_area(), 0.0);

    p.print_all(out);
    p.draw_all(out);

    EXPECT_EQ(out.str(), "");
}

TEST(StudentPictureTests, SingleShape) {
    Picture p;
    Rectangle r({1, 2}, "rect", 4, 2);

    p.add(r);

    EXPECT_DOUBLE_EQ(p.total_area(), 8.0);

    std::ostringstream out;
    p.print_all(out);

    EXPECT_EQ(
        out.str(),
        "rect at (1, 2) area = 8\n****\n"
    );
}

TEST(StudentPictureTests, AddAndTotalArea) {
    Picture p;

    Circle c({0, 0}, "circle", 2);
    Rectangle r({0, 0}, "rect", 3, 5);
    Triangle t({0, 0}, "triangle", 4, 6);
    Square s({0, 0}, "square", 3);

    p.add(c);
    p.add(r);
    p.add(t);
    p.add(s);

    double expected = 4 * std::numbers::pi + 15 + 12 + 9;

    EXPECT_NEAR(p.total_area(), expected, 1e-10);
}

TEST(StudentPictureTests, PrintOrder) {
    Picture p;

    p.add(Rectangle({0, 0}, "first", 2, 2));
    p.add(Rectangle({0, 0}, "second", 3, 2));
    p.add(Rectangle({0, 0}, "third", 1, 2));

    std::ostringstream out;
    p.print_all(out);

    EXPECT_EQ(
        out.str(),
        "first at (0, 0) area = 4\n"
        "**\n"
        "second at (0, 0) area = 6\n"
        "***\n"
        "third at (0, 0) area = 2\n"
        "*\n"
    );
}

TEST(StudentPictureTests, DrawAllOrder) {
    Picture p;

    p.add(Rectangle({0, 0}, "first", 2, 2));
    p.add(Rectangle({0, 0}, "second", 4, 2));

    std::ostringstream out;
    p.draw_all(out);

    EXPECT_EQ(out.str(), "**\n****\n");
}

// ---------- Copy / Move Tests ----------

TEST(StudentPictureTests, CopyConstructorIndependent) {
    Picture original;
    original.add(Rectangle({0, 0}, "first", 2, 3));

    Picture copy(original);

    EXPECT_DOUBLE_EQ(copy.total_area(), 6.0);

    original.add(Rectangle({0, 0}, "second", 4, 5));

    EXPECT_DOUBLE_EQ(original.total_area(), 26.0);
    EXPECT_DOUBLE_EQ(copy.total_area(), 6.0);
}

TEST(StudentPictureTests, CopyAssignment) {
    Picture a;
    Picture b;

    a.add(Rectangle({0, 0}, "a", 3, 4));
    b.add(Rectangle({0, 0}, "old", 9, 9));

    b = a;

    EXPECT_DOUBLE_EQ(b.total_area(), 12.0);

    a.add(Rectangle({0, 0}, "new", 2, 2));

    EXPECT_DOUBLE_EQ(a.total_area(), 16.0);
    EXPECT_DOUBLE_EQ(b.total_area(), 12.0);

    b = b;
    EXPECT_DOUBLE_EQ(b.total_area(), 12.0);
}

TEST(StudentPictureTests, MoveConstructor) {
    Picture original;
    original.add(Rectangle({0, 0}, "rect", 3, 4));

    Picture moved(std::move(original));

    EXPECT_DOUBLE_EQ(moved.total_area(), 12.0);
    EXPECT_DOUBLE_EQ(original.total_area(), 0.0);

    original.add(Rectangle({0, 0}, "new", 2, 2));
    EXPECT_DOUBLE_EQ(original.total_area(), 4.0);
}

TEST(StudentPictureTests, MoveAssignment) {
    Picture a;
    Picture b;

    a.add(Rectangle({0, 0}, "a", 3, 4));
    b.add(Rectangle({0, 0}, "b", 2, 2));

    b = std::move(a);

    EXPECT_DOUBLE_EQ(b.total_area(), 12.0);

    a.add(Rectangle({0, 0}, "new", 1, 1));
    EXPECT_GT(a.total_area(), 0.0);
}
