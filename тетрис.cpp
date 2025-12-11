/*********************************
 * Автор:     Иккерт А.С.        *
 * Название:  Тетрис             *
 * Вариант:   7                  *
 *********************************/

#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;

const int W = 10;
const int H = 20;

int figs[7][4][4] = {
    {{0,1,0,0},{0,1,0,0},{0,1,0,0},{0,1,0,0}},
    {{0,0,0,0},{0,1,1,0},{0,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{0,1,1,0},{1,1,0,0},{0,0,0,0}},
    {{0,0,0,0},{1,1,0,0},{0,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{0,1,0,0},{1,1,1,0},{0,0,0,0}},
    {{0,0,0,0},{1,1,1,0},{0,0,1,0},{0,0,0,0}},
    {{0,0,0,0},{1,1,1,0},{1,0,0,0},{0,0,0,0}}
};

int pole[H][W] = {0};
int x = W/2-2;
int y = 0;
int fig = 0;
int sc = 0;

string out;

void ris() {
    out = "========== ТЕТРИС ==========\nУправление: A-left, D-right\n         S-down, W-поворот\n           Q-выход\n=============================\n\n";
    
    int tmp[H][W];
    for(int i=0;i<H;i++)for(int j=0;j<W;j++)tmp[i][j]=pole[i][j];
    
    for(int i=0;i<4;i++)for(int j=0;j<4;j++)if(figs[fig][i][j]&&y+i<H&&x+j<W&&y+i>=0)tmp[y+i][x+j]=2;
    
    for(int i=0;i<H;i++){
        out+="|";
        for(int j=0;j<W;j++){
            if(tmp[i][j]==0)out+=" .";
            else if(tmp[i][j]==1)out+="[]";
            else out+="##";
        }
        out+=" |\n";
    }
    
    out+="+";
    for(int j=0;j<W*2+1;j++)out+="-";
    out+="+\n";
    
    out+="Счет: "+to_string(sc)+"\n";
}

bool stolk() {
    for(int i=0;i<4;i++)for(int j=0;j<4;j++)if(figs[fig][i][j]){
        int nx=x+j,ny=y+i;
        if(nx<0||nx>=W||ny>=H)return 1;
        if(ny>=0&&pole[ny][nx])return 1;
    }
    return 0;
}

void prig() {
    for(int i=0;i<4;i++)for(int j=0;j<4;j++)if(figs[fig][i][j]&&y+i>=0)pole[y+i][x+j]=1;
}

void ochist() {
    for(int i=H-1;i>=0;i--){
        bool poln=1;
        for(int j=0;j<W;j++)if(!pole[i][j]){poln=0;break;}
        if(poln){
            sc+=100;
            for(int i2=i;i2>0;i2--)for(int j=0;j<W;j++)pole[i2][j]=pole[i2-1][j];
            for(int j=0;j<W;j++)pole[0][j]=0;
            i++;
        }
    }
}

void povorot() {
    int st=fig;
    fig=(fig+1)%7;
    if(stolk())fig=st;
}

int main() {
    srand(time(0));
    fig=rand()%7;
    bool end=0;
    
    while(!end){
        ris();
        system("cls");
        cout<<out;
        
        y++;
        if(stolk()){
            y--;
            prig();
            ochist();
            x=W/2-2;
            y=0;
            fig=rand()%7;
            if(stolk())end=1;
        }
        
        if(_kbhit()){
            char k=_getch();
            if(k=='a'||k=='A'){x--;if(stolk())x++;}
            if(k=='d'||k=='D'){x++;if(stolk())x--;}
            if(k=='s'||k=='S'){y++;if(stolk())y--;}
            if(k=='w'||k=='W')povorot();
            if(k=='q'||k=='Q')end=1;
        }
        
        Sleep(300);
    }
    
    cout<<"\nИГРА ОКОНЧЕНА!\nФинальный счет: "<<sc<<"\n\nНажмите любую клавишу...";
    _getch();
    
    return 0;
}