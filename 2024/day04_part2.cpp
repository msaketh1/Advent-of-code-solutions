/*
 * Advent of Code 2024, day 4: Ceres Search
 * https://adventofcode.com/2024/day/4
 *
 * Part 2.
 * Spiders find MAS along the diagonals and leave a mark on the A; an X-MAS is
 * an A marked twice.
 *
 * Usage: ./day04_part2 input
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
	void ping() {
		std::cout<<"I am at "<<(curr->x)<<" at age "<<age<<" and I remember "<<mem<<std::endl;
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
	void sgj(int N) {
		switch(N) {
			case 1:
				ej();
				break;
			case 2:
				wj();
				break;
			case 3:
				nj();
				break;
			case 4:
				sj();
				break;
			case 5:
				nej();
				break;
			case 6: 
				nwj();
				break;
			case 7:
				sej();
				break;
			case 8:
				swj();
				break;
		}
	}
	void cj() {
		sgj(mem);
	}
	void oj() {
		switch(mem) {
			case 1:
				sgj(2);
				break;
			case 2:
				sgj(1);
				break;
			case 3:
				sgj(4);
				break;
			case 4: 
				sgj(3);
				break;
			case 5:
				sgj(8);
				break;
			case 6:
				sgj(7);
				break;
			case 7:
				sgj(6);
				break;
			case  8:
				sgj(5);
				break;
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
	void update() {++(curr->pattern);};
	//Constructors
	spider(webnd& x) : curr(&x){};
};
// guiding function to help spider spawn more spiders and discover pattern matches
// For unique words starting from first index,  but the info can be stored on the grid at any index using store.
template <int N>
int guide(spider& sm, const array<char,N>& pattern, int index = 0, int store = 0) {
	//sm.ping();
	if (sm.read()!=pattern[index]) {
		return 0;
	}
	if(sm.read()==pattern[N-1] && sm.age==N-1) {
		for(int count=0; count<N-store-1;++count){
			count==0  ? sm.oj() : sm.cj();
		}
		sm.update();
//		sm.ping();
		sm.rebirth();
		return 1;
	}
	if(sm.mem==0) {
		int sum=0;
		for(int i=1;i<=8;++i) {
			spider smc=sm;
			smc.sgj(i);
			sum+=guide<N>(smc,pattern,index+1, store);
		}
		return sum;
	} else {
		spider smc=sm;
		smc.cj();
		return guide<N>(smc,pattern,index+1,store);
	}
	return 0;
}
template <int N>
int diagonly(spider& sm, const array<char,N>& pattern, int index = 0, int store = 0) {
	//sm.ping();
	if (sm.read()!=pattern[index]) {
		return 0;
	}
	if(sm.read()==pattern[N-1] && sm.age==N-1) {
		for(int count=0; count<N-store-1;++count){
			count==0  ? sm.oj() : sm.cj();
		}
		sm.update();
//		sm.ping();
		sm.rebirth();
		return 1;
	}
	if(sm.mem==0) {
		int sum=0;
		for(int i=5;i<=8;++i) {
			spider smc=sm;
			smc.sgj(i);
			sum+=diagonly<N>(smc,pattern,index+1, store);
		}
		return sum;
	} else {
		spider smc=sm;
		smc.cj();
		return diagonly<N>(smc,pattern,index+1,store);
	}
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
//	std::cout<<"Test phase 2"<<std::endl;
//	return 0;
	const array<char,3> match={'M','A','S'};
	int count=0;
	int sum=0;
	for(auto y : web) {
		for(auto x:y) {
			spider sm(x);
			if(x.x == match[0]){
				count=diagonly<match.size()>(sm,match,0,1);
				sum+=count;
				if(count) {
					std::cout<<x.x;\
				} else std::cout<<".";
			} else std::cout<<".";
		}
		cout<<endl;
	}
	cout<<endl;
	int sum2=0;
	for(auto y : web) {
		for(auto x:y) {
//			if(x.pattern>=1) {cout<<x.x<<" ";};
			if(x.pattern>1) {
				sum2+=1;
				cout<<x.x<<" ";
			} else {
				cout<<". ";
			}
//			cout<<x.pattern<<" ";
		};
		cout<<endl;
	};
	cout<<"Found "<<sum<<" matches and diagonal crosses are "<<sum2<<endl;
	return 0;
}
