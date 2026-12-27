/*
 * Advent of Code 2024, day 9: Disk Fragmenter
 * https://adventofcode.com/2024/day/9
 *
 * Part 1.
 * Expands the disk map and moves single blocks.
 *
 * Usage: ./day09_part1 input
 */
#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;

string operator*(long long n,string s) {
	string res{};
	for(long long i=0;i<n;++i) {
		res+=s;
	}
	return res;
}

vector<long long> pushback_n(vector<long long>& v, long long n, long long val) {
	for(long long i=0;i<n;++i) {
		v.push_back(val);
	};
	return v;
}
void printvec(vector<long long>& v) {
	for(auto x : v) {x==-1 ? cout<<". " : cout<<x<<" ";}
}
//checksum
long long csum(vector<long long>& v) {
	long long sum=0;
	long long vlen=v.size();
	for(long long i=0;i<vlen;++i) {
		if(v[i]!=-1) {sum+=v[i]*i;}
	}
	return sum;
}
int main(int argc,char** argv) {
	fstream file(argv[1]);
	string line;
	getline(file,line);
//	cout<<line<<endl;
	long long N=line.size();
	vector<long long> files;
	string fc(1,'.');
	for(long long i=0;i<N;++i) {
		long long n=line[i]-'0';
		if(i%2==0) {
			pushback_n(files,n,i/2);
		} else {
			pushback_n(files,n,-1);
		}
	}

//	printvec(files);
//	cout<<endl;
	//Literal
	vector<long long> s = files;
	long long len=files.size();
	long long i =len-1;
	long long j=0;
	while(i>=0 && i<len) {
		long long swap=0;
		if(s[i]==-1) {
			--i;
		} else {
			for(j=0; j<i ; ++j) {
				if(s[j]==-1) { 
					break;
				}
			}
			if(j<i) {
				swap=s[i];
				s[j]=swap;
				s[i]=-1;
//				prlong longvec(s);
//				cout<<endl;
			} else {
				break;
			}
		}
	}
//	printvec(s);
	cout<<endl<<"checksum = "<<csum(s)<<endl;
}
