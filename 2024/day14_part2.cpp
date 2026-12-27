/*
 * Advent of Code 2024, day 14: Restroom Redoubt
 * https://adventofcode.com/2024/day/14
 *
 * Part 2.
 * Looks for the first second at which few robots lie outside a triangle, i.e. the
 * tree. Arguments: width, height, first and last second.
 *
 * Usage: ./day14_part2 input 101 103 0 10403
 */
#include <fstream>
#include <vector>
#include <array>
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <algorithm>

using arr = std::array<int,2>;
using arrc=std::array<char,11>;
using arr4 = std::array<int,4>;
arr operator+(arr a, arr b) {
	return arr {a[0]+b[0],a[1]+b[1]};
}
using str=std::string;

arr operator*(int c, arr b) {
	return arr{c*b[0],c*b[1]};
}

int mod(int a, int b) {
	return (a%b+b)%b;
}
arr operator%(arr a, arr b) {
	return arr{mod(a[0],b[0]),mod(a[1],b[1])};
}

arr4 extract(str& line) {
	arr4 back{0,0,0,0};
	arrc digs={'0','1','2','3','4','5','6','7','8','9','-'};
	auto sbe=digs.begin(); auto see=digs.end();
	long long k=0;
	for(long long i =0;i<static_cast<long long>(line.size());++i) {
		long long j=0;
		if(std::find(sbe,see,line[i])!=see) {
			++j;
			while(std::find(sbe,see,line[i+j])!=see) {++j;}
			back[k]=stoi(line.substr(i,j));
			++k;
		}
		i=i+j;
	}
	return back;
}

void prntarr(arr a) {
	std::cout<<a[0]<<" "<<a[1]<<std::endl;
}
void prntar4(arr4 a) {
	std::cout<<a[0]<<" "<<a[1]<<" "<<a[2]<<" "<<a[3]<<std::endl;
}

int quadrant(arr a,int rows, int cols) {
	int rh,Lh;
	a[0]<cols/2 ? rh=0 : rh =1;
	a[1]<rows/2 ? Lh=0 : Lh=1;

	if(!rh&&!Lh) return 0;
	if(rh&&!Lh) return 1;
	if(rh && Lh) return 2;
	if(!rh && Lh) return 3;
	return -1;
}



int main(int argc, char** argv) {

	std::fstream file(argv[1]);
	str line={};
	int count=0;
	int rows=std::stoi(argv[3]);
	int cols=std::stoi(argv[2]);
	arr lims={cols,rows};
	arr4 quad={0,0,0,0};
	std::vector<int> pic(cols*rows,0);
	std::vector<arr4> ipv{};
	while(std::getline(file,line)) {
		++count;
		arr4 coords = extract(line);
		ipv.push_back(coords);
//		std::cout<<ipv[count][0]<<ipv[count][1]<<std::endl;
//		std::cout<<coords[0]<<" "<<coords[1]<<" "<<coords[2]<<" "<<coords[3]<<std::endl;
//		arr x = {coords[0], coords[1]}; arr v={coords[2],coords[3]};
//		arr fpos= (x+std::stoi(argv[4])*v)%lims;
//		++pic[cols*fpos[1]+fpos[0]];
//		prntarr(fpos);	
//		int k = quadrant(fpos,rows,cols);
//		std::cout<<" in "<<k<<std::endl;
//		if(fpos[0]!=cols/2 && fpos[1]!=rows/2) {++count;++quad[k];}
	}
	int rcount=count;
	count=0;
	int tmin=std::stoi(argv[4]);
	int tmax=std::stoi(argv[5]);
	for(int l=tmin;l<tmax;++l) {
		for(int k=0;k<rcount;++k) {
			arr4 coords=ipv[k];
			arr x = {coords[0], coords[1]}; arr v={coords[2],coords[3]};
//			std::cout<<coords[0]<<" "<<coords[1]<<" "<<coords[2]<<" "<<coords[3]<<std::endl;
			arr fpos= (x+l*v)%lims;
			if(fpos[1]<std::abs(fpos[0]-cols/2)) {++count;}
//			prntarr(fpos);
		};
	if(count<rcount/10) {std::cout<<"\r Found minima at "<<l<<" with value "<<count<<std::endl; break;}
	count=0;
	}

	//prntar4(quad);
	//int prod=quad[0]*quad[1]*quad[2]*quad[3];
	//std::cout<<" active "<<count<<std::endl;
	//std::cout<<" safety "<<prod<<std::endl;
	

}
