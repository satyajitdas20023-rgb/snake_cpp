#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;
void hideCursor() {
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    
    GetConsoleCursorInfo(output, &cursorInfo);
    cursorInfo.bVisible = FALSE; // This completely turns off the visibility
    
    SetConsoleCursorInfo(output, &cursorInfo);
}
const int width = 40, height = 20;
int x, y, fruitX, fruitY, score;
int tailX[100],tailY[100];
int nTail;
enum eDirection {
    STOP ,
    LEFT,
    RIGHT,
    UP,
    DOWN
};
eDirection dir;
bool gameOver;
void setCursorPosition(int x, int y)
{
   HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
   COORD pos = { (SHORT)x, (SHORT)y };
   SetConsoleCursorPosition(output, pos);
}

void setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;//snake head
    fruitX = (rand() % width)+1;
    fruitY = (rand() % height)+1;
    score = 0;
}
void draw()
{
    setCursorPosition(0, 0);//clears console window
    //system("cls");
    for (int i = 0;i < width + 2;i++) cout<<"#";
    cout << endl;
    for (int i = 0;i < height;i++) {
        for (int j = 0;j < width;j++) {
            if (j == 0) cout << "#";//fixed

            if (i == y && j == x) cout << "O";
            else if (i == fruitY && j == fruitX) cout << "F";
            else {
                bool print=false;
                for(int k=0;k<nTail;k++){
                    
                    if(tailX[k]==j && tailY[k]==i){
                        cout<<"o";
                        print=true;
                    }
                }

                if(!print) cout << " ";
            }

            if (j == width - 1) cout << "#";
        }
        cout << endl;
    }
    for (int i = 0;i < width + 2;i++) cout << "#";
    cout << endl;
    cout<<"Score = "<<score;
}
void input()
{
    if (_kbhit()) {
        switch (_getch()) {
        case 'w':
            dir = UP;
            break;
        case 'a':
            dir = LEFT;
            break;
        case 's':
            dir = DOWN;
            break;
        case 'd':
            dir = RIGHT;
            break;
        case 'x':
            gameOver = true;
            break;

        }
    }
}
void logic()
{
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0]=x;
    tailY[0]=y;
    for (int i = 1;i < nTail;i++) {
        prev2X=tailX[i];
        prev2Y=tailY[i];
        tailX[i]=prevX;
        tailY[i]=prevY;
        prevX=prev2X;
        prevY=prev2Y;

    }

    switch (dir) {
    case LEFT:
        x--;
        break;
    case RIGHT:
        x++;
        break;
    case UP:
        y--;
        break;
    case DOWN:
        y++;
        break;
    default:
        break;
    }
    

    // if (x >width || x < 0 ||y<0 ||y>=height) {
    //     gameOver = true;
    // }
    for(int i=0;i<nTail;i++){
        if(tailX[i]==x && tailY[i]==y) gameOver=true;
    }

    if(x>width){
        x=0;
    }
    if(x<0){
        x=width;
    }
    if(y<0){
        y=height;
    }
    if(y>height){
        y=0;
    }
    if (x == fruitX && y == fruitY) {
        nTail++;
        score+=10;
        fruitX = (rand() % width)+1;
        fruitY = (rand() % height)+1;
    }

}

int main()
{   
    hideCursor();
    setup();
    while (!gameOver)
    {
        draw();
        input();
        logic();
        Sleep(100);
    }
}