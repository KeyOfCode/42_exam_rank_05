#include "life.h"

int init_game(t_game* game, char* argv[])
{
	game->width = atoi(argv[1]);
	game->height = atoi(argv[2]);
	game->iters = atoi(argv[3]);
	game->alive = '0';
	game->dead = ' ';
	game->draw = 0;
	game->x = 0;
	game->y = 0;
	game->map = (char**)malloc((game->height) * sizeof(char *));
	if (!(game->map))
		return(-1);
	
	for (int i = 0; i < game->height; i++)
	{
		game->map[i] = (char*)malloc((game->width) * sizeof(char));
		if (!(game->map[i]))
			return (free_board(game), -1);
		for (int j = 0; j < game->width; j++)
			game->map[i][j] = game->dead;
	}
	return (0);
}

void fill_board(t_game* game)
{
	char buffer;
	int flag = 0;

	while(read(STDIN_FILENO, &buffer, 1) == 1)
	{
		switch (buffer)
		{
		case 'w':
			if (game->y > 0)
				game->y--;
			break;
		case 's':
			if (game->y < (game->height - 1))
				game->y++;
			break;
		case 'a':
			if (game->x > 0)
				game->x--;
			break;
		case 'd':
			if (game->x < (game->width - 1))
				game->x++;
			break;
		case 'x':
			game->draw = !(game->draw);
			break;
		default:
			flag = 1;
			break;
		}

		if (game->draw && (flag == 0))
			if (game->x >= 0 && game->y >= 0 && game->x < game->width  && game->y < game->height)
				game->map[game->y][game->x] = game->alive;
	}
}

int count_neighbors(t_game * game, int i, int j)
{
	int count = 0;
	for (int di = -1; di < 2; di++)
	{
		for (int dj = -1; dj < 2; dj++)
		{
			if (di == 0 && dj == 0)
				continue;

			int ni = i + di;
			int nj = j + dj;

			if (ni >= 0 && nj >= 0 && nj < game->width  && ni < game->height)
				if (game->map[ni][nj] == game->alive)
					count++;
		}
	}
	return (count);
}

int play(t_game *game)
{
	char** temp = (char**)malloc(game->height * sizeof(char*));
	if (!temp)
		return (-1);
	for (int i = 0; i < game->height; i++)
	{
		temp[i] = (char *)malloc(game->width * sizeof(char));
		if (!(temp[i]))
			return (-1);
	}

	for(int i = 0; i < game->height; i++)
	{
		for(int j = 0; j < game->width; j++)
		{
			int next = count_neighbors(game, i, j);
			if(game->map[i][j] == game->alive)
			{
				if(next == 2 || next == 3)
					temp[i][j] = game->alive;
				else
					temp[i][j] = game->dead;
			}
			else
			{
				if (next == 3)
					temp[i][j] = game->alive;
				else
					temp[i][j] = game->dead;
			}
		}
	}

	free_board(game);
	game->map = temp;
	return (0);
}

void print_board(t_game* game)
{
	for (int i = 0; i < game->height; i++)
	{
		for (int j = 0; j < game->width; j++)
			putchar(game->map[i][j]);
		putchar('\n');
	}
}

/*{
		for (int j = 0; j < game->width; j++)
			putchar(game->board[i][j]);
		putchar('\n');
	}

 */
void free_board(t_game* game)
{
	if (game->map)
	{
		for (int i = 0; i < game->height; i++)
			if (game->map[i])
				free (game->map[i]);
		free(game->map);
	}
}

int main(int argc, char* argv[])
{
	if (argc != 4)
		return(1);
	
	t_game game;

	if (init_game(&game, argv) == -1)
		return (1);
	
	fill_board(&game);

	for (int i = 0; i < game.iters; i++)
	{
		if(play(&game) == -1)
		{
			free_board(&game);
			return(1);
		}
	}
	print_board(&game);
	free_board(&game);
	return (0);
}


