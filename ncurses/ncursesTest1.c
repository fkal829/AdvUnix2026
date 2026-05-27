#include <ncurses.h>
#include <locale.h>
#include <unistd.h>

#define MAX_BULLETS 100

typedef struct {
    int y;
    int x;
    int active;
} Bullet;

int main() {
    setlocale(LC_ALL, "");

    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);

    nodelay(stdscr, TRUE); 
    // getch()가 입력을 기다리지 않고 바로 넘어가게 함

    int y = LINES / 2;
    int x = COLS / 2;

    const char *player = "(^_^)";
    int player_width = 5;

    Bullet bullets[MAX_BULLETS] = {0};

    while (1) {
        clear();

        mvprintw(0, 0, "Arrow keys: move | Space: shoot | q: quit");

        // 플레이어 출력
        mvprintw(y, x, "%s", player);

        // 총알 이동 + 출력
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (bullets[i].active) {
                bullets[i].x += 1;

                if (bullets[i].x >= COLS) {
                    bullets[i].active = 0;
                } else {
                    mvprintw(bullets[i].y, bullets[i].x, "*");
                }
            }
        }

        refresh();

        int ch = getch();

        if (ch == 'q') {
            break;
        }

        switch (ch) {
            case KEY_UP:
                if (y > 1) y--;
                break;

            case KEY_DOWN:
                if (y < LINES - 1) y++;
                break;

            case KEY_LEFT:
                if (x > 0) x--;
                break;

            case KEY_RIGHT:
                if (x < COLS - player_width) x++;
                break;

            case ' ':
                for (int i = 0; i < MAX_BULLETS; i++) {
                    if (!bullets[i].active) {
                        bullets[i].active = 1;
                        bullets[i].y = y;
                        bullets[i].x = x + player_width;
                        break;
                    }
                }
                break;
        }

        usleep(50000);
        // 0.05초마다 화면 갱신
    }

    endwin();
    return 0;
}