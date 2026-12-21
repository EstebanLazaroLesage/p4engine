#include "display.h"
#include <stdarg.h>
#include <sys/ioctl.h>
#include <unistd.h>

/*
** Board rendering. The first player (Rouge) has the move when turn is even,
** so their pieces are `cur` on even turns and `cur ^ all` on odd turns.
**
** In a terminal, each redraw first pushes the previous screen up into the
** scrollback (so earlier moves can still be seen by scrolling), then draws
** the board centered. Outside a terminal (pipe, file) nothing is cleared.
*/

#define LINE_MAX_LEN 2048

/*
** Size of one cell inside the grid lines. The large grid is used when the
** terminal is tall enough, the medium one otherwise (and outside a terminal).
*/
typedef struct s_layout
{
	int	cw; // cell width, in characters
	int	ch; // cell height, in lines
}		t_layout;

static const t_layout	g_large = {5, 2};
static const t_layout	g_medium = {3, 1};
static const t_layout	*g_layout = &g_medium;

// Lines around the grid: title, blank, marker, numbers, blank, status,
// last move, blank, prompt, and one spare line.
#define EXTRA_LINES 10

/* Terminal size, or 0 x 0 when the output is not a terminal. */
static void	term_size(int *rows, int *cols)
{
	struct winsize	ws;

	*rows = 0;
	*cols = 0;
	if (!isatty(STDOUT_FILENO))
		return ;
	*rows = 24;
	*cols = 80;
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_row && ws.ws_col)
	{
		*rows = ws.ws_row;
		*cols = ws.ws_col;
	}
}

/* Columns a line takes on screen: color codes count for 0, UTF-8 chars 1. */
static int	visible_width(const char *str)
{
	int	width;

	width = 0;
	while (*str)
	{
		if (*str == '\033')
		{
			while (*str && *str != 'm')
				str++;
			if (*str)
				str++;
			continue ;
		}
		if (((unsigned char)*str & 0xC0) != 0x80)
			width++;
		str++;
	}
	return (width);
}

/* Left margin that centers something `width` columns wide. */
static int	margin(int width)
{
	int	rows;
	int	cols;

	term_size(&rows, &cols);
	if (cols == 0)
		return (2);
	return (cols > width ? (cols - width) / 2 : 0);
}

// Width of the grid, borders included, in characters.
static int	grid_width(const t_layout *l)
{
	return (WIDTH * (l->cw + 1) + 1);
}

// Height of the grid, borders included, in lines.
static int	grid_height(const t_layout *l)
{
	return (HEIGHT * (l->ch + 1) + 1);
}

/* Largest grid that fits in the terminal with the text around it. */
static const t_layout	*pick_layout(int msg_lines)
{
	int	rows;
	int	cols;

	term_size(&rows, &cols);
	if (rows >= grid_height(&g_large) + EXTRA_LINES + msg_lines
		&& cols >= grid_width(&g_large) + 2)
		return (&g_large);
	return (&g_medium);
}

// Left margin of the board, used to align the prompt with it.
int	board_margin(void)
{
	return (margin(grid_width(g_layout)));
}

// Prints one line, centered on its own.
static void	put_centered(const char *line)
{
	printf("%*s%s\n", margin(visible_width(line)), "", line);
}

// Prints one line aligned with the left edge of the board.
static void	put_board_line(const char *line)
{
	printf("%*s%s\n", board_margin(), "", line);
}

/* Prints a multi-line text as one block, centered on its widest line. */
void	display_block(const char *text)
{
	const char	*end;
	char		line[LINE_MAX_LEN];
	int			widest;
	int			pad;
	size_t		len;

	widest = 0;
	for (const char *p = text; *p; p = *end ? end + 1 : end)
	{
		end = p + strcspn(p, "\n");
		len = (size_t)(end - p) < sizeof(line) ? (size_t)(end - p) : sizeof(line) - 1;
		memcpy(line, p, len);
		line[len] = '\0';
		if (visible_width(line) > widest)
			widest = visible_width(line);
	}
	pad = margin(widest);
	for (const char *p = text; *p; p = *end ? end + 1 : end)
	{
		end = p + strcspn(p, "\n");
		printf("%*s%.*s\n", end > p ? pad : 0, "", (int)(end - p), p);
	}
}

