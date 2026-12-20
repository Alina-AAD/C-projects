#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_SPEED 10
#define MIN_SPEED 1

void initialize_grid(int grid[HEIGHT][WIDTH]);
void randomize_grid(int grid[HEIGHT][WIDTH]);
int count_neighbors(const int grid[HEIGHT][WIDTH], int x, int y);
void update_grid(int grid[HEIGHT][WIDTH]);
void draw_grid(const int grid[HEIGHT][WIDTH]);
void load_initial_state(int grid[HEIGHT][WIDTH], int argc, char *argv[]);

int check_stdin_has_data(void);
int read_line_from_stdin(char line[], int max_length);
void copy_line_to_grid(int grid[HEIGHT][WIDTH], const char line[], int y, int length);

void load_from_file(int grid[HEIGHT][WIDTH], const char *filename);
int read_line_from_file(FILE *file, char line[], int max_length);

void handle_input(int *running, int *speed);
void display_info(int speed);
void custom_delay(int speed);

int main(int argc, char *argv[]) {
    int grid[HEIGHT][WIDTH];
    int running = 1;
    int speed = 5;

    load_initial_state(grid, argc, argv);

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    timeout(0);

    while (running == 1) {
        clear();
        draw_grid(grid);
        display_info(speed);
        refresh();
        handle_input(&running, &speed);

        if (running == 1) {
            update_grid(grid);
            custom_delay(speed);
        }
    }

    endwin();
    return 0;
}

void initialize_grid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = 0;
        }
    }
}

void randomize_grid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2;
        }
    }
}

int count_neighbors(const int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx != 0 || dy != 0) {
                int nx = (x + dx + WIDTH) % WIDTH;
                int ny = (y + dy + HEIGHT) % HEIGHT;
                count += grid[ny][nx];
            }
        }
    }

    return count;
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int temp_grid[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            temp_grid[y][x] = grid[y][x];
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = count_neighbors(grid, x, y);

            if (grid[y][x] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    temp_grid[y][x] = 0;
                }
            } else {
                if (neighbors == 3) {
                    temp_grid[y][x] = 1;
                }
            }
        }
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = temp_grid[y][x];
        }
    }
}

void draw_grid(const int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 1) {
                mvaddch(y, x, '#');
            } else {
                mvaddch(y, x, ' ');
            }
        }
    }
}

int check_stdin_has_data(void) {
    int c = getchar();
    int result = 0;
    if (c != EOF) {
        ungetc(c, stdin);
        result = 1;
    }
    return result;
}

int read_line_from_stdin(char line[], int max_length) {
    int pos = 0;

    while (pos < max_length) {
        int c = getchar();

        if (c == EOF) {
            return (pos == 0) ? -1 : pos;
        }
        if (c == '\n') {
            return pos;
        }

        line[pos] = (char)c;
        pos++;
    }

    return pos;
}

void copy_line_to_grid(int grid[HEIGHT][WIDTH], const char line[], int y, int length) {
    int x = 0;

    while (x < WIDTH) {
        if (x < length) {
            grid[y][x] = (line[x] == '#') ? 1 : 0;
        } else {
            grid[y][x] = 0;
        }
        x++;
    }
}

int read_line_from_file(FILE *file, char line[], int max_length) {
    int pos = 0;
    int stop_reading = 0;
    int result = 0;

    while (pos < max_length && stop_reading == 0) {
        int c = fgetc(file);

        if (c == EOF) {
            stop_reading = 1;
            result = (pos == 0) ? -1 : pos;
        } else if (c == '\n') {
            stop_reading = 1;
            result = pos;
        } else {
            line[pos] = (char)c;
            pos++;
        }
    }

    if (stop_reading == 0) {
        result = pos;
    }

    return result;
}

void load_from_file(int grid[HEIGHT][WIDTH], const char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        randomize_grid(grid);
    } else {
        int has_data = 0;

        initialize_grid(grid);

        for (int y = 0; y < HEIGHT; y++) {
            char line[WIDTH + 2];
            int line_length = read_line_from_file(file, line, WIDTH + 1);

            if (line_length == -1) {
                break;
            }

            if (line_length > 0) {
                has_data = 1;
            }
            copy_line_to_grid(grid, line, y, line_length);
        }

        fclose(file);

        if (has_data == 0) {
            randomize_grid(grid);
        }
    }
}

void load_initial_state(int grid[HEIGHT][WIDTH], int argc, char *argv[]) {
    int source_type = 0;  // 1 - файл, 2 - stdin

    if (argc > 1) {
        source_type = 1;
    } else if (check_stdin_has_data() != 0) {
        source_type = 2;
    }

    initialize_grid(grid);

    if (source_type == 1) {
        load_from_file(grid, argv[1]);
    } else if (source_type == 2) {
        int has_data = 0;

        for (int y = 0; y < HEIGHT; y++) {
            char line[WIDTH + 2];
            int line_length = read_line_from_stdin(line, WIDTH + 1);

            if (line_length == -1) {
                break;
            }

            if (line_length > 0) {
                has_data = 1;
            }
            copy_line_to_grid(grid, line, y, line_length);
        }

        if (has_data == 0) {
            randomize_grid(grid);
        }
    } else {
        randomize_grid(grid);
    }
}

void handle_input(int *running, int *speed) {
    int ch = getch();

    if (ch == ERR) {
        return;
    }

    if (ch == ' ') {
        *running = 0;
    } else if (ch == 'a' || ch == 'A') {
        if (*speed < MAX_SPEED) {
            (*speed)++;
        }
    } else if (ch == 'z' || ch == 'Z') {
        if (*speed > MIN_SPEED) {
            (*speed)--;
        }
    } else if (ch == KEY_RESIZE) {
        clear();
        refresh();
    }
}

void display_info(int speed) {
    mvprintw(HEIGHT, 0, "Game of Life - Speed: %d/%d | Controls: A/Z - Speed | SPACE - Quit", speed,
             MAX_SPEED);
    mvprintw(HEIGHT + 1, 0, "Field: %dx%d | Cells are wrapped toroidally", WIDTH, HEIGHT);
}

void custom_delay(int speed) {
    if (speed < 1 || speed > 10) speed = 5;

    long long limit = (2000LL / speed) * 500000LL;

    volatile long long i = 0;
    while (i < limit) {
        i++;
    }
}