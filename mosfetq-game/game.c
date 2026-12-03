#include <stdio.h>
#include <stdlib.h>
#include <time.h>
char b[9];
int W[8][3]={{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
int win(char p){for(int i=0;i<8;i++)if(b[W[i][0]]==p&&b[W[i][1]]==p&&b[W[i][2]]==p)return 1;return 0;}
int full(){for(int i=0;i<9;i++)if(b[i]==' ')return 0;return 1;}
int mm(int ai){
    if(win('O'))return 1; if(win('X'))return -1; if(full())return 0;
    int best=ai?-2:2;
    for(int i=0;i<9;i++)if(b[i]==' '){
        b[i]=ai?'O':'X'; int s=mm(!ai); b[i]=' ';
        if(ai?s>best:s<best)best=s;
    }
    return best;
}
int aimove(){
    int bm=-1,bs=-2;
    for(int i=0;i<9;i++)if(b[i]==' '){
        b[i]='O'; int s=mm(0); b[i]=' ';
        if(s>bs){bs=s;bm=i;}
    }
    return bm;
}
void draw(){
    printf("\n %c | %c | %c      1 | 2 | 3\n---+---+---    ---+---+---\n %c | %c | %c      4 | 5 | 6\n---+---+---    ---+---+---\n %c | %c | %c      7 | 8 | 9\n\n",
        b[0],b[1],b[2],b[3],b[4],b[5],b[6],b[7],b[8]);
}
int main(){
    srand((unsigned)time(0));
    int you=0,aiw=0,dr=0,lvl=2;
    printf("MOSFETQ - You (X) vs AI (O)\nLevel: 1=easy 2=unbeatable: ");
    if(scanf("%d",&lvl)!=1)lvl=2;
    for(;;){
        for(int i=0;i<9;i++)b[i]=' ';
        int turn=0;
        for(;;){
            int m;
            if(turn==0){
                draw();
                printf("Your move (1-9): ");
                if(scanf("%d",&m)!=1)return 0;
                m--;
                if(m<0||m>8||b[m]!=' '){printf("Invalid move.\n");continue;}
                b[m]='X';
                if(win('X')){draw();printf("You win!\n");you++;break;}
            } else {
                if(lvl==1&&rand()%2){do{m=rand()%9;}while(b[m]!=' ');}
                else m=aimove();
                b[m]='O';
                printf("AI plays %d\n",m+1);
                if(win('O')){draw();printf("AI wins!\n");aiw++;break;}
            }
            if(full()){draw();printf("Draw.\n");dr++;break;}
            turn=!turn;
        }
        printf("Score  You %d  AI %d  Draw %d\nPlay again? (y/n): ",you,aiw,dr);
        char c; if(scanf(" %c",&c)!=1||(c!='y'&&c!='Y'))break;
    }
    return 0;
}
