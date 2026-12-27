/*
 * Advent of Code 2024, day 7: Bridge Repair
 * https://adventofcode.com/2024/day/7
 *
 * Part 2.
 * Generates every value reachable with +, * and concatenation.
 *
 * Usage: ./day07_part2 input
 */
#include <vector>
#include <fstream>
#include <string>
#include <algorithm>
#include <iostream>
using namespace std;


//Parsing C++ string with long longegers separated by commas

string delfsp(string s) {
	auto ibe=s.begin(); auto iep=s.end();
	for(auto cr=ibe;cr<iep;++cr) {
		if(*cr!=' ') {return string(cr,iep);}
	}
	return s;
}

vector<long long> split(string s,char delim=' ') {
	auto ibe=s.begin();
	auto iep=s.end();
	auto cr= ibe;
	auto result = vector<long long>{};
	while(cr<iep) {
		auto mark = find(cr,iep,delim);
		result.push_back(stoll(string(cr,mark)));
		mark!=iep ? cr=mark +1  : cr = mark;
	}
	return result;
}

//Recursive search
long long recsrch(long long n, const vector<long long>::iterator& be, const vector<long long>::iterator& ee) {
	long long N = ee-be;
	if(N==0) {return 0;}
	if(N==1) {if(*be==n) {return 1;} else{return 0;}}
	long long n1=N/2;
	return recsrch(n,be,be+n1)||recsrch(n,be+n1,ee);
}	

	
long long concatenate(long long a, long long b) {
	return stoll(to_string(a)+to_string(b));
}


int main(int argc, char** argv) {
	
	vector<long long> pres{};
	vector<vector<long long>> params{};
	long long counter=0;
	string filename=argv[1];
	fstream file(filename);
	string line;
	while(getline(file,line)) {
		auto cibe=line.begin(); auto ciep=line.end();
		auto mark=find(cibe,ciep,':');
		cout<<endl<<line<<endl;
		pres.push_back(stoll(string(cibe,mark)));
		params.push_back(split(delfsp(string(mark+1,ciep))));
		++counter;
	};
	long long sum=0;
	long long eqns=params.size();
	for(long long row=0; row<eqns;++row) {
		vector<long long>& v=params[row];
//		for(auto x : v) {cout<<x<<" ";};
		vector<long long> results{};
		vector<long long> tmp{};
		for(size_t i=0; i<v.size() ;++i) {
			for(size_t j=0;j<tmp.size();++j) {
				results.push_back(tmp[j]+v[i]);
				results.push_back(tmp[j]*v[i]);
				results.push_back(concatenate(tmp[j],v[i]));
			}
			if(i==0) {results.push_back(v[0]);}
			tmp=results;
			if(i!=v.size()-1) {results.resize(0);}
		}
//		cout<<"there are "<<results.size()<<" possibiliies"<<endl;
//		for(auto x : results) {cout<<x<<" ";};
//		cout<<endl;
		long long sr=recsrch(pres[row],results.begin(),results.end());
//		cout<<"Match found ? "<<sr<<endl;
		if(sr!=0) {sum+=pres[row];};
	}
	cout<<"calibration result is "<<sum<<endl;
		
}
