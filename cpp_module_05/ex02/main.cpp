#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <cstdlib>
#include <ctime>

int main()
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));
	Bureaucrat boss("Boss", 1);
	Bureaucrat worker("Worker", 140);

	ShrubberyCreationForm shrub("garden");
	worker.signForm(shrub);
	worker.executeForm(shrub);
	boss.executeForm(shrub);

	RobotomyRequestForm robot("Bender");
	boss.signForm(robot);
	std::cout << "Robotomy: 20 attempts" << std::endl;
	for (int i = 0; i < 20; ++i)
		boss.executeForm(robot);

	PresidentialPardonForm pardon("Arthur");
	boss.signForm(pardon);
	boss.executeForm(pardon);

	PresidentialPardonForm unsignedForm("Unsigned");
	boss.executeForm(unsignedForm);

	return 0;
}
