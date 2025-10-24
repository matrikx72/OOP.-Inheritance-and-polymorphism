#include<iostream>
#include<string>

class Figure
{
protected:
	std::string __figure;
	int __side;
	
public:
	Figure(const std::string& figure = "Figure", int side = 0) :__figure(figure), __side(side) {}
	virtual ~Figure() = default;

	virtual bool bool_check() const
	{
		return true;
	}
	virtual void print_info() const
	{
		std::cout << "Figure: " << __figure << std::endl;
		bool correct = bool_check();
		std::cout << (correct ? "Correct" : "Incorrect") << std::endl;
		std::cout << "Number of sides: " << __side << std::endl;
	}
};

class Triangle : public Figure
{
protected:
	double __side_a, __side_b, __side_c;
	double __angle_A, __angle_B, __angle_C;
	virtual void print_warning() const
	{
		if (!bool_check())
		{
			std::cout << "Sum of the angles is not equal to 180" << std::endl;
		}
	}
	
public:

	Triangle(double side_a, double side_b, double side_c,
		double angle_A, double angle_B, double angle_C) :
		Figure("Triangle",3),
		__side_a(side_a), __side_b(side_b), __side_c(side_c),
		__angle_A(angle_A), __angle_B(angle_B), __angle_C(angle_C) {}

	virtual bool bool_check() const override
	{
		const double EPS = 0.000001;
		double sum_angle = __angle_A + __angle_B + __angle_C - 180.0;
		if (sum_angle < 0) sum_angle = -sum_angle;
		return (__side == 3) && (sum_angle < EPS);
	}
	virtual void print_info() const override
	{
		std::cout << std::endl;
		Figure::print_info();
		
		std::cout << "Sides: a=" << __side_a << ", b=" << __side_b << ", c=" << __side_c << std::endl
			      << "Angle: A=" << __angle_A << ", B=" << __angle_B << ", C=" << __angle_C << std::endl;
		
		bool valid = bool_check();
		if (!valid)
		{
			std::cout << std::endl;
			std::cout << "Warning: The figure is invalid or incorrect!" << std::endl;
		}
		print_warning();
	}
};

class RightTriangle : public Triangle
{
protected:
	void print_warning() const override	{ }

public:
	RightTriangle(double side_a, double side_b, double side_c, double angle_A, double angle_B) 
		: Triangle(side_a, side_b, side_c, angle_A, angle_B, 90.0)
	{
		__figure = "Right Triangle";
	}
	bool bool_check() const override
	{
		return Triangle::bool_check() && (__angle_C == 90.0);
	}
	virtual void print_info() const override
	{
		Triangle::print_info();
		std::cout << ((__angle_A + __angle_B == 90) ? "" : "Sum of angles A and B is not equal to 90" ) << std::endl;
	}
};

class IsoscelesTriangle : public Triangle
{
public:
	IsoscelesTriangle(double side_a, double side_b, double angle_A, double angle_B) :
		Triangle(side_a, side_b, side_a, angle_A, angle_B, angle_A)
	{
		__figure = "Isosceles Triangle";
	}
	bool bool_check() const override
	{
		return Triangle::bool_check() && (__side_a == __side_c) && (__angle_A == __angle_C); 
	}
};

class EquilateralTriangle : public Triangle
{
public:
	EquilateralTriangle(double side)
		: Triangle(side, side, side, 60.0, 60.0, 60.0)
	{
		__figure = "Equilateral Triangle";
	}
	bool bool_check() const override
	{
		return Triangle::bool_check() && (__side_a == __side_b && __side_b && __side_c) &&
			(__angle_A == 60.0 && __angle_B == 60.0 && __angle_C == 60.0);
	}
};

class Quadrilateral : public Figure
{
protected:

	double __side_a, __side_b, __side_c, __side_d;
	double __angle_A, __angle_B, __angle_C, __angle_D;
	virtual void print_warning() const
	{
		if (!bool_check())
		{
			std::cout << "Sum of the angles is not equal to 360" << std::endl;
		}
	}

public:

