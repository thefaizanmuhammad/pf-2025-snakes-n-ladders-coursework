#include <iostream>
#include <cstring>
#include <ctime>
#include <windows.h>
#include <conio.h>
#include <math.h>
#include <limits>

using namespace std;


void hideConsoleCursor()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}


void getRowColbyLeftClick(int& rpos, int& cpos)
{
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD Events;
    INPUT_RECORD InputRecord;
    SetConsoleMode(hInput, ENABLE_PROCESSED_INPUT | ENABLE_MOUSE_INPUT |
        ENABLE_EXTENDED_FLAGS);
    do
    {
        ReadConsoleInput(hInput, &InputRecord, 1, &Events);
        if (InputRecord.EventType == MOUSE_EVENT &&
            InputRecord.Event.MouseEvent.dwButtonState ==
            FROM_LEFT_1ST_BUTTON_PRESSED)
        {
            cpos = InputRecord.Event.MouseEvent.dwMousePosition.X;
            rpos = InputRecord.Event.MouseEvent.dwMousePosition.Y;
            break;
        }
    } while (true);
}


void gotoRowCol(int rpos, int cpos)
{
    COORD scrn;
    HANDLE hOuput = GetStdHandle(STD_OUTPUT_HANDLE);
    scrn.X = cpos;
    scrn.Y = rpos;
    SetConsoleCursorPosition(hOuput, scrn);
}


void color(int k)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, k);
}


void drawALine(int p1r, int p1c, int p2r, int p2c, char sym = -37, float delta = 0.005) {

    for (float alpha = 0; alpha <= 1; alpha += delta) {

        int r = ceil(p1r * alpha + p2r * (1 - alpha));
        int c = ceil(p1c * alpha + p2c * (1 - alpha));

        if (p1r == p2r) {

            r = p1r;
        }
        if (p1c == p2c) {

            c = p1c;
        }

        gotoRowCol(r, c);
        cout << sym;
    }
}

const int rows = 10;
const int cols = 10;

const int totalSnakes =  5;
const int totalLadders = 6;

int board[rows][cols];
int boxColors[rows][cols];

int playerPos[4];
char playerNames[4][20];

int snakeEnding[totalSnakes] = { 77,60,15,70,73 };
int snakeStarting[totalSnakes] = { 95,99,47,89,94};
int ladderEnding[totalLadders] = { 22,29,76,88,98,58 };
int ladderStarting[totalLadders] = {3,8,44,50,62,21};

void initializeBoard() {

    for (int r = 0; r < rows; r++) {

        if (r % 2 == 0) {

            int num = 100 - r * 10;
            for (int c = 0; c < cols; c++) {
                board[r][c] = num;
                num--;
            }

        }
        else {

            int num = 100 - r * 10 - 9;

            for (int c = 0; c < cols; c++) {
                board[r][c] = num;
                num++;
            }
        }
    }
}

void generateBoxColors()
{
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            boxColors[r][c] = 11;
        }
    }
}

void findPosition(int value, int& r, int& c) {

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {

            if (board[i][j] == value) {

                r = i;
                c = j;

                return;
            }
        }
    }
}

void getCellCoordinates(int value, int& sr, int& sc) {

    int r;
    int c;

    findPosition(value, r, c);

    sr = 2 + r * 4 + 2;
    sc = 2 + c * 10 + 5;

}

void drawBoard() {

    int startRow = 2;
    int startCol = 2;

    int cellWidth = 10;
    int cellHeight = 4;

    for (int r = 0; r <= rows; r++) {

        for (int c = 0; c < cols; c++) {

            gotoRowCol(startRow + r * cellHeight, startCol + c * cellWidth);

            cout << "+---------";
        }

        cout << "+";
    }

    for (int r = 0; r < rows; r++) {

        for (int line = 1; line < cellHeight; line++) {
            for (int c = 0; c <= cols; c++) {

                gotoRowCol(startRow + r * cellHeight + line, startCol + c * cellWidth);

                cout << "|";

                if (c < cols) {

                    color(boxColors[r][c] * 16);
                    cout << "         ";
                    color(7);
                }
            }
        }
    }

    for (int r = 0; r < rows; r++) {

        for (int c = 0; c < cols; c++) {

            int sr = startRow + r * cellHeight + 1;
            int sc = startCol + c * cellWidth + 1;

            gotoRowCol(sr, sc);
            color(15);

            cout << board[r][c];
            color(7);
        }
    }
}

