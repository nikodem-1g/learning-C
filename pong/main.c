#include <stdio.h>
#include <ncurses.h>

#define menu_Width 30
#define menu_Height 10

int startx = 0;
int starty = 0;

char *choices[] = { 
			"Play",
			"Exit",
		  };
int n_choices = sizeof(choices) / sizeof(char *);
void print_menu(WINDOW *menu_win, int highlight);

int main()
{	WINDOW *menu_win;
	int highlight = 1;
	int choice = 0;
	int input;

	initscr();
	clear();
	noecho();
	cbreak();
	startx = (80 - menu_Width) / 2;
	starty = (24 - menu_Height) / 2;
		
	menu_win = newwin(menu_Height, menu_Width, starty, startx);
	keypad(menu_win, TRUE);
	refresh();
	print_menu(menu_win, highlight);
	while(1)
	{	input = wgetch(menu_win);
		switch(input)
		{	case KEY_UP:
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
				//handle error cases
				break;
		}
		print_menu(menu_win, highlight);
		if(choice != 0)
			break;
	}

	if(choice == 2)
	{
		endwin();
		return 0;
	}


	wclear(menu_win);
	wrefresh(menu_win);
	delwin(menu_win);
	
	while(1)
	{
		mvprintw(0, 0, "game code execute");
		clrtoeol();
		refresh();
	}
	
	return 0;
}


void print_menu(WINDOW *menu_win, int highlight)
{
	int x, y, i;	

	x = menu_Width * 0.5 - 2;
	y = menu_Height * 0.5;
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