
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

HWND cells[9][9];
HWND btnCheck, btnReset, btnNewGame, btnRules, btnAbout;
HWND comboDifficulty, lblTimer, lblScore, lblMoves, lblTitle;

int secondsElapsed = 0;
int timeLimit = 300;
int score = 0;
int moves = 0;

int easy[9][9] = {
{5,3,0,0,7,0,0,0,0},
{6,0,0,1,9,5,0,0,0},
{0,9,8,0,0,0,0,6,0},
{8,0,0,0,6,0,0,0,3},
{4,0,0,8,0,3,0,0,1},
{7,0,0,0,2,0,0,0,6},
{0,6,0,0,0,0,2,8,0},
{0,0,0,4,1,9,0,0,5},
{0,0,0,0,8,0,0,7,9}
};

int easySol[9][9] = {
{5,3,4,6,7,8,9,1,2},
{6,7,2,1,9,5,3,4,8},
{1,9,8,3,4,2,5,6,7},
{8,5,9,7,6,1,4,2,3},
{4,2,6,8,5,3,7,9,1},
{7,1,3,9,2,4,8,5,6},
{9,6,1,5,3,7,2,8,4},
{2,8,7,4,1,9,6,3,5},
{3,4,5,2,8,6,1,7,9}
};

int medium[9][9] = {
{0,0,0,2,6,0,7,0,1},
{6,8,0,0,7,0,0,9,0},
{1,9,0,0,0,4,5,0,0},
{8,2,0,1,0,0,0,4,0},
{0,0,4,6,0,2,9,0,0},
{0,5,0,0,0,3,0,2,8},
{0,0,9,3,0,0,0,7,4},
{0,4,0,0,5,0,0,3,6},
{7,0,3,0,1,8,0,0,0}
};

int mediumSol[9][9] = {
{4,3,5,2,6,9,7,8,1},
{6,8,2,5,7,1,4,9,3},
{1,9,7,8,3,4,5,6,2},
{8,2,6,1,9,5,3,4,7},
{3,7,4,6,8,2,9,1,5},
{9,5,1,7,4,3,6,2,8},
{5,1,9,3,2,6,8,7,4},
{2,4,8,9,5,7,1,3,6},
{7,6,3,4,1,8,2,5,9}
};

int hard[9][9] = {
{0,2,0,6,0,8,0,0,0},
{5,8,0,0,0,9,7,0,0},
{0,0,0,0,4,0,0,0,0},
{3,7,0,0,0,0,5,0,0},
{6,0,0,0,0,0,0,0,4},
{0,0,8,0,0,0,0,1,3},
{0,0,0,0,2,0,0,0,0},
{0,0,9,8,0,0,0,3,6},
{0,0,0,3,0,6,0,9,0}
};

int hardSol[9][9] = {
{1,2,3,6,7,8,9,4,5},
{5,8,4,2,3,9,7,6,1},
{9,6,7,1,4,5,3,2,8},
{3,7,2,4,6,1,5,8,9},
{6,9,1,5,8,3,2,7,4},
{4,5,8,7,9,2,6,1,3},
{8,3,6,9,2,4,1,5,7},
{2,1,9,8,5,7,4,3,6},
{7,4,5,3,1,6,8,9,2}
};

void UpdateLabels() {
    char t[64];
    sprintf(t,"Score: %d",score); SetWindowText(lblScore,t);
    sprintf(t,"Moves: %d",moves); SetWindowText(lblMoves,t);
}

void LoadPuzzle(HWND hwnd){
    int sel=SendMessage(comboDifficulty,CB_GETCURSEL,0,0);
    int (*p)[9]=easy;
    if(sel==1){ p=medium; timeLimit=600; }
    else if(sel==2){ p=hard; timeLimit=900; }
    else timeLimit=300;

    char s[8];
    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            EnableWindow(cells[i][j],TRUE);
            if(p[i][j]){
                sprintf(s,"%d",p[i][j]);
                SetWindowText(cells[i][j],s);
                EnableWindow(cells[i][j],FALSE);
            } else SetWindowText(cells[i][j],"");
        }
    }
    moves=0;
    secondsElapsed=0;
    UpdateLabels();
}

BOOL CheckBoard() {
    int sel=SendMessage(comboDifficulty,CB_GETCURSEL,0,0);
    int (*sol)[9]=easySol;
    if(sel==1) sol=mediumSol;
    if(sel==2) sol=hardSol;

    char txt[8];
    for(int i=0;i<9;i++)
      for(int j=0;j<9;j++){
        GetWindowText(cells[i][j],txt,8);
        if(atoi(txt)!=sol[i][j]) return FALSE;
      }
    return TRUE;
}

