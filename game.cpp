#include <ncurses.h>

const int SIZE = 3;
char board[SIZE][SIZE];

void resetBoard(){
    for (int r = 0; r < SIZE; r++){
        for (int c = 0; c < SIZE; c++){
            board[r][c] = ' ';
        }
    }
}

char checkWinner() {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
    
        if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }

    if (board[1][1] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[1][1];
    if (board[1][1] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[1][1];
    return ' ';
}

bool isFull() {
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            if (board[r][c] == ' ')
                return false;
    return true;
}

int main() {
    const char *items[] = {"2 Pemain", "Lawan Komputer", "Cara Main", "Keluar"};
    const int N = 4;
    int sel = 0;

    initscr();              
    cbreak();               
    noecho();               
    keypad(stdscr, TRUE);   
    curs_set(0);            

    while (true) {
        erase();
        mvprintw(1, 4, "=== TIC TAC TOE ===");

        for (int i = 0; i < N; i++) {
            if (i == sel) attron(A_REVERSE);   
            mvprintw(3 + i, 4, " %s ", items[i]);
            attroff(A_REVERSE);
        }

        mvprintw(9, 4, "Panah: pilih | Enter: OK");
        refresh();

        int ch = getch();
        if (ch == KEY_UP && sel > 0) sel--;
        else if (ch == KEY_DOWN && sel < N - 1) sel++;
        else if (ch == '\n' || ch == '\r' || ch == KEY_ENTER) break;
    }

    endwin();               
    return 0;
}