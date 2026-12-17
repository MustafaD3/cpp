NAME = identify
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
RM = rm -f

OBJS = main.o Base.o Identify.o

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

main.o: main.cpp Identify.hpp Base.hpp A.hpp B.hpp C.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

Base.o: Base.cpp Base.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

Identify.o: Identify.cpp Identify.hpp Base.hpp A.hpp B.hpp C.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re
