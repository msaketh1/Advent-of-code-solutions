/*
 * Advent of Code 2024, day 18: RAM Run
 * https://adventofcode.com/2024/day/18
 *
 * Parts 1 and 2.
 * Recursive flood fill of the grid after every fallen byte.
 * Part 1: size 71 and 1024 bytes; prints the shortest path length.
 * Part 2: use a number of bytes larger than the input has; prints the first byte
 * that blocks the exit, followed by -1. This takes about a minute.
 *
 * Usage: ./day18 size input bytes
 */
#include <fstream>
#include <vector>
#include <string>
#include <iostream>
#include <array>
#include "string_op.hpp"

struct coord {
	char c;
	int num;
};
using Vcoord=std::vector<coord>;
using VVcoord=std::vector<Vcoord>;

void recurse(VVcoord& Vline, int mem, size_t row, size_t col) {
	if(row>=Vline.size()) {return;};
	if(col>=Vline[0].size()) {return;};
	if(Vline[row][col].c=='#') {return;};
	int& state=Vline[row][col].num;
	if(mem<state || state==0) {
		state=mem;
		recurse(Vline,mem+1,row+1,col);
		recurse(Vline,mem+1,row,col+1);
		recurse(Vline,mem+1,row-1,col);
		recurse(Vline,mem+1,row,col-1);
	} else {
		return;
	}
}

void reset(VVcoord& Vline) {
	for(size_t i=0;i<Vline.size();i++) {
		for(size_t j=0;j<Vline[0].size();j++) {
			Vline[i][j].num=0;
		}
	}
}



	


int main(int argc, char* argv[]) {
	std::ifstream in(argv[2]);
	int grid_size=std::stoi(argv[1]);
	int max_t=std::stoi(argv[3]);
	std::string line;
	Vcoord vline(grid_size,coord({'.',0})); VVcoord Vline(grid_size,vline); 
	int count=0; bool path=1;
	while(std::getline(in,line) && count<max_t && path) {
		reset(Vline);
		count++;
		std::array<std::string,2> test=string_split<2>(',',line);
		Vline[std::stoi(test[1])][std::stoi(test[0])].c='#';
		recurse(Vline,1,0,0);
		if(Vline[grid_size-1][grid_size-1].num==0) {std::cout<<line<<std::endl;path=0;};
	}
	std::cout<<Vline[grid_size-1][grid_size-1].num-1<<std::endl;
}
