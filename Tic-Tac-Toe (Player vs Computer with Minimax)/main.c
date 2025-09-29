#include <stdio.h>
#include <stdlib.h>


char board[9];


void init(){ for(int i=0;i<9;i++) board[i]=' '; }
void draw(){
printf("%c|%c|%c
-+-+-
%c|%c|%c
-+-+-
%c|%c|%c
",
board[0],board[1],board[2],board[3],board[4],board[5],board[6],board[7],board[8]);
}
int check(char p){
int win[8][3]={{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
for(int i=0;i<8;i++) if(board[win[i][0]]==p && board[win[i][1]]==p && board[win[i][2]]==p) return 1;
return 0;
}
int movesLeft(){ for(int i=0;i<9;i++) if(board[i]==' ') return 1; return 0; }


int minimax(char player){
if(check('X')) return -10;
if(check('O')) return 10;
if(!movesLeft()) return 0;
int best = (player=='O')? -1000:1000;
for(int i=0;i<9;i++) if(board[i]==' '){ board[i]=player; int val = minimax(player=='O'?'X':'O'); board[i]=' ';
if(player=='O') best = (val>best)?val:best; else best = (val<best)?val:best;
}
return best;
}


int findBest(){ int bestVal=-1000, bestMove=-1;
for(int i=0;i<9;i++) if(board[i]==' '){ board[i]='O'; int moveVal = minimax('X'); board[i]=' ';
if(moveVal>bestVal){ bestVal=moveVal; bestMove=i; }
}
return bestMove;
}


int main(){ init(); int player; printf("1: PvP 2: PvC (you=X)
Choice: "); if(scanf("%d", &player)!=1) return 0;
while(1){ draw(); if(check('X')){ printf("X wins
"); draw(); return 0;
}break; } if(check('O')){ printf("O wins
"); break; } if(!movesLeft()){ printf("Draw
"); break; }