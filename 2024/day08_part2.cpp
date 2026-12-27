/*
 * Advent of Code 2024, day 8: Resonant Collinearity
 * https://adventofcode.com/2024/day/8
 *
 * Part 2.
 * As part 1, stepping along the whole line through each pair.
 *
 * Usage: ./day08_part2 input
 */
#include <cstddef>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
#include <numeric>
using namespace std;
	

struct dist {
	int r;
	int c;
	dist(int r, int c) : r(r), c(c) {};
	dist operator+(dist y) {return dist(r+y.r,c+y.c);};
	dist operator-(dist y) {return dist(r-y.r,c-y.c);};
	dist operator*(int n) {return dist(r*n,c*n);};
	bool operator>(dist y) {return (r>y.r)||(c>y.c);};
	bool operator<(dist y) {return r<y.r || c<y.c;};
	bool operator<=(dist y) {return r<=y.r || c<=y.c;};
	bool operator==(dist y) {return r==y.r || c==y.c;};
	bool operator!=(dist y) {return r!=y.r || c!=y.c;};
	void reduce() {int tmp=gcd(r,c); r/=tmp; c/=tmp;};
};

struct anode{
	char x='#';
	int pot=0;
	dist loc;
	anode(int r, int c) : loc(r,c) {};
	anode(dist coord) : loc(coord) {};
	void stuti() {pot=1;};
};
struct dish {
	dist loc;
	char x;
	dish(int row, int col, char x) : loc(row,col), x(x) {};
};


int main(int argv, char** argc) {
	ifstream file(argc[1]);
	vector<string> raw{};
	string line;
	int count=0;
	int ll=0;
	while(getline(file,line)) {
		raw.push_back(line);
		cout<<line<<endl;
		ll=line.size();
		++count;
	}
	//filter antenna symbols
	string antennas{};
	for(auto y:raw) {
		for(auto x : y) {
			if(x!='.') {
				if(find(antennas.begin(),antennas.end(),x)==antennas.end() || antennas.size()==0) {
					antennas.push_back(x);
				}
			}
		};
	};
	cout<<antennas<<endl;
	//create relevant structs
	int ln = raw.size();
	vector<dish> ants{};
	for(int row=0; row<ln;++row) {
		for(int col=0; col<ll;++col) {
			if(raw[row][col]!='.') {
				ants.push_back(dish(row,col,raw[row][col]));
			}
		}
	};
//	for(auto x:ants) {raw[x.loc.r][x.loc.c]='D';};
//	for(auto x:ants) {raw[x.loc.r][x.loc.c]='D';};
//	for(auto x:raw) {cout<<x<<endl;};
	//Compute anti-node locations from every antenna pair.
//	cout<<"column number is "<<ln<<" and row number "<<ll<<endl;
	vector<anode> anodes{};
	dist origin(0,0);
	dist edge(ln-1,ll-1);
	for(auto a : ants) {
		for(auto b : ants) {
			if(a.x==b.x && a.loc!=b.loc) {
				dist diff = b.loc-a.loc;
				diff.reduce();
				cout<<diff.r<<" "<<diff.c<<" "<<endl;
				for(int i=0;;++i) {
					anode anp(a.loc+diff*i);
					if(anp.loc<origin || anp.loc>edge) {
						break;
					}
					else {
						anp.pot=1;
						anodes.push_back(anp);
					}
				}
				for(int i=0;;++i) {
					anode anp(a.loc-diff*i);
					if(anp.loc<origin || anp.loc>edge) {
						break;
					}
					else {
						anp.pot=1;
						anodes.push_back(anp);
					}
				}
			}
			}
		}
	// update strings and print
	int sum=0;
	for(auto x:anodes) {
		if(x.pot==1) {
			if(raw[x.loc.r][x.loc.c]!='#'){
				sum+=1;
			};
			raw[x.loc.r][x.loc.c]='#';
		}
	};
	for(auto x : raw) {
		cout<<x<<endl;
	};
	cout<<"Antinodenumber is "<<sum<<endl;
}
