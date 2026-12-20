#include <stdio.h>

int decode_action(int ch) {
    int res = 0;
    if (ch == 'A' || ch == 'a')
        res = 1;
    else if (ch == 'Z' || ch == 'z')
        res = 2;
    else if (ch == 'K' || ch == 'k')
        res = 3;
    else if (ch == 'M' || ch == 'm')
        res = 4;
    else if (ch == ' ')
        res = 5;
    return res;
}

int read_valid_action(void) {
    int action = 0;
    int done = 0;
    while (!done) {
        int ch = getchar();
        if (ch == EOF) {
            action = -1;
            done = 1;
        } else {
            action = decode_action(ch);
            if (action != 0)
                done = 1;
            else
                done = 0;
        }
    }
    return action;
}

int paddle_hit(int by, int py, int paddle_size) {
    int hit = 0;
    if (by >= py && by < py + paddle_size)
        hit = 1;
    else
        hit = 0;
    return hit;
}

void draw(int width, int height, int paddle_size, int bx, int by, int p1, int p2, int s1, int s2) {
    printf("P1:%d  P2:%d  [A/Z]-P1  [K/M]-P2  [SPACE]-skip\n", s1, s2);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            char c = ' ';
            if (y == 0 || y == height - 1)
                c = '-';
            else if (x == 0 || x == width - 1)
                c = '|';
            else if (x == bx && y == by)
                c = 'O';
            else if (x == 1 && y >= p1 && y < p1 + paddle_size)
                c = '|';
            else if (x == width - 2 && y >= p2 && y < p2 + paddle_size)
                c = '|';
            putchar(c);
        }
        putchar('\n');
    }
    fflush(stdout);
}

int main(void) {
    int width = 80;
    int height = 25;
    int paddle_size = 3;
    int win_score = 21;

    int bx = width / 2;
    int by = height / 2;
    int dx = 1;
    int dy = 1;

    int p1 = 11;
    int p2 = 11;

    int s1 = 0;
    int s2 = 0;

    int over = 0;

    draw(width, height, paddle_size, bx, by, p1, p2, s1, s2);

    while (!over) {
        int action = read_valid_action();

        if (action == -1) {
            over = 1;
        } else {
            if (action == 1) {
                if (p1 > 1) p1--;
            } else if (action == 2) {
                if (p1 < height - paddle_size - 1) p1++;
            } else if (action == 3) {
                if (p2 > 1) p2--;
            } else if (action == 4) {
                if (p2 < height - paddle_size - 1) p2++;
            } else {
            }

            bx += dx;
            by += dy;

            if (by <= 1) {
                by = 1;
                dy = 1;
            } else if (by >= height - 2) {
                by = height - 2;
                dy = -1;
            } else {
            }

            if (bx <= 1) {
                if (paddle_hit(by, p1, paddle_size)) {
                    dx = 1;
                    bx = 2;
                } else {
                    s2++;
                    bx = width / 2;
                    by = height / 2;
                    dx = -1;
                    dy = 1;
                }
            } else {
            }

            if (bx >= width - 2) {
                if (paddle_hit(by, p2, paddle_size)) {
                    dx = -1;
                    bx = width - 3;
                } else {
                    s1++;
                    bx = width / 2;
                    by = height / 2;
                    dx = 1;
                    dy = 1;
                }
            } else {
            }

            if (s1 >= win_score || s2 >= win_score)
                over = 1;
            else
                over = 0;

            draw(width, height, paddle_size, bx, by, p1, p2, s1, s2);
        }
    }

    if (s1 >= 21) {
        printf("Player 1 wins! %d:%d", s1, s2);
    } else if (s2 >= 21) {
        printf("Player 2 wins! %d:%d", s2, s1);
    } else {
        printf("Game ended.");
    }

    return 0;
}