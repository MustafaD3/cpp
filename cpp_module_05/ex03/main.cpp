#include "Intern.hpp"
#include "Bureaucrat.hpp"
#include <cstdlib>
#include <ctime>

int main()
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));
	Intern intern;
	Bureaucrat boss("Boss", 1);

	AForm *robot = intern.makeForm("robotomy request", "Bender");
	AForm *shrub = intern.makeForm("shrubbery creation", "garden");
	AForm *pardon = intern.makeForm("presidential pardon", "Arthur");
	AForm *unknown = intern.makeForm("coffee form", "Office");

	if (robot)
	{
		boss.signForm(*robot);
		std::cout << "Robotomy: 20 attempts" << std::endl;
		for (int i = 0; i < 20; ++i)
			boss.executeForm(*robot);
		delete robot;
	}
	if (shrub)
	{
		boss.signForm(*shrub);
		boss.executeForm(*shrub);
		delete shrub;
	}
	if (pardon)
	{
		boss.signForm(*pardon);
		boss.executeForm(*pardon);
		delete pardon;
	}
	(void)unknown;

	return 0;
}
