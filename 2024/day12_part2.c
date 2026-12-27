/*
 * Advent of Code 2024, day 12: Garden Groups
 * https://adventofcode.com/2024/day/12
 *
 * Part 2.
 * Recursive flood fill; the number of sides equals the number of corners, which
 * are counted from the eight neighbours of each cell.
 *
 * Usage: ./day12_part2 input
 */
#include<string.h>
#include <stdio.h>
#include <stdlib.h>

struct cell {
	char x;
	int mark;
	int bmark;
	int cmark;
	int dmark;
};


int search(char c, char* p, int num) {
	int i=0;
	for(;i<num;++i) {
		if(c==*(p+i)) break;
	}
	if(i!=num) return 1;
	return 0;
}


void process(struct cell*** Sset, char m, int i, int j, int sizer, int sizec,int* area, int* perimeter, int* sides) {
	struct cell** set=*Sset;
	if(set[i][j].x!=m || set[i][j].mark!=0) return;

	set[i][j].mark=1;
	set[i][j].dmark=1; //done with the cell tag.
	++*area;

	int n;
	int sn;
	int dn;
	int hnN = i-1>=0; int heN=j+1<=sizec; int hwN=j-1>=0; int hsN=i+1<=sizer;


	int hn=(hnN && set[i-1][j].x==m);
	int hs= (hsN && set[i+1][j].x==m);
	int he= (heN  && set[i][j+1].x==m);
	int hw= (hwN && set[i][j-1].x==m);
	int hne= (hnN && heN && set[i-1][j+1].x==m);
	int hse= (hsN && heN && set[i+1][j+1].x==m);
	int hnw= (hnN && hwN  && set[i-1][j-1].x==m);
	int hsw=(hsN && hwN && set[i+1][j-1].x==m);

	sn=he+hw+hn+hs;
	dn=hne+hse+hnw+hsw;
	n=sn+dn;

	int hc= (hn&&he&&!hne) + (hs&&hw&&!hsw) + (hn&&hw&&!hnw) + (hs&&he&&!hse);
	int hl= (hn&&hs) || (he&&hw);

	if(sn==0) {set[i][j].cmark=4;}
	if(sn==1) {set[i][j].cmark=2;}
	if(sn==2) {
		if(hl==1) {set[i][j].cmark=0;} 
		else{
			if(hc==0) {set[i][j].cmark=1;
			} else{set[i][j].cmark=2;}
		}
	}
	if(sn==3) {set[i][j].cmark=hc;}
	if(sn==4) {set[i][j].cmark=4-dn;}
	*sides+=set[i][j].cmark;
//	printf("%d,%d,%d,%d,%d,%d,%d,%d,%d for (%d,%d)" , n,hn,hs,he,hw,hne,hnw,hsw,hse,i,j);
//	printf("%d,%d,%d,%d for (%d,%d)" , sn,hc,hl,dn,i,j);
	if(sn<4) set[i][j].bmark=1; ++*perimeter;


	if(hsN) process(Sset,m,i+1,j,sizer,sizec,area,perimeter,sides);
	if(hnN) process(Sset,m,i-1,j,sizer,sizec,area,perimeter,sides);
	if(heN) process(Sset,m,i,j+1,sizer,sizec,area,perimeter,sides);
	if(hwN) process(Sset,m,i,j-1,sizer,sizec,area,perimeter,sides);

	


}


//print 
void printC(struct cell*** set,int sizer, int sizec) {
	printf("\n");
	for(int i=0;i<sizer;++i) {
		for (int j=0;j<sizec;++j) {
			printf("%c",(*set)[i][j].x);
		}
	}
	printf("\n");
}
void printM(struct cell*** set,int sizer, int sizec) {
	printf("\n");
	for(int i=0;i<sizer;++i) {
		for (int j=0;j<sizec;++j) {
			printf("%d",(*set)[i][j].mark);
			(*set)[i][j].mark=0;
			(*set)[i][j].bmark=0;
			(*set)[i][j].cmark=0;
		}
	printf("\n");
	}
	printf("\n");
}
void printB(struct cell*** set,int sizer, int sizec) {
	printf("\n");
	for(int i=0;i<sizer;++i) {
		for (int j=0;j<sizec;++j) {
			printf("%d",(*set)[i][j].bmark);
		}
	printf("\n");
	}
	printf("\n");
}
void printV(struct cell*** set,int sizer, int sizec) {
	printf("\n");
	for(int i=0;i<sizer;++i) {
		for (int j=0;j<sizec;++j) {
			printf("%d",(*set)[i][j].cmark);
		}
	printf("\n");
	}
	printf("\n");
}
int main(int argc, char** argv) {
	FILE* fp=fopen(argv[1],"r");
	struct cell** G=(struct cell**) malloc(200*sizeof(struct cell*));

	for(int i =0;i<200;++i) {
		 G[i]= (struct cell*) malloc(200*sizeof(struct cell));
	}
	int i=0;
	char*c = (char*) malloc(200*sizeof(char));
	char* vars=(char*) malloc(50*sizeof(char));
	int rows=0;
	int cols=0;
	int ants=0;
	while(fgets(c,200,fp)!=NULL) {
		for(int j=0;j<(int)strlen(c);j++) {
			G[i][j].x=c[j];
			G[i][j].mark=0;
			if(rows==0) {++cols;}
			if(!search(c[j],vars,ants) && c[j]!='\n') {
				vars[ants]=c[j];
				++ants;
			}
		}
		++i;
		++rows;
	}

	for(int i =0;i<ants;++i) {printf("%c",vars[i]);}
	printf("\n");
	int tcost2=0;
	for(int k=0;k<ants;++k) {
		int area=0; int perimeter=0; int sides=0;
		int* parea=&area;
		int* pperimeter=&perimeter;
		int* psides=&sides;
		for(int j=0; j<cols;++j) {
			for(int i=0;i<rows;++i) {
				if(G[i][j].x==vars[k] && G[i][j].dmark==0) {
					process(&G,vars[k],i,j,rows,cols,parea,pperimeter,psides);
					printM(&G,rows,cols);
					printf("%c : area=%d, perimeter=%d, sides=%d \n",vars[k],area,perimeter,sides);
					tcost2+=area*sides;
					area=0; perimeter=0; sides=0;
				}
			}
		}
	}
	printf("\n Header \n");
	printf("total cost = %d",tcost2);
	//printf("%d %d",rows,cols);	
//	printC(&G,rows,cols);
//	printM(&G,rows,cols);
//	printB(&G,rows,cols);
//	printV(&G,rows,cols);
	
}