LRESULT CALLBACK WndProc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam){
    switch(msg){
    case WM_TIMER:{
        secondsElapsed++;
        int remain=timeLimit-secondsElapsed;
        if(remain<=0){
            KillTimer(hwnd,1);

            MessageBox(
                hwnd,
                "Time Up!",
                "Sudoku",
                MB_OK | MB_ICONWARNING);

            LoadPuzzle(hwnd);

            SetTimer(hwnd,1,1000,NULL);

            return 0;
        }
        char t[64];
        sprintf(t,"Time: %02d:%02d",remain/60,remain%60);
        SetWindowText(lblTimer,t);
        break;
        }
    case WM_COMMAND:
        if(HIWORD(wParam)==EN_CHANGE){
            moves++;
            UpdateLabels();
        }
        if((HWND)lParam==btnNewGame) LoadPuzzle(hwnd);
        if((HWND)lParam==btnReset) LoadPuzzle(hwnd);

        if((HWND)lParam==btnRules)
            MessageBox(hwnd,"Each row, column and 3x3 box must contain digits 1-9 exactly once.","Rules",MB_OK);

        if((HWND)lParam==btnAbout)
            MessageBox(hwnd,"Sudoku Game\nReddy's project","About",MB_OK);

        if((HWND)lParam==btnCheck){
           if(CheckBoard())
            {
                KillTimer(hwnd,1);

                int obtainedScore =(timeLimit - secondsElapsed) * 100 / timeLimit;

                if(obtainedScore < 0)
                obtainedScore = 0;

                score = obtainedScore;

                UpdateLabels();

                char result[300];

                sprintf(
                    result,
                    "Congratulations!\n\n"
                    "Puzzle Solved Successfully.\n\n"
                    "Time Taken: %02d:%02d\n"
                    "Moves: %d\n"
                    "Score: %d",
                    secondsElapsed / 60,
                    secondsElapsed % 60,
                    moves,
                    score);

                MessageBox(
                    hwnd,
                    result,
                    "Game Statistics",
                    MB_OK | MB_ICONINFORMATION);

                return 0;
            }
            else {
                MessageBox(hwnd,"Solution is incorrect.","Sudoku",MB_OK|MB_ICONERROR);
            }
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd,msg,wParam,lParam);
}

int WINAPI WinMain(HINSTANCE h,HINSTANCE p,LPSTR lp,int n){
    WNDCLASS wc={0};
    wc.lpfnWndProc=WndProc;
    wc.hInstance=h;
    wc.lpszClassName="SudokuWindow";
    RegisterClass(&wc);

    HWND hwnd=CreateWindow("SudokuWindow","Sudoku Game",
        WS_OVERLAPPEDWINDOW,100,50,650,760,NULL,NULL,h,NULL);

    lblTitle=CreateWindow("STATIC","SUDOKU GAME",WS_CHILD|WS_VISIBLE,
        250,10,200,25,hwnd,NULL,h,NULL);

    comboDifficulty=CreateWindow("COMBOBOX","",WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST,
        20,20,150,120,hwnd,NULL,h,NULL);
    SendMessage(comboDifficulty,CB_ADDSTRING,0,(LPARAM)"Easy");
    SendMessage(comboDifficulty,CB_ADDSTRING,0,(LPARAM)"Medium");
    SendMessage(comboDifficulty,CB_ADDSTRING,0,(LPARAM)"Hard");
    SendMessage(comboDifficulty,CB_SETCURSEL,0,0);

    lblTimer=CreateWindow("STATIC","Time: 05:00",WS_CHILD|WS_VISIBLE,200,20,120,25,hwnd,NULL,h,NULL);
    lblScore=CreateWindow("STATIC","Score: 0",WS_CHILD|WS_VISIBLE,350,20,100,25,hwnd,NULL,h,NULL);
    lblMoves=CreateWindow("STATIC","Moves: 0",WS_CHILD|WS_VISIBLE,470,20,100,25,hwnd,NULL,h,NULL);

    int sx=20, sy=60;
    for(int i=0;i<9;i++)
      for(int j=0;j<9;j++)
        cells[i][j]=CreateWindow("EDIT","",
        WS_CHILD|WS_VISIBLE|WS_BORDER|ES_CENTER|ES_NUMBER,
        sx+j*55, sy+i*55, 50,50, hwnd,NULL,h,NULL);

    btnCheck=CreateWindow("BUTTON","Check",WS_CHILD|WS_VISIBLE,50,580,100,40,hwnd,NULL,h,NULL);
    btnReset=CreateWindow("BUTTON","Reset",WS_CHILD|WS_VISIBLE,180,580,100,40,hwnd,NULL,h,NULL);
    btnNewGame=CreateWindow("BUTTON","New Game",WS_CHILD|WS_VISIBLE,310,580,120,40,hwnd,NULL,h,NULL);
    btnRules=CreateWindow("BUTTON","Rules",WS_CHILD|WS_VISIBLE,460,580,100,40,hwnd,NULL,h,NULL);
    btnAbout=CreateWindow("BUTTON","About",WS_CHILD|WS_VISIBLE,250,640,100,40,hwnd,NULL,h,NULL);

    ShowWindow(hwnd,n);
    LoadPuzzle(hwnd);
    SetTimer(hwnd,1,1000,NULL);

    MSG msg;
    while(GetMessage(&msg,NULL,0,0)){
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
