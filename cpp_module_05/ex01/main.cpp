#include "Bureaucrat.hpp"
#include "Form.hpp"

static void testInvalidGrades(int signGrade, int executeGrade)
{
	std::cout << "Invalid grades: sign " << signGrade
		<< ", execute " << executeGrade << std::endl;
	try
	{
		Form invalid("Invalid", signGrade, executeGrade);
		std::cout << "ERROR: invalid form was accepted" << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Caught: " << e.what() << std::endl;
	}
}

int main()
{
	Bureaucrat boss("Boss", 1);
	Bureaucrat intern("Intern", 150);

	try
	{
		Form tax("Tax 28B", 50, 20);
		intern.signForm(tax);
		boss.signForm(tax);
		std::cout << tax << std::endl;
	}
	catch (std::exception &e)
	{
		std::cout << "Caught: " << e.what() << std::endl;
	}

	testInvalidGrades(0, 50);
	testInvalidGrades(151, 50);
	testInvalidGrades(50, 0);
	testInvalidGrades(50, 151);

	Form boundary("Boundary", 50, 20);
	Bureaucrat tooLow("TooLow", 51);
	Bureaucrat exact("Exact", 50);
	std::cout << "Initially unsigned: " << boundary << std::endl;
	tooLow.signForm(boundary);
	std::cout << "Still unsigned: " << boundary << std::endl;
	exact.signForm(boundary);
	std::cout << "Signed at the exact grade: " << boundary << std::endl;

	Form highest("Highest", 1, 1);
	Form lowest("Lowest", 150, 150);
	boss.signForm(highest);
	intern.signForm(lowest);
	std::cout << highest << std::endl;
	std::cout << lowest << std::endl;

	Form defaultForm;
	Form copy(boundary);
	Form assigned("Assigned", 100, 100);
	assigned = boundary;
	std::cout << "Default: " << defaultForm << std::endl;
	std::cout << "Copy: " << copy << std::endl;
	std::cout << "Assignment keeps name and grades: " << assigned << std::endl;
	std::cout << "Getters: " << boundary.getName() << ", "
		<< boundary.getIsSigned() << ", " << boundary.getSignGrade()
		<< ", " << boundary.getExecuteGrade() << std::endl;

	return 0;
}
