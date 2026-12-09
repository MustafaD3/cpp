#include "Bureaucrat.hpp"
int main(){
	{
		Bureaucrat mustafa = Bureaucrat("Mustafa");
		std::cout << mustafa.getName() << std::endl;
		std::cout << mustafa.getGrade() << std::endl;
	}
	std::cout << "----------------------------------------" << std::endl;
	{
		Bureaucrat *mustafa = new Bureaucrat("Mustafa",150);
		std::cout << (*mustafa).getName() << std::endl;
		std::cout << (*mustafa).getGrade() << std::endl;
		delete mustafa;
	}
	std::cout << "----------------------------------------" << std::endl;
	{
		Bureaucrat *mustafa = new Bureaucrat("Mustafa",0);
		std::cout << (*mustafa).getName() << std::endl;
		std::cout << (*mustafa).getGrade() << std::endl;
		delete mustafa;
	}
	std::cout << "----------------------------------------" << std::endl;
	{
		Bureaucrat *mustafa = new Bureaucrat("Mustafa",151);
		std::cout << (*mustafa).getName() << std::endl;
		std::cout << (*mustafa).getGrade() << std::endl;
		delete mustafa;
	}
	return (0);
}