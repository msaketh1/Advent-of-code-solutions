/*
 * Advent of Code 2024, day 12: Garden Groups
 * https://adventofcode.com/2024/day/12
 *
 * Part 1.
 * Recursive flood fill that counts area and perimeter.
 *
 * Usage: ./day12_part1 input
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
	int boundary=0;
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
	int hitwall=0;
	void sqoj() {
		if(mem==1) {
			wj();
		} else if(mem==2) {
			ej();
		} else if(mem==3) {
			sj();
		} else if(mem==4) {
			nj();
		}
	}
	void ping() {
		std::cout<<"I am at "<<(curr->x)<<" at age "<<age<<std::endl;
	}
	void ej() {
		if(curr->e!=nullptr) {
			curr=curr->e;
			++age;
			mem=1;
		}
		else {++hitwall;}
	}
	void wj() {
		if(curr->w!=nullptr) {
			curr=curr->w;
			++age;
			mem=2;
		}
		else {++hitwall;}
	}
	void nj() {
		if(curr->n!=nullptr) {
			curr=curr->n;
			++age;
			mem=3;
		}
		else {++hitwall;}
	}
	void sj() {
		if(curr->s!=nullptr) {
			curr=curr->s;
			++age;
			mem=4;
		}
		else {++hitwall;}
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
	int bcheck() {return curr->boundary;};
	void mark() {curr->pattern=gen;};
	void bmark() {++curr->boundary;};
	//Constructors
	spider(webnd& x, int gen) : curr(&x), gen(gen) {};
};
// guiding function to help spider spawn more spiders and discover pattern matches
int guide(spider& sm, const string pattern, int index) {
	if (sm.read()!=pattern[index]) {
		return 0;
	}
	if(sm.read()==pattern[index] && sm.check()!=sm.gen) {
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
	return guide(sm1,pattern,index)+guide(sm2,pattern,index)+guide(sm3,pattern,index)+guide(sm4,pattern,index);
		return 0;
}
int guideP(spider& sm, const string pattern, int index,int& area, int& boundary) {
//		cout<<"function head of "<<sm.gen<<endl;
	if (sm.read()!=pattern[index] || sm.hitwall==1) {
		sm.bmark();
		++boundary;
		return 0;
	}
	if(sm.read()==pattern[index] && sm.check()!=sm.gen) {
		sm.mark();
		++area;
		
//		cout<<"four more"<<endl;
	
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
	return guideP(sm1,pattern,index,area,boundary)+guideP(sm2,pattern,index,area,boundary)+guideP(sm3,pattern,index,area,boundary)+guideP(sm4,pattern,index,area,boundary);
	}
		return 0;
}
//
void clearB(vector<vector<webnd>>& web) {
	for(auto& y:web) {
		for (auto &x:y) {
		//	x.pattern=0;
			x.boundary=0;
		}
	}
}
void clearA(vector<vector<webnd>>& web) {
	for(auto& y:web) {
		for (auto &x:y) {
		//	x.pattern=0;
			x.pattern=0;
		}
	}
}


void printB(vector<vector<webnd>>& web) {
	for(auto &y:web) {
		for (auto &x:y) {
		//	x.pattern=0;
			if(x.boundary!=0) {cout<<"X";} else{cout<<".";}
		}
		cout<<endl;
	}
		cout<<endl;
}
void printA(vector<vector<webnd>>& web,int gen) {
	for(auto &y:web) {
		for (auto &x:y) {
		//	x.pattern=0;
			if(x.pattern==gen) {cout<<x.x;} else{cout<<".";}
		}
		cout<<endl;
	}
		cout<<endl;
}
	



int main(int argv, char** argc) {
	ifstream file(argc[1]);
	vector<vector<webnd>> web{};
	string line;
	vector<string> raw{};
	while(getline(file,line)){
		std::cout<<line<<std::endl;
		raw.push_back(line);
		web.push_back(stitchH(line));
//		std::cout<<"stitched into web row startingg with \n"<<(web[i][0].x)<<std::endl;
	};

	string antennas{};
	for(auto y:raw) {
		for(auto x : y) {
			if(x!='.') {
				if(find(antennas.begin(),antennas.end(),x)==antennas.end() || antennas.size()==0) {
					antennas.push_back(x);
				}
			}
		};
	}
	for(auto x : antennas) {cout<<x<<" ";};
	cout<<endl;
	stitchV(web);
	int count=0;
	int sum=0;
	int gen=1;
	int cont=0;
	int lim = static_cast<int>(antennas.size());
//	lim = 1;
	
	int boundary=0;
	int area=0;
	int tcost=0;
	clearA(web);
	clearB(web);
	while(cont<lim) {
	for(auto &y : web) {
		for(auto & x: y) {
			area=0;
			boundary=0;
			if(x.x==antennas[cont] && x.pattern!=gen) {
				cout<<antennas[cont]<<endl;
				spider sm(x,gen);
				guideP(sm,antennas,cont,area,boundary);
				printB(web);
				printA(web,gen);
				cout<<"area ="<<area<<" perimeter ="<<boundary<<" cost ="<<area*boundary<<endl;
				int cost=area*boundary;
				tcost+=cost;
			}
		}
	}
	++gen;
	++cont;
	clearB(web);
	}
	cout<<"total cost="<<tcost<<endl;
	return 0;
}