void printBoard() {

    drawBoard();

    int startRow = 2;
    int startCol = 2;

    int cellWidth = 10;
    int cellHeight = 4;

    char symbols[4] = { 'A','B','C','D' };

    int colors[4] = { 12,10,14,11 };

    for (int p = 0; p < 4; p++) {

        if (playerPos[p] > 0 &&
            playerPos[p] <= 100) {

            int r;
            int c;

            findPosition(playerPos[p], r, c);

            int sr = startRow + r * cellHeight + 2;
            int sc = startCol + c * cellWidth + 5;

            gotoRowCol(sr, sc);
            color(colors[p]);
            cout << symbols[p];
            color(7);
        }
    }
}

void drawLadders() {

    color(10);

    for (int i = 0; i < totalLadders; i++) {

        int r1;
        int c1;

        int r2;
        int c2;

        getCellCoordinates(ladderStarting[i], r1, c1);
        getCellCoordinates(ladderEnding[i], r2, c2);

        drawALine(r1, c1 - 1, r2, c2 - 1, '*');
        drawALine(r1, c1 + 1, r2, c2 + 1, '*');
    }

    color(7);
}

void drawSnakes() {

    color(12);

    for (int i = 0; i < totalSnakes; i++) {

        int r1;
        int c1;

        int r2;
        int c2;

        getCellCoordinates(snakeStarting[i], r1, c1);
        getCellCoordinates(snakeEnding[i], r2, c2);
        drawALine(r1, c1, r2, c2, '*');
    }

    color(7);
}

void drawSnakesAndLadders() {

    drawLadders();
    drawSnakes();
}

void printDiceBox(int dice) {

    int sr = 5;
    int sc = 115;

    char box = -37;

    color(14);

    gotoRowCol(sr - 2, sc);

    cout << "ROLL DICE";

    gotoRowCol(sr, sc);

    for (int i = 0; i < 12; i++) {

        cout << box;
    }

    for (int i = 1; i <= 5; i++) {

        gotoRowCol(sr + i, sc);

        cout << box;

        for (int j = 1; j <= 10; j++) {

            if (i == 3 && j == 5) {

                color(12);

                cout << dice;

                color(14);
            }
            else {

                cout << " ";
            }
        }

        cout << box;
    }

    gotoRowCol(sr + 6, sc);

    for (int i = 0; i < 12; i++) {

        cout << box;
    }

    color(7);
}

int rollDice() {

    return rand() % 6 + 1;
}

bool isDiceBoxClick(int r, int c)
{
    return (r >= 5 && r <= 11 && c >= 115 && c <= 126);
}

int rollDiceByClick()
{
    int dice = 1;
    int r;
    int c;

    do
    {
        getRowColbyLeftClick(r, c);
    } while (!isDiceBoxClick(r, c));

    for (int i = 0; i < 20; i++)
    {
        dice = rollDice();
        printDiceBox(dice);
        Sleep(100);
    }

    return dice;
}

int checkSnakesAndLadders(int currentPosition) {

    for (int i = 0; i < totalSnakes; i++) {

        if (currentPosition == snakeStarting[i]) {

            gotoRowCol(20, 115);
            cout << "                    ";
            color(12);
            cout << "Snake Bite!";
            Sleep(1200);
            color(7);

            return snakeEnding[i];
        }
    }

    for (int i = 0; i < totalLadders; i++) {

        if (currentPosition == ladderStarting[i]) {

            gotoRowCol(20, 115);
            cout << "                    ";
            color(10);

            cout << "Climbed Ladder!";

            Sleep(1200);
            color(7);

            return ladderEnding[i];
        }
    }

    return currentPosition;
}

