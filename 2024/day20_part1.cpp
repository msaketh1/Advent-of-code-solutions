/*
 * Advent of Code 2024, day 20: Race Condition
 * https://adventofcode.com/2024/day/20
 *
 * Part 1.
 * Removes each wall in turn and repeats a recursive flood fill of the track.
 *
 * Usage: ./day20_part1 input 100
 */
#include <iostream>
#include "string_op.hpp"
#include <fstream>

struct coord {
	char c;
	int num;
	size_t row;
	size_t col;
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
	std::ifstream in(argv[1]);
	std::string line;
	VVcoord grid;
	coord start; coord end;
	size_t str; size_t stc;
	size_t enr; size_t enc;
	size_t count=0;
	Vcoord walls;
	while(std::getline(in,line)) {
		Vcoord row;
		for(auto x=line.cbegin();x<line.cend();x++) {
			size_t rw=count; size_t cl=x-line.cbegin();
			coord point({*x,0,rw,cl});
			row.emplace_back(point);
			if(*x=='S') {
				start=point;
			};
			if(*x=='E') {
				end=point;
			};
			if(*x=='#') {
				walls.emplace_back(point);
			}
		}
		grid.emplace_back(row);
		count++;
	}
	size_t rows=grid.size();
	size_t cols=grid[0].size();
	recurse(grid,0,start.row,start.col);
	size_t raw=grid[end.row][end.col].num;
	reset(grid);
	size_t save_count=0;
	for(auto &x : walls) {
		if(x.col!=cols-1 && x.col!=0 && x.row!=rows-1 && x.row !=0) {
			grid[x.row][x.col].c='.';
		}
		recurse(grid,0,start.row,start.col);
		size_t mraw=grid[end.row][end.col].num;
		if(raw>mraw) {
			if(raw-mraw>=std::stoul(argv[2])) {
				save_count++;
			}
		};
		grid[x.row][x.col].c='#';
		reset(grid);
	}
	std::cout<<save_count<<std::endl;
}
