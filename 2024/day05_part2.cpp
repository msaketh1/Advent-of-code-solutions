/*
 * Advent of Code 2024, day 5: Print Queue
 * https://adventofcode.com/2024/day/5
 *
 * Part 2.
 * Builds the correct order of each update directly from the rules that apply to it.
 *
 * Usage: ./day05_part2 input
 */
#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <algorithm>
#include <vector>
struct order {
	int s;
	int l;
	bool need=0;
	order(int s,int l) : s(s), l(l) {};
};
using namespace std;



vector<order> filter(vector<order>& rules) {
	vector<order> result{};
	for(auto &x: rules) {
		if(x.need==1) {
			result.push_back(x);
			x.need=0;
		}
	};
	return result;
}
//Parsing C++ string with integers separated by commas
vector<int> split(string s,char delim=',') {
	auto ibe=s.begin();
	auto iep=s.end();
	auto cr= ibe;
	auto result = vector<int>{};
	while(cr<iep) {
		auto mark = find(cr,iep,delim);
		result.push_back(stoi(string(cr,mark)));
		mark!=iep ? cr=mark +1  : cr = mark;
	}
	return result;
}
//Recursive search to count number of matches
int recsrch(int n, const vector<int>::iterator& be, const vector<int>::iterator& ee) {
	int N = ee-be;
	if(N==0) {return 0;}
	if(N==1) {if(*be==n) {return 1;} else{return 0;}}
	int n1=N/2;
	return recsrch(n,be,be+n1)||recsrch(n,be+n1,ee);
}	
int recsrchO(int n, const vector<order>::iterator& be, const vector<order>::iterator& ee, vector<int>& aux, int col=1) {
	int N = ee-be;
//	cout<<"length is "<<N<<endl;
	if(N==0) {return 0;}
	if(N==1) {
		if(col==1){
			if(be->l==n && !recsrch(be->s,aux.begin(),aux.end())) {
				return 1;
			} else{
				return 0;
			}
		} else {
			if(be->s==n && !recsrch(be->l,aux.begin(),aux.end())) {
				return 1;
			} else{
				return 0;
			}
		}
	}
	int n1=N/2;
	return recsrchO(n,be,be+n1,aux,col)||recsrchO(n,be+n1,ee,aux,col);
}	


int main(int argc, char** argv) {
	fstream file(argv[1]);
	string line;
	int count=0;
	vector<order> rules{};
	vector<vector<int>> lists{};
	while(getline(file,line)){
		if(line.size()==0) {break;};
		auto mark = find(line.begin(),line.end(),'|');
		int ss = stoi(string(line.begin(),mark));
		int ll= stoi(string(mark+1,line.end()));
		rules.push_back(order(ss,ll));
		++count;
	}
//	file.close();
//	fstream file2("input5.txt");
	while(getline(file,line)) {
		lists.push_back(split(line));
	};
	int sum=0;
	for(int row=0; row<static_cast<int>(lists.size()); ++row) {
		for(auto &x : rules) {
			recsrch(x.s, lists[row].begin(), lists[row].end())&&recsrch(x.l, lists[row].begin(), lists[row].end()) ? x.need=1 : x.need=0;
		}
		vector<order> ssr = filter(rules);
		
		//Analysis, creating sorted vector from ordering rules
		vector<int> sorted{};
		//find largest element
		auto ibe = ssr.begin();
		auto iep = ssr.end();
		int largest=0;
		for(auto &x : ssr) {
			if(recsrchO(x.l,ibe,iep,sorted,0)==0) {largest=x.l; break;}
		}
		//iterate and sort using iterators like a maniac
		auto obe=sorted.begin();
		auto oep=obe;
	//	cout<<iep-ibe<<endl;;
	//	int i=0;
		auto cr=ibe;
		for(;cr<iep;) {
	//		cout<<" "<<i<<" "<<endl;
			if(recsrch(cr->s,obe,oep)==0) {
	//			cout<<" Did not locate "<<cr->s<<"in vector"<<endl;
				if(recsrchO(cr->s, ibe, iep,sorted,1)!=0) {
					++cr;
	//				cout<<"Found paired up with a member in vector only"<<endl;
				} else {
	//				cout<<"\n"<<(cr->s)<<" added to vector"<<endl;
					sorted.push_back(cr->s);
					oep=sorted.end();
					obe=sorted.begin();
	//				cout<<oep-obe;
					cr=ibe;
				}
			} else {
	//			cout<<"\n Now only me getting triggered"<<endl;
				++cr;
			}
	//		cout<<" one round "<<endl;
		}
		//Now to pop on the largest element to the vector.
		sorted.push_back(largest);
		//Printing sorted vector.
		//We also need to compare with original input; -_-
		int N=static_cast<int>(sorted.size());
		int ps=0;
		for(int chk=0; chk<N;chk++) {
			if(lists[row][chk]!=sorted[chk]) {
				ps=0;
				break;
			}
			if(chk==N-1) {
				ps = 1;
			}
		};
		int mid=sorted.size()/2;
		ps==0 ? sum+=sorted[mid] : sum+=0;
		for (auto x : sorted) {
			cout<<x<<" ";
		};
		cout<<endl<<"Did we have to sort the vector ? "<<ps<<endl;
	}
	cout<<endl<<"Sum of middle elements of sorted ones is "<<sum<<endl;
}
