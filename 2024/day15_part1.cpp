/*
 * Advent of Code 2024, day 15: Warehouse Woes
 * https://adventofcode.com/2024/day/15
 *
 * Part 1.
 * Recursive check whether a row of boxes can move.
 *
 * Usage: ./day15_part1 input
 */
#include <fstream>
#include <string>
#include <vector>
#include <format>
#include <iostream>
#include <algorithm>
#include <array>

using str = std::string;
using vstr= std::vector<str>;
using std::cout; using std::endl;
using arr =std::array<int,2>;
using std::format;


bool moveable(vstr& grid,int i, int j, char c) {
	char& t=grid[i][j];
	if(t=='.') {t='O';return 1;}
	if(t=='#') {return 0;}
	else {
		if(c=='<') return moveable(grid,i,j-1,c);
		if(c=='^') return moveable(grid,i-1,j,c);
		if(c=='>') return moveable(grid,i,j+1,c);
		if(c=='v') return moveable(grid,i+1,j,c);
	}
	cout<<"uncaught"<<endl;
	return 0;
}

int main(int argc,char** argv) {
	std::fstream file(argv[1]);
	str line;
	vstr grid{};
	str command{};
	int count=0;
	arr robot{0,0};
	int cols;
	while(std::getline(file,line)) {
		if(line.size()) cols=line.size();
		if(!line.size()) break;
		grid.push_back(line);if(auto it = find(line.begin(),line.end(),'@'); it!=line.end()) {robot[0]=it-line.begin();robot[1]=count;};
		++count;
	}
	int rows=count;
	while(std::getline(file,line)) {
		command+=line;
	}

	for(auto x: grid) {
		cout<<x<<endl;
	}
	cout<<"robot at ("<<robot[0]<<" "<<robot[1]<<")"<<endl;
	cout<<command<<endl;

	for(auto x: command) {
		bool ml=x=='<'; bool mr=x=='>'; bool mu=x=='^'; bool md=x=='v';
//		cout<<x<<" "<<ml<<mr<<mu<<md<<endl;
		int& rx=robot[0]; int& ry=robot[1]; char &rpos=grid[rx][ry];
		if(ml)  if(moveable(grid,rx,ry-1,x)) {rpos='.'; grid[rx][ry-1]='@'; --ry;}
		if(mr)	if(moveable(grid,rx,ry+1,x)) {rpos='.'; grid[rx][ry+1] ='@';++ry;}
		if(mu)	if(moveable(grid,rx-1,ry,x)) {rpos='.'; grid[rx-1][ry]='@';--rx;}
		if(md)	if(moveable(grid,rx+1,ry,x)) {rpos='.'; grid[rx+1][ry]='@';++rx;}
	}
	cout<<"robot at ("<<robot[0]<<" "<<robot[1]<<")"<<endl;
	for(auto x: grid) {
		cout<<x<<endl;
	}

	//GPS
	int sum=0;
	for(int i =0;i<rows;++i) {
		for(int j=0; j<cols;++j) {
			if(grid[i][j]=='O') sum+=100*i+j;
		}
	}
	cout<<sum<<endl;
}
