/*
 * Advent of Code 2024, day 10: Hoof It
 * https://adventofcode.com/2024/day/10
 *
 * Part 1.
 * Recursive spiders climb from 0 to 9; each trailhead marks the peaks it reached.
 *
 * Usage: ./day10_part1 input
 */
#include <cstddef>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <array>
using namespace std;

struct webnd {
	char x = '\0';
	webnd* e=nullptr;
	webnd* w=nullptr;
	webnd* n=nullptr;
	webnd* s=nullptr;
	webnd* ne=nullptr;
	webnd* nw=nullptr;
	webnd* se=nullptr;
	webnd* sw=nullptr;
	int pattern=0;
	//Constructors
	webnd(char c) {
		x=c;
	}
	webnd() = default;
};
//Stitch 1d strings into webstrands
vector<webnd> stitchH(string& s) {
	vector<webnd> result(s.size());
	auto obe = result.begin();
	auto ibe = s.begin();
	auto iep=s.end();
	std::transform(ibe,iep,obe,[](auto &x){return webnd(x);});
	auto crs = ibe;
	auto cres = obe;
	for(;crs!=iep;crs++,cres++) {
		if(crs!=ibe) cres->w=&*cres-1;
		if(crs!=iep-1) cres->e=&*cres+1;
	};
	return result;
}
//Stich webstrands into web inplace
void stitch2(vector<webnd>& stu, vector<webnd>& std) {
	if(stu.size()!=std.size()) return;
	if(stu.size()<2) return;
	auto cru=stu.begin();
	auto crd=std.begin();
	auto epu=stu.end();
	for(;cru<epu;++cru,++crd) {
		cru->s=&*crd;
		crd->n=&*cru;
		if(crd->w!=nullptr) {cru->sw=crd->w; crd->w->ne = &*cru;};
		if(crd->e!=nullptr) {cru->se=crd->e; crd->e->nw = &*cru;};
	}
}


void stitchV(vector<vector<webnd>>& web) {
	if(web.size()<=1) return;
	auto Be = web.begin();
	auto Ep =web.end();
	auto Cr = Be;
	for(;Cr<Ep-1;++Cr) {
		stitch2(*Cr,*(Cr+1));
	}
}
//visualize web
void rprintr(webnd& node) {
	std::cout<<node.x<<" ";
	if(node.e!=nullptr) rprintr(*(node.e));
}
void rprintc(webnd& node) {
	std::cout<<node.x<<" ";
	if(node.s!=nullptr) rprintc(*(node.s));
}
//a spider that traverses the web
struct spider {
	webnd* curr = nullptr;
	int age=0;
	int mem=0; //memory of travel, 1,2,3,4,5,6,7,8 for e,w,n,s,ne,nw,se,sw, 0 for newborn.
	int gen=0;
	void ping() {
		std::cout<<"I am at "<<(curr->x)<<" at age "<<age<<std::endl;
	}
	void ej() {
		if(curr->e!=nullptr) {
			curr=curr->e;
			++age;
			mem=1;
		}
	}
	void wj() {
		if(curr->w!=nullptr) {
			curr=curr->w;
			++age;
			mem=2;
		}
	}
	void nj() {
		if(curr->n!=nullptr) {
			curr=curr->n;
			++age;
			mem=3;
		}
	}
	void sj() {
		if(curr->s!=nullptr) {
			curr=curr->s;
			++age;
			mem=4;
		}
	}
	void nej() {
		if(curr->ne!=nullptr) {
			curr=curr->ne;
			++age;
			mem=5;
		}
	}
	void nwj() {
		if(curr->nw!=nullptr) {
			curr=curr->nw;
			++age;
			mem=6;
		}
	}
	void sej() {
		if(curr->se!=nullptr) {
			curr=curr->se;
			++age;
			mem=7;
		}
	}
	void swj() {
		if(curr->sw!=nullptr) {
			curr=curr->sw;
			++age;
			mem=8;
		}
	}
	void respawn(webnd& loc) {
		curr=&loc;
		age=0;
		mem=0;
	}
	void rebirth() {
		age=0;
		mem=0;
	}
	//data at location
	char read() { return (curr->x);};
	int  check() {return curr->pattern;};
	void mark() {curr->pattern=gen;};
	//Constructors
	spider(webnd& x, int gen) : curr(&x), gen(gen) {};
};
// guiding function to help spider spawn more spiders and discover pattern matches
template<int N>
int guide(spider& sm, const array<char,N>& pattern, int index) {
	if (sm.read()!=pattern[index]) {
		return 0;
	}
	if(sm.read()==pattern[N-1] && sm.age==N-1 && sm.check()!=sm.gen) {
		sm.mark();
		return 1;
	}
	
		spider sm1=sm;
		spider sm2=sm;
		spider sm3=sm;
		spider sm4=sm;
	//	spider sm5=sm;
	//	spider sm6=sm;
	//	spider sm7=sm;
	//	spider sm8=sm;
		sm1.ej();
		sm2.wj();
		sm3.nj();
		sm4.sj();
	//	sm5.nej();
	//	sm6.nwj();
	//	sm7.sej();
	//	sm8.swj();
		return guide<N>(sm1,pattern,index+1)+guide<N>(sm2,pattern,index+1)+guide<N>(sm3,pattern,index+1)+guide<N>(sm4,pattern,index+1);
		return 0;
}
int main(int argv, char** argc) {
	ifstream file(argc[1]);
	vector<vector<webnd>> web{};
	string line;
	while(getline(file,line)){
		std::cout<<line<<std::endl;
		web.push_back(stitchH(line));
//		std::cout<<"stitched into web row startingg with \n"<<(web[i][0].x)<<std::endl;
	};
	int row=0;
	int col=5;
	std::cout<<"spider at "<<row <<"," <<col<<" where char is "<<(web[row][col].x)<<std::endl;
	stitchV(web);
	const array<char,10> match={'0','1','2','3','4','5','6','7','8','9'};
	int count=0;
	int sum=0;
	int gen=0;
	for(auto y : web) {
		for(auto x:y) {
			if(x.x == match[0]){
				++gen;
				spider sm(x,gen);
				count=guide<10>(sm,match,0);
				sum+=count;
				if(count) {
					std::cout<<count;\
				} else std::cout<<".";
			} else std::cout<<".";
		}
		cout<<endl;
	}
	cout<<"Found "<<sum<<" matches"<<endl;
	return 0;
}