/* Prints a short note right where the cursor is, aligned with the board. */
void	display_note(const char *fmt, ...)
{
	va_list	ap;

	printf("%*s", board_margin(), "");
	va_start(ap, fmt);
	vprintf(fmt, ap);
	va_end(ap);
	printf("\n");
	fflush(stdout);
}

/* Adds a line to the message shown under the board at the next redraw. */
void	display_msg(t_session *s, const char *fmt, ...)
{
	va_list	ap;
	size_t	len;

	len = strlen(s->msg);
	if (len > 0 && len + 1 < sizeof(s->msg))
	{
		s->msg[len++] = '\n';
		s->msg[len] = '\0';
	}
	va_start(ap, fmt);
	vsnprintf(s->msg + len, sizeof(s->msg) - len, fmt, ap);
	va_end(ap);
}

/* After a win, the winner is the player who just moved (turn odd = Rouge). */
static void	status_line(const t_bboard *board, int won, char *buf, size_t n)
{
	const char	*state;

	if (won && board->turn % 2 == 1)
		state = CLR_RED "Rouge ●" CLR_RST CLR_BOLD " gagne !" CLR_RST;
	else if (won)
		state = CLR_YEL "Jaune ●" CLR_RST CLR_BOLD " gagne !" CLR_RST;
	else if (board->turn >= MAX_MOVES)
		state = CLR_BOLD "match nul" CLR_RST;
	else if (board->turn % 2 == 0)
		state = "au tour de " CLR_RED "Rouge ●" CLR_RST;
	else
		state = "au tour de " CLR_YEL "Jaune ●" CLR_RST;
	snprintf(buf, n, "Coups joués : %d/%d — %s", board->turn, MAX_MOVES,
		state);
}

/* Column of the last move (-1 at the start), found by comparing with the
** previous position. */
static int	last_column(const t_session *s)
{
	bb	played;

	if (s->board.turn == 0)
		return (-1);
	played = s->board.all ^ s->history[s->board.turn - 1].all;
	if (!played)
		return (-1);
	return (__builtin_ctzll(played) / (HEIGHT + 1));
}

/* Appends `count` copies of `str` to `buf`. */
static void	repeat(char *buf, size_t n, const char *str, int count)
{
	for (int i = 0; i < count; i++)
		snprintf(buf + strlen(buf), n - strlen(buf), "%s", str);
}

#define APPEND(buf, n, ...) \
	snprintf((buf) + strlen(buf), (n) - strlen(buf), __VA_ARGS__)

/* A line with `mark` under the center of column `col` (-1: all columns). */
static void	column_line(const t_layout *l, int col, const char *mark,
		char *buf, size_t n)
{
	buf[0] = '\0';
	for (int c = 0; c < WIDTH; c++)
	{
		repeat(buf, n, " ", 1 + l->cw / 2);
		if (col == -1)
			APPEND(buf, n, CLR_BOLD "%d" CLR_RST, c + 1);
		else
			APPEND(buf, n, "%s", c == col ? mark : " ");
		repeat(buf, n, " ", l->cw - l->cw / 2 - 1);
	}
}

/* Horizontal grid line, e.g. "├───┼───┤". */
static void	rule_line(const t_layout *l, const char *left, const char *mid,
		const char *right, char *buf, size_t n)
{
	buf[0] = '\0';
	APPEND(buf, n, "%s", left);
	for (int c = 0; c < WIDTH; c++)
	{
		repeat(buf, n, "─", l->cw);
		APPEND(buf, n, "%s", c < WIDTH - 1 ? mid : right);
	}
}