	Quadrilateral(double side_a, double side_b, double side_c, double side_d,
		double angle_A, double angle_B, double angle_C, double angle_D) :
		Figure("Quadrilateral", 4),
		__side_a(side_a), __side_b(side_b), __side_c(side_c), __side_d(side_d),
		__angle_A(angle_A), __angle_B(angle_B), __angle_C(angle_C), __angle_D(angle_D) {
	}
	virtual bool bool_check() const override
	{
		const double EPS = 0.000001;
		double sum_angle = __angle_A + __angle_B + __angle_C + __angle_D - 360.0;
		if (sum_angle < 0) sum_angle = -sum_angle;
		return (__side == 4) && (sum_angle < EPS);
	}
	virtual void print_info() const override
	{
		std::cout << std::endl;
		Figure::print_info();

		std::cout << "Sides: a=" << __side_a << ", b=" << __side_b << ", c=" << __side_c << ", d=" << __side_d << std::endl
			  << "Angle: A=" << __angle_A << ", B=" << __angle_B << ", C=" << __angle_C << ", D=" << __angle_D << std::endl;

		bool valid = bool_check();
		if (!valid)
		{
			std::cout << std::endl;
			std::cout << "Warning: The figure is invalid or incorrect!" << std::endl;
		}
		print_warning();
	}
};
class Parallelogram : public Quadrilateral
{
public:
	Parallelogram(double side_a, double side_b, double angle_A, double angle_B) 
		: Quadrilateral(side_a, side_b, side_a, side_b, angle_A, angle_B, angle_A, angle_B)
	{
		__figure = "Parallelogram";
	}
	bool bool_check() const override
	{
		return Quadrilateral::bool_check() && ((__side_a == __side_c) && (__side_b && __side_d)) 
			                           && ((__angle_A == __angle_C) && (__angle_B == __angle_D));
	}
	virtual void print_info() const override
	{
		Quadrilateral::print_info();
	}
};
class Rectangle : public Parallelogram
{
public:
	Rectangle(double side_a, double side_b)
		: Parallelogram(side_a, side_b, 90.0, 90.0)
	{
		__figure = "Rectangle";
	}
	bool bool_check() const override
	{
		return Parallelogram::bool_check() && (__angle_A == 90.0) && (__angle_B == 90.0);
	}
};
class Rhombus : public Parallelogram
{
public:
	Rhombus(double side, double angle_A, double angle_B)
		: Parallelogram(side, side, angle_A, angle_B)
	{
		__figure = "Rhombus";
	}
	bool bool_check() const override
	{
		return Parallelogram::bool_check() && (__side_a == __side_b);
	}
};
class Square : public Rectangle
{
public:
	Square(double side) : Rectangle(side, side)
	{
		__figure = "Square";
	}
	bool bool_check() const override
	{
		return Rectangle::bool_check() && (__side_a == __side_b);
	}
};



int main()
{
	Figure base_figure;

	Triangle triangle(3, 4, 5, 60, 60, 60);
	RightTriangle right_triangle(3, 4, 7, 30, 60);
	IsoscelesTriangle isosceles_triangle(5, 7, 50, 80);
	EquilateralTriangle equilateral_triangle(6);

	Quadrilateral quadrilateral(4, 5, 6, 7, 90, 80, 100, 90);
	Parallelogram parallelogram(6, 10, 70, 110);
	Rectangle rectangle(4, 8);
	Rhombus rhombus(7, 61, 140);
	Square square(5);
	
	const Figure* figures[] = { &base_figure, &triangle, &right_triangle, &isosceles_triangle,
							   &equilateral_triangle, &quadrilateral, &parallelogram, &rectangle,
							   &rhombus, &square };

	for (const Figure* fig : figures)
	{
		fig->print_info();
	}

	return EXIT_SUCCESS;
}