#include <stdio.h>
#include <ncurses.h>
#include <string.h>

#define MENU_WIDTH 30
#define MENU_HEIGHT 10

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
	//mvvline(game.y_origin + 1, col / 2, '|', row - 2); should be obsolute with game_win idea
	refresh();
	
	vec ball_pos = {col / 2, row / 2};
	vec ball_dir = {1, 1};
	int paddle_pos;
	int paddle_dir;

	//  to-do: newwin(game_win), can refresh for ball/paddle without printing borders constantly

	//	to-do: input func, remember:
	//  {0,0}--------------
	//    |               |
	//    |               |
	//	  |-----------{row,col}
	int wish_dir;
	keypad(stdscr, TRUE);
	while(1)
	{
		wish_dir = wgetch(stdscr);
		switch(wish_dir)
		{
			case KEY_UP:
			//
			case KEY_DOWN:
			//
		}
	}

	endwin();
	return 0;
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