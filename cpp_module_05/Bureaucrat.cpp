#include "Bureaucrat.hpp"
Bureaucrat::Bureaucrat():_name("Bureaucrat"),_grade(150){
	std::cout << "Default constructor called" << std::endl;
}
Bureaucrat::Bureaucrat(const std::string name,int grade):_name(name){
	try
	{
		this->setGrade(grade);
	}
	catch(Bureaucrat::GradeTooHighException &e)
	{
		std::cerr << "\033[33mConstructing " << this->getName() <<
		" failed: " << e.what() << std::endl <<
		"Grade now set to 150" << "\033[0m" << std::endl;
		this->setGrade(150);
	}
	catch(Bureaucrat::GradeTooLowException &e)
	{
		std::cerr << "\033[33mConstructing " << this->getName() <<
		" failed: " << e.what() << std::endl <<
		"Grade now set to 1" << "\033[0m" << std::endl;
		this->setGrade(1);
	}
	
}
Bureaucrat::Bureaucrat(const std::string name):_name(name),_grade(150){
	std::cout << "Constructor called with name parameter" << std::endl;
}
Bureaucrat::~Bureaucrat()
{
	std::cout << "Destructor called" << std::endl;
}
const std::string Bureaucrat::getName()
{
	return this->_name;
}
int Bureaucrat::getGrade()
{
	return this->_grade;
}
void Bureaucrat::setGrade(int grade)
{
	if(grade > 150)
		throw Bureaucrat::GradeTooHighException();
	else if(grade < 1)
		throw Bureaucrat::GradeTooLowException();
	else
		this->_grade = grade;
}

const char *Bureaucrat::GradeTooLowException::what(void) const throw()
{
	return ("Grade too low");
};

const char *Bureaucrat::GradeTooHighException::what(void) const throw()
{
	return ("Grade too high");
};