#include <iostream>
#include<string>

class Shapes
{
protected:
	std::string __name_shape;

public:
	
	Shapes(const std::string& name_shape) : __name_shape(name_shape) {}
	virtual ~Shapes() = default;
		
	std::string get_name() const
	{
		return __name_shape ;
	}
	virtual void print_side() const = 0;
	virtual void print_angle() const = 0;
};

class Triangle : public Shapes
{
private:
	double __side_a, __side_b, __side_c;
	double __angle_A, __angle_B, __angle_C;

public:

	Triangle(double side_a, double side_b, double side_c,
		double angle_A, double angle_B, double angle_C):
		Shapes("Triangle"),
		__side_a(side_a), __side_b(side_b), __side_c(side_c),
		__angle_A(angle_A), __angle_B(angle_B), __angle_C(angle_C){}

	double get_side_a() const { return __side_a; }
	double get_side_b() const { return __side_b; }
	double get_side_c() const { return __side_c; }
	double get_angle_A() const { return __angle_A; }
	double get_angle_B() const { return __angle_B; }
	double get_angle_C() const { return __angle_C; }

	void print_side() const override
	{
		std::cout << "Side: a=" << __side_a << ", b=" << __side_b << ", c=" << __side_c  << std::endl;
	}
	void print_angle() const override
	{
		std::cout << "Angle: A=" << __angle_A << ", B=" << __angle_B << ", C=" << __angle_C  << std::endl;
	}
};
class RightTriangle : public Triangle
{
public:
	RightTriangle(double side_a, double side_b, double side_c,double angle_A, double angle_B) :
		Triangle(side_a, side_b,side_c,	angle_A,angle_B,90.0) 
	{
		__name_shape = "Right Triangle";
	}
};

class IsoscelesTriangle : public Triangle
{
public:
	IsoscelesTriangle(double side_a, double side_b,	double angle_A, double angle_B) :
		Triangle(side_a, side_b, side_a, angle_A, angle_B, angle_A)
	{
		__name_shape = "Isosceles Triangle";
	}
};
class EquilateralTriangle : public Triangle
{
public:
	EquilateralTriangle(double side)
		: Triangle(side, side, side, 60.0, 60.0, 60.0)
	{
		__name_shape = "Equilateral Triangle";
	}
};

class Quadrilateral: public Shapes
{
protected:

	double __side_a, __side_b, __side_c, __side_d;
	double __angle_A, __angle_B, __angle_C, __angle_D;

public:
	
	Quadrilateral(double side_a, double side_b, double side_c, double side_d,
		double angle_A, double angle_B, double angle_C, double angle_D):
		Shapes("Quadrilateral"),
		__side_a(side_a), __side_b(side_b), __side_c(side_c), __side_d(side_d),
		__angle_A(angle_A), __angle_B(angle_B), __angle_C(angle_C), __angle_D(angle_D) {
	}
	double get_side_a() const { return __side_a; }
	double get_side_b() const { return __side_b; }
	double get_side_c() const { return __side_c; }
	double get_side_d() const { return __side_d; }
	double get_angle_A() const { return __angle_A; }
	double get_angle_B() const { return __angle_B; }
	double get_angle_C() const { return __angle_C; }
	double get_angle_D() const { return __angle_D; }

	void print_side() const override
	{
		std::cout << "Side: a=" << __side_a << ", b=" << __side_b << ", c=" << __side_c << ", d=" << __side_d << std::endl;
	}
	void print_angle() const override
	{
		std::cout << "Angle: A=" << __angle_A << ", B=" << __angle_B << ", C=" << __angle_C << ", D=" << __angle_D << std::endl;
	}
};
class Parallelogram : public Quadrilateral
{
public:
	Parallelogram(double side_a, double side_b, double angle_A, double angle_B):
		Quadrilateral(side_a,side_b,side_a,side_b,angle_A,angle_B,angle_A,angle_B)	
	{ 
		__name_shape = "Parallelogram";
	}
};
class Rectangle : public Parallelogram
{
public:
	Rectangle(double side_a, double side_b)
		: Parallelogram(side_a, side_b, 90.0, 90.0)
	{
		__name_shape  = "Rectangle";
	}
};
class Rhombus : public Parallelogram
{
public:
	Rhombus(double side, double angle_A, double angle_B)
		: Parallelogram(side, side, angle_A, angle_B)
	{
		__name_shape = "Rhombus";
	}
};
class Square : public Rectangle
{
public:
	Square(double side)	: Rectangle(side, side)
	{
		__name_shape = "Square";
	}
};
void print_info(const Shapes* figure)
{
	std::cout << figure->get_name() << std::endl;
	figure->print_side();
	figure->print_angle();
	std::cout << std::endl;
}
int main()
{
	Triangle tr(5, 6, 3, 65, 43, 54);
	RightTriangle rt(3, 4, 5, 30, 60);
	IsoscelesTriangle it(5, 7, 50, 80);
	EquilateralTriangle et(6);

	Quadrilateral qu(4, 4, 4, 4, 78, 78, 78, 78);
	Rectangle rect(4, 8);
	Square sq(5);
	Parallelogram para(6, 10, 70, 110);
	Rhombus rh(7, 60, 120);
	
	print_info(&tr);
	print_info(&rt);
	print_info(&it);
	print_info(&et);
	print_info(&qu);
	print_info(&rect);
	print_info(&sq);
	print_info(&para);
	print_info(&rh);

	return EXIT_SUCCESS;
}


