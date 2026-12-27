/*
 * Advent of Code 2024, day 13: Claw Contraption
 * https://adventofcode.com/2024/day/13
 *
 * Parts 1 and 2.
 * Solves each machine as a 2x2 linear system in integers (part 2 by default).
 *
 * Usage: ./day13 input [part]
 */
#include <array>
#include <vector>
#include <iostream>
#include <fstream>
#include <algorithm>	
#include <limits>

using namespace std;

array<long long,2> operator+(std::array<long long,2> a, array<long long,2> b) {
	return array<long long,2>{a[0]+b[0],a[1]+b[1]};
}
array<long long,2> operator*(std::array<long long,2> a, array<long long,2> b) {
	return array<long long,2>{a[0]*b[0],a[1]*b[1]};
}
array<long long,2> operator*(long long a, array<long long,2> b) {
	return array<long long,2>{a*b[0],a*b[1]};
}


struct dir{
	array<long long,2> c;
	long long times=0;
	dir(array<long long,2> c) :c(c) {};
};




//text parser
array<long long,2> extract(string line) {
	array<long long,2> back{0,0};
	array<char,10> digs={'0','1','2','3','4','5','6','7','8','9'};
	auto sbe=digs.begin(); auto see=digs.end();
	long long k=0;
	for(long long i =0;i<static_cast<long long>(line.size());++i) {
		long long j=0;
		if(find(sbe,see,line[i])!=see) {
			++j;
			while(find(sbe,see,line[i+j])!=see) {++j;}
			back[k]=stoi(line.substr(i,j));
			++k;
		}
		i=i+j;
	}
	return back;
}

array<long long,2> solve(array<array<long long,2>,3> eqns) {
	array<long long,2> A =eqns[0];
	array<long long,2> B =eqns[1];
	array<long long,2> C =eqns[2];
		
	long long comb1=C[0]*B[1]-C[1]*B[0];
	long long comb2=C[0]*A[1]-C[1]*A[0];
	long long comb3=A[1]*B[0]-A[0]*B[1];
	if(comb3==0) return array<long long,2>{-1,-1};
	array<long long,2> res{0,0};
	if(comb1%comb3==0) {res[0]=-comb1/comb3;if(res[0]>100){res[0]=-1;}} else{res[0]=-1;};
	if(comb2%comb3==0) {res[1]=comb2/comb3;if(res[1]>100){res[1]=-1;}} else{res[1]=-1;};

	return res;
}
array<long long,2> solveR(array<array<long long,2>,3> eqns) {
	array<long long,2> A =eqns[0];
	array<long long,2> B =eqns[1];
	array<long long,2> C =eqns[2];
		
	long long comb1=C[0]*B[1]-C[1]*B[0];
	long long comb2=C[0]*A[1]-C[1]*A[0];
	long long comb3=A[1]*B[0]-A[0]*B[1];
	if(comb3==0) return array<long long,2>{-1,-1};
	array<long long,2> res{0,0};
	if(comb1%comb3==0) {res[0]=-comb1/comb3;} else{res[0]=-1;};
	if(comb2%comb3==0) {res[1]=comb2/comb3;} else{res[1]=-1;};

	return res;
}

int main(int argc, char** argv) {
	fstream file(argv[1]);
	string line;
	array<array<long long,2>,3> set;

	long long sft=(argc>2 && string(argv[2])=="1") ? 0 : 10000000000000;

	string test={"Button A: X+94, Y+34"};
	
	array<long long,2> trl = extract(test);
	cout<<trl[0]<<" "<<trl[1]<<endl;
	long long sum=0;
//	return 0;
	long long i=0;
	while(getline(file,line)) {
		cout<<line<<endl;
		if(line.size()!=0) {
			set[i]=extract(line);
			if(i==2) {set[i][0]+=sft;set[i][1]+=sft;}
			cout<<set[i][0]<<" "<<set[i][1]<<endl;
			++i;
			if(i>2) {
				array<long long,2> sol = solveR(set);
				cout<<sol[0]<<" "<<sol[1]<<endl;
				if(sol[0]!=-1 && sol[1]!=-1) sum=sum+sol[0]*3+sol[1]*1;
				i=0;
				continue;
			}
		}
//		break;

	}
	cout<<"total key strokes ="<<sum<<endl;
	std::cout << std::numeric_limits<long long>::max() << "\n";

	
}
