#include <iostream>
#include<string>

class Shapes
{
protected:
	std::string __name_shape;
	int __side;

	Shapes(int side,std::string name_shape) :__side(side), __name_shape(name_shape) {}

public:
	Shapes() : Shapes(0,"Figure") {}
	
	int get_side() const
	{
		return __side ;
	}
	std::string get_name() const
	{
		return __name_shape ;
	}
	virtual void print_Shapes()
	{
		std::cout << __name_shape << ": " << __side << std::endl;
	}
};

class Triangle : public Shapes
{	
public:
	
	Triangle():Shapes(3, "Triangle") {}

};

class Quadrangle: public Shapes
{
public:
	Quadrangle() :Shapes(4,"Quadrangle") {}
};

int main()
{
	Shapes shape;
	Triangle triangle;
	Quadrangle quadrangle;

	std::cout << "Number of sides:" << std::endl;
	shape.print_Shapes();
	triangle.print_Shapes();
	quadrangle.print_Shapes();

	return EXIT_SUCCESS;
}


