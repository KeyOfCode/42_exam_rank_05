#ifndef LIFE_H
#define LIFE_H


#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct s_game
{
	int		width;
	int		height;
	int		iters;
	char	**map;
	char	alive;
	char	dead;
	int		draw;
	int		x;
	int		y;
} t_game;

int		init_game(t_game* game, char* argv[]);
void	fill_board(t_game* game);
void	free_board(t_game* game);
void	print_board(t_game* game);
int		play(t_game* game);


#endif
