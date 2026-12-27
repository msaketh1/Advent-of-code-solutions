/*
 * Advent of Code 2024, day 15: Warehouse Woes
 * https://adventofcode.com/2024/day/15
 *
 * Part 2.
 * Recursive check and move for boxes two cells wide.
 *
 * Usage: ./day15_part2 input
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


void process(str& line) {
	if(!line.size()) return;
	str tmp(2*line.size(),'.');
	auto cr=tmp.begin();
	for(auto x : line) {
		if(x=='#') {*cr='#';++cr;*cr='#';++cr;}
		if(x=='O') {*cr='[';++cr;*cr=']';++cr;}
		if(x=='.') {*cr='.';++cr;*cr='.';++cr;}
		if(x=='@') {*cr='@';++cr;*cr='.';++cr;}
	}
	line=tmp;
}


bool moveable(vstr& grid,int i, int j, char c) {
	char& t=grid[i][j];
	if(t=='.') {
		return 1;
	}
	if(t=='#') {return 0;}
	else {
		if(c=='<') return moveable(grid,i,j-1,c);
		if(c=='>') return moveable(grid,i,j+1,c);

		if(c=='^') {
			bool b1=moveable(grid,i-1,j,c);
			bool b2=1;
			char up=grid[i-1][j];
			if(up==']') {
				b2=moveable(grid,i-1,j-1,c);
			} else if(up=='[') {
				b2=moveable(grid,i-1,j+1,c);
			}
			return b1&&b2;
		}
		if(c=='v') {
			bool b1=moveable(grid,i+1,j,c);
			bool b2=1;
			char dn=grid[i+1][j];
			if(dn==']') {
				b2=moveable(grid,i+1,j-1,c);
			} else if(dn=='[') {
				b2=moveable(grid,i+1,j+1,c);
			}
			return b1&&b2;
		}

	}
	cout<<"uncaught"<<endl;
	return 0;
}

void move(vstr& grid,int i, int j, char c,char dir) {
	char& t=grid[i][j];
	if(t=='.') {t=dir; return;}
	if(t=='#') {return;}
	else {
		char up=grid[i-1][j];
		char upl=grid[i-1][j-1];
		char upr=grid[i-1][j+1];
		char dn=grid[i+1][j];
		char dnr=grid[i+1][j+1];
		char dnl=grid[i+1][j-1];
		if(c=='<') {move(grid,i,j-1,c,t);}
		if(c=='>') {move(grid,i,j+1,c,t);}
		if(c=='^') {
			move(grid,i-1,j,c,t);
			if(up==']') {
				move(grid,i-1,j-1,c,'.');
			} else if(up=='[') {
				move(grid,i-1,j+1,c,'.');
			}
		}
		if(c=='v') {
			move(grid,i+1,j,c,t);
			if(dn==']' && dnl == '[') {
				move(grid,i+1,j-1,c,'.');
			} else if(dn=='[' && dnr==']') {
				move(grid,i+1,j+1,c,'.');
			}
		}
		t=dir;
		return;
	}
	cout<<"uncaught"<<endl;
	return;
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
		process(line);
		if(line.size()) cols=line.size();
		if(!line.size()) break;
		grid.push_back(line);if(auto it = find(line.begin(),line.end(),'@'); it!=line.end()) {robot[1]=it-line.begin();robot[0]=count;};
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
//	return 0;
	for(auto x: command) {
		bool ml=x=='<'; bool mr=x=='>'; bool mu=x=='^'; bool md=x=='v';
//		cout<<x<<" "<<ml<<mr<<mu<<md<<endl;
		int& rx=robot[0]; int& ry=robot[1];  
//		cout<<"robot at ("<<robot[0]<<" "<<robot[1]<<")"<<endl;
		if(ml) {if(moveable(grid,rx,ry,x)) {move(grid,rx,ry,x,'.'); --ry;}}
		if(mr) {if(moveable(grid,rx,ry,x)) {move(grid,rx,ry,x,'.'); ++ry;}}
		if(mu) {if(moveable(grid,rx,ry,x)) {move(grid,rx,ry,x,'.'); --rx;}}
		if(md) {if(moveable(grid,rx,ry,x)) {move(grid,rx,ry,x,'.'); ++rx;}}
//		cout<<"robot at ("<<robot[0]<<" "<<robot[1]<<")"<<endl;
//		for(auto x: grid) {
//			cout<<x<<endl;
//		};
	};
	cout<<"robot at ("<<robot[0]<<" "<<robot[1]<<")"<<endl;
	for(auto x: grid) {
		cout<<x<<endl;
	};

	//GPS
	int sum=0;
	for(int i =0;i<rows;++i) {
		for(int j=0; j<cols;++j) {
			if(grid[i][j]=='[') sum+=100*i+j;
		}
	}
	cout<<sum<<endl;
}
