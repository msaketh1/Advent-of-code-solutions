/*
 * Advent of Code 2024, day 19: Linen Layout
 * https://adventofcode.com/2024/day/19
 *
 * Parts 1 and 2.
 * Removes towels from the front of each design and merges identical remainders,
 * adding up the number of ways to reach them. Prints the answers in the last two
 * lines.
 *
 * Usage: ./day19 input
 */
#include <array>
#include <iostream>
#include "string_op.hpp"
#include <fstream>

bool contains_substring( std::string::const_iterator& it,const std::string& s,const std::string& ss) {
	auto tmp=it;
	if(it>=s.cend()) {return 0;}
	if(s.cend()-it<static_cast<int>(ss.size())) {return 0;}
	auto cr=ss.cbegin();
	while(*it==*cr && cr!=ss.cend()) {
		it++; cr++;
	}
	if(cr==ss.cend()) {return 1;} else {it=tmp;return 0;};
}

void if_ways(std::string::const_iterator it, const std::string& s,const std::vector<std::string>& basis, bool& check, std::vector<bool>& marks) {
	if(it==s.cend()) {check=1;return;}
	if(check==1) {return;}
	auto tmp=it;
	for(const auto& x : basis) {
		if(check==1){break;}
		it=tmp;
		if(contains_substring(it,s,x)) {
				if(marks[(it-s.cbegin())-1]==0) {
					marks[(it-s.cbegin())-1]=1;
					if_ways(it,s,basis,check,marks);
				} else {
					continue;
				}
		}
	}
	return;
}

struct nsubstr {
	size_t num;
	std::string::const_iterator be;
	std::string& s;
	void show() const {
		std::cout<<std::string(be,s.cend())<<num;
	}
};

using Vns=std::vector<nsubstr>;

nsubstr proc(nsubstr in,const std::string base) {
	contains_substring(in.be,in.s,base);
	return in;
}

bool srch(const std::string::const_iterator it, const Vns& ret) {
	for(const auto& x : ret ){
		if(it==x.be) {
			return 1;
		}
	}
	return 0;
}
bool srch2(nsubstr nit, Vns& ret, bool toggle=1) {
	auto it=nit.be;
	for(auto& x : ret ){
		if(it==x.be) {
			if(toggle!=0) {x.num+=nit.num;};
			return 1;
		}
	}
	return 0;
}
Vns processor(Vns input,const std::vector<std::string>& basis) {
	Vns ret;
	for(auto & x : input) {
		auto tmp=x.be;
		for(auto& y:basis) {
			nsubstr pret=proc(x,y);
			if(pret.be==tmp && pret.be!=pret.s.cend()) {continue;}
			if(srch(pret.be,ret)) {continue;}
			ret.emplace_back(pret);
		}
	}
return ret;
}

Vns processor2(Vns input,const std::vector<std::string>& basis) {
	Vns ret;
	for(auto & x : input) {
		if(srch2(x,ret)) {continue;};
		auto tmp=x.be;
		for(auto& y:basis) {
			nsubstr pret=proc(x,y);
			if(pret.be==tmp && pret.be!=pret.s.cend()) {continue;}
			if(tmp==x.s.cend()) {
				if(srch(pret.be,ret)) {continue;};
			} else {
				if(srch2(pret,ret)) {continue;};
			}
			ret.emplace_back(pret);
		}
	}
	return ret;
}



void print(const Vns& input) {
	for(auto x=input.cbegin(); x<input.cend();x++) {
		x->show();
		if(x<input.cend()-1) {std::cout<<" ";};
	}
	std::cout<<std::endl;
}
		
Vns processor(Vns input,const std::vector<std::string>& basis,int n) {
	for(int i=0;i<n;i++) {
		input=processor(input,basis);
//		print(input);
	}
	return input;
}

		
bool checker(Vns input,const std::vector<std::string>& basis,size_t nmax=1000) {
	size_t i=0;
	while(i<nmax && (input.size()>=1)) {
		if(input.size()==1) {
			if(input[0].be==input[0].s.cend()) {
//				std::cout<<i<<std::endl;
				return 1;
			}
		}
		input=processor2(input,basis);
		print(input);
		i++;
	}
	if(input.size()>1) {std::cerr<<"nmax too small!"<<std::endl;};
	return 0;
}
size_t counter(Vns input,const std::vector<std::string>& basis,size_t nmax=1000) {
	size_t i=0;
	while(i<nmax && (input.size()>=1)) {
		if(input.size()==1) {
			if(input[0].be==input[0].s.cend()) {return input[0].num;}
		}
		input=processor2(input,basis);
		i++;
	}
	if(input.size()>1) {std::cerr<<"nmax too small!"<<std::endl;};
	return 0;
}




int main(int argc, char* argv[]) {
	std::ifstream in(argv[1]); std::string line;
//	size_t which=std::stoul(argv[2]);
	std::getline(in,line);
	std::vector<std::string> basis=string_split_strip(',',' ',line);
//	if(which>=ret.size()) {return 1;}
	std::getline(in,line); //skip empty line;
	for(auto it=basis.cbegin();it<basis.cend();it++) {
		std::cout<<*it<<" ";
	}
	std::cout<<std::endl;
	size_t sum2=0;
	size_t sum=0;
	while(std::getline(in,line)) {
		std::cout<<line<<std::endl;
		nsubstr strt({1,line.cbegin(),line});
		Vns start({strt});
		size_t count=counter(start,basis);
		bool test=(count!=0);
		std::cout<<"count is "<<std::endl;
		std::cout<<count<<std::endl;
		sum+=count;
		sum2+=test;
		}
	std::cout<<sum2<<std::endl;
	std::cout<<sum<<std::endl;

}
