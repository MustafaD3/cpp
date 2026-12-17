NAME = serializer
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
RM = rm -f

OBJS = main.o Serializer.o Data.o

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

main.o: main.cpp Serializer.hpp Data.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

Serializer.o: Serializer.cpp Serializer.hpp Data.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

Data.o: Data.cpp Data.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all clean fclean re