/* Text of one cell on line `k` of its height. */
static const char	*cell(const t_layout *l, int piece, int k)
{
	if (l->ch == 1)
	{
		if (piece == 1)
			return (CLR_RED " ● " CLR_RST);
		if (piece == 2)
			return (CLR_YEL " ● " CLR_RST);
		return ("   ");
	}
	if (piece == 1)
		return (k == 0 ? CLR_RED " ▄█▄ " CLR_RST : CLR_RED " ▀█▀ " CLR_RST);
	if (piece == 2)
		return (k == 0 ? CLR_YEL " ▄█▄ " CLR_RST : CLR_YEL " ▀█▀ " CLR_RST);
	return ("     ");
}

// Draws the grid and its pieces, top row first.
static void	draw_grid(const t_session *s, const t_layout *l)
{
	char	line[LINE_MAX_LEN];
	bb		red;
	bb		yellow;
	bb		mask;
	int		piece;

	red = (s->board.turn % 2 == 0) ? s->board.cur : s->board.cur ^ s->board.all;
	yellow = s->board.all ^ red;
	rule_line(l, "┌", "┬", "┐", line, sizeof(line));
	put_board_line(line);
	for (int row = HEIGHT - 1; row >= 0; row--)
	{
		for (int k = 0; k < l->ch; k++)
		{
			snprintf(line, sizeof(line), "│");
			for (int c = 0; c < WIDTH; c++)
			{
				mask = (bb)1 << (c * (HEIGHT + 1) + row);
				piece = (red & mask) ? 1 : ((yellow & mask) ? 2 : 0);
				APPEND(line, sizeof(line), "%s│", cell(l, piece, k));
			}
			put_board_line(line);
		}
		if (row > 0)
			rule_line(l, "├", "┼", "┤", line, sizeof(line));
		else
			rule_line(l, "└", "┴", "┘", line, sizeof(line));
		put_board_line(line);
	}
}

/* Moves the previous screen into the scrollback, then centers vertically. */
static void	new_screen(int block_height)
{
	int	rows;
	int	cols;
	int	top;

	term_size(&rows, &cols);
	if (rows == 0)
	{
		printf("\n");
		return ;
	}
	for (int i = 0; i < rows; i++)
		printf("\n");
	printf("\033[H");
	top = (rows - block_height - 1) / 2;
	for (int i = 0; i < top; i++)
		printf("\n");
}

// Number of lines in `str` (0 if empty).
static int	count_lines(const char *str)
{
	int	n;

	if (*str == '\0')
		return (0);
	n = 1;
	for (; *str; str++)
		n += (*str == '\n');
	return (n);
}

// Draws a new screen: board, status, last move and pending messages.
void	display_board(t_session *s)
{
	char	line[LINE_MAX_LEN];
	char	mark[64];
	int		col;
	int		tty;
	int		msg_lines;

	tty = isatty(STDOUT_FILENO);
	col = last_column(s);
	msg_lines = count_lines(s->msg);
	g_layout = pick_layout(msg_lines);
	new_screen(grid_height(g_layout) + EXTRA_LINES - 2 + msg_lines);
	if (tty)
	{
		put_centered(CLR_BOLD "Puissance 4" CLR_RST CLR_DIM
			" — tape help pour l'aide" CLR_RST);
		printf("\n");
	}
	snprintf(mark, sizeof(mark), "%s▼" CLR_RST,
		s->board.turn % 2 == 1 ? CLR_RED : CLR_YEL);
	column_line(g_layout, col, mark, line, sizeof(line));
	put_board_line(line);
	column_line(g_layout, -1, NULL, line, sizeof(line));
	put_board_line(line);
	draw_grid(s, g_layout);
	printf("\n");
	status_line(&s->board, s->won, line, sizeof(line));
	put_centered(line);
	if (col >= 0)
	{
		snprintf(line, sizeof(line), CLR_DIM "Dernier coup : %s en colonne %d"
			CLR_RST, s->board.turn % 2 == 1 ? "Rouge" : "Jaune", col + 1);
		put_centered(line);
	}
	if (s->msg[0])
		display_block(s->msg);
	s->msg[0] = '\0';
	printf("\n");
	fflush(stdout);
}
