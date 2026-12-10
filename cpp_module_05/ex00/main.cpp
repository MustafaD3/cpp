#include "Bureaucrat.hpp"

int main()
{
	try
	{
		Bureaucrat bob("Bob", 1);
		std::cout << bob << std::endl;
		bob.incrementGrade();
	}
	catch (std::exception &e)
	{
		std::cout << "Caught: " << e.what() << std::endl;
	}

	try
	{
		Bureaucrat nobody("Nobody", 151);
		std::cout << nobody << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Caught: " << e.what() << std::endl;
	}

	try
	{
		Bureaucrat alice("Alice", 150);
		alice.decrementGrade();
	}
	catch (std::exception &e)
	{
		std::cout << "Caught: " << e.what() << std::endl;
	}

	try
	{
		Bureaucrat invalid("Invalid", 0);
		std::cout << invalid << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Caught: " << e.what() << std::endl;
	}

	Bureaucrat normal("Normal", 3);
	std::cout << "Before increment: " << normal << std::endl;
	normal.incrementGrade();
	std::cout << "After increment (grade 2): " << normal << std::endl;
	normal.decrementGrade();
	std::cout << "After decrement (grade 3): " << normal << std::endl;

	Bureaucrat defaultBureaucrat;
	Bureaucrat copy(normal);
	Bureaucrat assigned("Assigned", 150);
	assigned = normal;
	std::cout << "Default: " << defaultBureaucrat << std::endl;
	std::cout << "Copy: " << copy << std::endl;
	std::cout << "Assignment keeps its name: " << assigned << std::endl;
	std::cout << "Getters: " << normal.getName() << ", "
		<< normal.getGrade() << std::endl;

	return 0;
}
