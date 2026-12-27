/*
 * Advent of Code 2024, day 1: Historian Hysteria
 * https://adventofcode.com/2024/day/1
 *
 * Parts 1 and 2.
 * Merge sort (sorting.h), then distances and similarity of the two lists.
 *
 * Usage: ./day01 input
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "sorting.h"

//Parser for integer rowed files
//delete new line at end (opt spaces)
void rnl(char* line) {
	while(*line!='\0') {
		if(*line=='\n') {
			*line='\0';
			break;
		}
		++line;
	}
}
void rnls(char* line) {
	while(*line!='\0') {
		if(*line=='\n') {
			*line='\0';
			break;
		}
		++line;
	}
	line=line-2;
	while(*line==' ') {
		*line='\0';
		--line;
	}
}
//delete first spaces if any
void rfs(char** line) {
	while(**line!='\0') {
		if(**line==' ') {
			++*line;
		} else {
			break;
		}
	}
}
//Split number string at spaces, fills array of strings on stack
void split(char** pscr, char* words[]) {
	rfs(pscr);//remove first spaces, hence passing pointer to pointer.
	char* scr= *pscr;
	int i=0;
	if(*scr=='\0') {
		return ;
	};
	words[i]=scr;
	int sptrack=0;
	++scr;
	while(*scr!='\0') {
		if(*scr==' ') {
			if(sptrack==0) {
				sptrack=1;
				*scr='\0';
			}
		} else {
			if(sptrack==1) {
				sptrack=0;
				++i;
				words[i]=scr;
			}
		}
		++scr;
	}
}
int rspn(char**pscr) {
	rfs(pscr);
	char* scr=*pscr;
	if(*scr=='\0') {
		return -1;
	};
	int sptrack=0;
	int count=0;
	while(*scr!='\0') {
		if(*scr==' ') {
			if(sptrack==0) {
				sptrack=1;
				count++;
			}
		} else {
			if(sptrack==1) {
				sptrack=0;
			}
		}
		++scr;
	}
	return count;
}

//Parse integer like charsets to integers, free of spaces or other nuisances
int ctod (char c) {
	return (int) c- (int) '0';
}
int stoi(char* string) {
	int tmp=0;
	while(*string!='\0') {
		tmp=10*tmp+ctod(*string);
		++string;
	}
	return tmp;
}
// Table manipulation
// Sort a list
int getsign(int a,int b) {
	if(b>=a) {
		return 1;
	} else {
		return -1;
	}
};
// Compute distance between two sorted lists (here by list i mean struct lists, sorting was via heap sort in extra headerfile)
	
int main(int argc, char* argf[]) {
	FILE* f= fopen(argf[1],"r");
	int bf=250;
	char buffer[bf];
	char* cr=&buffer[0];
	cr=fgets(cr,bf,f);
	int* list1 = (int*) malloc(sizeof(int));
	int* list2 = (int*) malloc(sizeof(int));
	int i= 0;
//	printf("No issue here");
//	return 0;
	while(cr!=NULL) {
		rnls(cr);
		rfs(&cr);
		char* wrds[25];
		split(&cr,wrds);
//		printf("\n %s \n",wrds[0]);
//		printf("\n %s \n",wrds[1]);
		list1[i]=stoi(wrds[0]);
		list2[i]=stoi(wrds[1]);
		cr=fgets(cr,bf,f);
//		printf("%d, %d \n",list1[i],list2[i]);
		++i;
		list1=realloc(list1,(i+1)*sizeof(int));
		list2=realloc(list2,(i+1)*sizeof(int));
	}
	int sizes =i;
	struct list tl1 = {list1, list1+sizes, sizes, 1};
	struct list tl2 = {list2, list2+sizes, sizes, 1};
	hsrt(tl1);
	hsrt(tl2);
	prlist(tl1);
	prlist(tl2);
	struct list diff=mins(tl1,tl2);
	abslist(diff);
	prlist(diff);
	printf("\n Distance is %d\n",trace(diff));
//	free(list1);
//	free(list2);
	printf("I appear %d times", rsint(list1[0],tl2));
	int part2=rslistsum(tl1, tl2);
	printf("\n Similarity score is %d",part2);
	return 0;
}
