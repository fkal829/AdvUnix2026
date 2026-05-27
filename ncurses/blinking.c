// ncurses - blinking example codes
#include <ncurses.h>
#include <unistd.h>

int main() {
    initscr();            // Start curses mode
    noecho();             // Don't echo() while we do getch
    curs_set(FALSE); // Hide the cursor

    int x = 10;

    while (1) {
        clear();    // 화면을 지움
        refresh();  // 지운 상태를 보여 줌
        usleep(100000); // 지운 화면을 일부러 오래 보여 줌
        mvprintw(10, x, "Blinking Text");
        refresh();  // 텍스트를 보여 줌
        usleep(100000); // 텍스트를 일부러 오래 보여 줌
        x++; // 텍스트의 위치를 오른쪽으로 이동
        if (x > COLS -1) {
            x = 0; // 화면 끝에 도달하면 다시 왼쪽으로
        }
    }
}