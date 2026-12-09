CC = cc
CXXFLAGS = -Wall 
INFILES = hello.c stats.c  main.c
HEADERS = hello.h stats.h 
OBJFILES = $(INFILES:.cpp=.o)

NAME = prog

all: $(NAME)

$(NAME): $(OBJFILES)
	$(CC) $(CXXFLAGS) $(OBJFILES) -o $(NAME)

%.o: %.cpp $(HEADERS)
	$(CC) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJFILES)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re