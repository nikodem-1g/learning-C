#include <stdio.h>
#include <ncurses.h>
#include <string.h>

#define MENU_WIDTH 30
#define MENU_HEIGHT 10
#define PADDLE_HEIGHT 4

struct menu {
	int width;
	int height;
	int x_origin;
	int y_origin;
};

typedef struct {
	int x;
	int y;
} vec;

char *choices[] = { 
			"Play",
			"Exit", // exit must be last option
		  };
int n_choices = sizeof(choices) / sizeof(char *);

void print_menu(WINDOW *menu_win, const struct menu *menu, int highlight);
int start_menu(void);
void pong(WINDOW *game_win, vec *ball_pos, vec *ball_dir, int paddle_pos);
void paddle(WINDOW *game_win, int *paddle_pos);

int main()
{	
	initscr();
	clear();
	noecho();
	cbreak();
	curs_set(0);

	int choice = start_menu();

	if(strcmp(choices[n_choices - 1], choices[choice - 1]) == 0)
	{
		endwin();
		return 0;
	}
		
	int row, col;
	getmaxyx(stdscr, row, col);
	struct menu game = { .width = col, .height = row, .y_origin = 0, .x_origin = 0};

	mvhline(game.y_origin, game.x_origin, '-', col);
	mvhline(game.y_origin + row - 1, game.x_origin, '-', col);
	refresh();
	
	vec ball_pos = {col / 2, row / 2};
	vec ball_dir = {1, 1};
	int paddle_pos = row / 2;

	WINDOW *game_win;
	game_win = newwin(game.height - 2, game.width, game.y_origin + 1, game.x_origin);
	keypad(game_win, TRUE);
	nodelay(game_win, TRUE);
	wrefresh(game_win);
	
	while(1)
	{
		paddle(game_win, &paddle_pos);
		pong(game_win, &ball_pos, &ball_dir, paddle_pos);
		napms(80);
	}

	endwin();
	return 0;
}

void pong(WINDOW *game_win, vec *ball_pos, vec *ball_dir, int paddle_pos)
{
	int h, w;
    getmaxyx(game_win, h, w);

    mvwaddch(game_win, ball_pos->y, ball_pos->x, ' ');

	if (ball_pos->y + ball_dir->y < 0 || ball_pos->y + ball_dir->y >= h)
    	ball_dir->y = -ball_dir->y;

    int next_x = ball_pos->x + ball_dir->x;
	int next_y = ball_pos->y + ball_dir->y;

	if (next_x >= w)                      
    	ball_dir->x = -ball_dir->x;
	else if (next_x <= 0)                 
	{
		int bottom = paddle_pos + PADDLE_HEIGHT - 1;
    
    	if ((ball_pos->y >= paddle_pos && ball_pos->y <= bottom) ||
        	(next_y >= paddle_pos && next_y <= bottom))
    	{
        	ball_dir->x = -ball_dir->x;   
    	}
    	else
    	{
        	ball_pos->x = w / 2;          
        	ball_pos->y = h / 2;
    	}
	}

	ball_pos->x += ball_dir->x;
    ball_pos->y += ball_dir->y;

    mvwaddch(game_win, ball_pos->y, ball_pos->x, 'O');

    wrefresh(game_win);
}

void paddle(WINDOW *game_win, int *paddle_pos)
{
	int h = getmaxy(game_win);
	int wish_dir;

	int old_pos = *paddle_pos;

	while((wish_dir = wgetch(game_win)) != ERR)
	{
		switch(wish_dir)
		{
			case KEY_UP:
				if (*paddle_pos > 0)
					(*paddle_pos)--;
				break;
			case KEY_DOWN:
				if (*paddle_pos < h - PADDLE_HEIGHT)
					(*paddle_pos)++;
				break;
		}
	}
	mvwvline(game_win, old_pos, 0, ' ', PADDLE_HEIGHT);
	mvwvline(game_win, *paddle_pos, 0, ' ' | A_REVERSE, PADDLE_HEIGHT);

	wrefresh(game_win);
}

int start_menu(void)
{
	WINDOW *menu_win;
	int highlight = 1;
	int choice = 0;
	int input;

	struct menu start = { .width = MENU_WIDTH, .height = MENU_HEIGHT};
	int row, col;
	getmaxyx(stdscr, row, col);
	start.x_origin = (col - start.width) / 2;
	start.y_origin = (row - start.height) / 2;
		
	menu_win = newwin(start.height, start.width, start.y_origin, start.x_origin);
	keypad(menu_win, TRUE);
	refresh();
	print_menu(menu_win, &start, highlight);
	while(1)
	{	
		input = wgetch(menu_win);
		switch(input)
		{	
			case KEY_UP:
				if(highlight == 1)
					highlight = n_choices;
				else
					--highlight;
				break;
			case KEY_DOWN:
				if(highlight == n_choices)
					highlight = 1;
				else 
					++highlight;
				break;
			case 10:
				choice = highlight;
				break;
			default:
				//handle error cases, to-do!
				break;
		}
		print_menu(menu_win, &start, highlight);
		if(choice != 0)
			break;
	}

	wclear(menu_win);
	wrefresh(menu_win);
	delwin(menu_win);

	return choice;
}

void print_menu(WINDOW *menu_win, const struct menu *menu, int highlight)
{
	int x, y, i;	

	x = menu->width * 0.5 - 2;
	y = menu->height * 0.5;
	box(menu_win, 0, 0);
	mvwprintw(menu_win, y - 3, x, "Pong");
	for(i = 0; i < n_choices; ++i)
	{	if(highlight == i + 1) 
		{	wattron(menu_win, A_REVERSE); 
			mvwprintw(menu_win, y, x, "%s", choices[i]);
			wattroff(menu_win, A_REVERSE);
		}
		else
			mvwprintw(menu_win, y, x, "%s", choices[i]);
		++y;
	}
	wrefresh(menu_win);
}