void displayWinner(char playerName[]) {

    gotoRowCol(22, 115);

    color(14);

    cout << "*** " << playerName << " WINS! ***";

    gotoRowCol(24, 115);
    cout << "Congratulations!";
    color(7);
}

void movePlayer(int player, int dice) {

    int target = playerPos[player] + dice;

    int animateTo;

    if (target > 100)
    {
        return;
    }

    animateTo = target;

    while (playerPos[player] < animateTo) {

        playerPos[player]++;

        printBoard();
        drawSnakesAndLadders();
        printDiceBox(dice);
        gotoRowCol(18, 115);

        int moveColors[4] = { 12,10,14,11 };
        color(moveColors[player]);

        cout << playerNames[player] << " moving...";

        color(7);
        Sleep(250);
    }

    if (playerPos[player] < 100) {

        int newPos = checkSnakesAndLadders(playerPos[player]);

        if (newPos != playerPos[player]) {

            playerPos[player] = newPos;

            printBoard();
            drawSnakesAndLadders();
            printDiceBox(dice);
        }
    }
}

void initPlayers(int& nop)
{
    system("cls");

    color(11);

    gotoRowCol(0, 0);
    cout << "====================================\n";
    gotoRowCol(1, 0);
    cout << "     BSCS25040 SNAKES AND LADDERS   \n";
    gotoRowCol(2, 0);
    cout << "====================================\n";

    color(7);

    while (true)
    {
        gotoRowCol(4, 0);
        cout << "Enter number of players (1-4): ";
        cin >> nop;

        if (!cin.fail() && nop >= 1 && nop <= 4)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        gotoRowCol(5, 0);
        cout << "Please enter a number from 1 to 4.      ";
    }

    for (int i = 0; i < nop; i++)
    {
        gotoRowCol(7 + i * 4, 0);

        color(14);
        cout << "Player " << i + 1;
        color(7);

        gotoRowCol(8 + i * 4, 0);
        cout << "Enter player name: ";

        cin.getline(playerNames[i], 20);

        if (strlen(playerNames[i]) == 0)
        {
            i--;
            continue;
        }

        playerPos[i] = 0;
    }

    gotoRowCol(25, 0);

    color(10);

    cout << "Press any key to start game...";

    color(7);

    _getch();

    system("cls");
}

int main() {

    hideConsoleCursor();
    srand(time(0));

    int nop = 2;
    initPlayers(nop);

    color(14);

    cout << "====================================\n";
    cout << "     BSCS25040 SNAKES AND LADDERS   \n";
    cout << "====================================\n";

    color(7);

    cout << "\nPlayers:\n";

    char sym[4] = { 'A','B','C','D' };
    for (int i = 0; i < nop; i++) {

        cout << sym[i] << ": " << playerNames[i] << endl;
    }

    cout << "\nPress any key to begin...";

    _getch();

    generateBoxColors();
    initializeBoard();

    for (int i = 0; i < nop; i++) {
        playerPos[i] = 0;
    }

    int turn = 0;

    while (true) {

        system("cls");
        printBoard();
        drawSnakesAndLadders();

        int dispColors[4] = { 12,10,14,11 };

        for (int i = 0; i < nop; i++) {

            gotoRowCol(13 + i, 115);
            color(dispColors[i]);

            cout << sym[i] << ": " << playerNames[i] << " @ " << playerPos[i] << "     ";
            color(7);
        }

        gotoRowCol(18, 115);
        color(dispColors[turn]);

        cout << playerNames[turn] << "'s Turn (" << sym[turn] << ")";

        color(7);
        printDiceBox(1);

        gotoRowCol(19, 115);
        cout << "Click inside the dice box to roll...  ";

        int dice = rollDiceByClick();

        gotoRowCol(19, 115);

        cout << "Rolled a " << dice << "!              ";

        movePlayer(turn, dice);

        if (playerPos[turn] >= 100) {

            playerPos[turn] = 100;

            printBoard();
            drawSnakesAndLadders();
            displayWinner(playerNames[turn]);

            break;
        }

        turn++;

        if (turn == nop) {
            turn = 0;
        }
    }

    gotoRowCol(28, 0);
    _getch();

    return 0;
}