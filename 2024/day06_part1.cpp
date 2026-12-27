/*
 * Advent of Code 2024, day 6: Guard Gallivant
 * https://adventofcode.com/2024/day/6
 *
 * Part 1.
 * The grid is a web of nodes linked to their eight neighbours. The guard walks it
 * and marks the cells visited.
 *
 * Usage: ./day06_part1 input
 */
#include <cstddef>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <array>
using namespace std;

struct webnd {
	char x = '.';
	webnd* e=nullptr;
	webnd* w=nullptr;
	webnd* n=nullptr;
	webnd* s=nullptr;
	webnd* ne=nullptr;
	webnd* nw=nullptr;
	webnd* se=nullptr;
	webnd* sw=nullptr;
	int pattern=0; //Will be marked for guard's motion.
	int obs=0; //Is there an obstacle ?
	//Constructors
	webnd(char c, int obs2) {
		x=c;
		obs=obs2;
	}
	webnd() = default;
};
//Stitch 1d strings into webstrands
vector<webnd> stitchH(string& s) {
	vector<webnd> result(s.size());
	auto obe = result.begin();
	auto ibe = s.begin();
	auto iep=s.end();
	std::transform(ibe,iep,obe,[](auto &x){
			if(x=='#') {
			return webnd(x,1);
			} else {
			return webnd(x,0);
			}
		}
	);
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
//a guard 
struct guard {
	webnd* curr = nullptr;
	int age=0;
	int mem=0; //memory of travel, 0,1,2,3 for n,e,s,w, north by default.
	int status=1; //presence or absence on grid
	//Updates
	void ping() {
		std::cout<<"Its been "<<age<<" steps and I remember moving "<<mem<<" and I am ok ? "<<status<<std::endl;
		curr!=nullptr ? std::cout<< "I am at "<<curr->x<<std::endl : std::cout<<"I am out"<<std::endl;
	}
	void mark() {curr->x='X';};
	void stand() {
		if(mem==0) {curr->x='^'; return;}
		if(mem==1) {curr->x='>'; return;}
		if(mem==2) {curr->x='v'; return;}
		if(mem==3) {curr->x='<'; return;}
	}
	//Movement
	void nj() {
		if(curr->n!=nullptr) {
			if(curr->n->obs!=1) {
				mark();
				curr=curr->n;
				++age;
				mem=0;
				stand();
			} else if (curr->n->obs==1) {
				++age;
				mem=(mem+1)%4;
				stand();
			}
		} else {
			mark();
			curr=nullptr;
			status=0;
		}	
	}
	void ej() {
		if(curr->e!=nullptr) {
			if(curr->e->obs!=1) {
				mark();
				curr=curr->e;
				++age;
				mem=1;
				stand();
			} else if (curr->e!=nullptr && curr->e->obs==1) {
				++age;
				mem=(mem+1)%4;
				stand();
			}
		} else {
			mark();
			curr=nullptr;
			status=0;
		}
	}
	void sj() {
		if(curr->s!=nullptr) { 
			if(curr->s->obs!=1) {
				mark();
				curr=curr->s;
				++age;
				mem=2;
				stand();
			} else if (curr->s->obs==1) {
				++age;
				mem=(mem+1)%4;
				stand();
			}
		} else {
			mark();
			curr=nullptr;
			status=0;
		}
	}
	void wj() {
		if(curr->w!=nullptr) {
			if(curr->w->obs!=1) {
				mark();
				curr=curr->w;
				++age;
				mem=3;
				stand();
			} else if (curr->w->obs==1) {
				++age;
				mem=(mem+1)%4;
				void stand();
			}
		} else {
			void mark();
			curr=nullptr;
			status=0;
		}
	}
	void gj(int N) {
		switch(N) {
			case 0:
				nj();
				break;
			case 1:
				ej();
				break;
			case 2:
				sj();
				break;
			case 3:
				wj();
				break;
		}
	}
	void cj() {
		gj(mem);
	}
	void oj() {
		mem=(mem+2)%4;
		gj(mem);
	}
	


	void respawn(webnd& loc, int nmem) {
		curr=&loc;
		age=0;
		mem=nmem;
		stand();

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
	guard(webnd& x, int mem) : curr(&x), mem(mem) {};
	guard() = default;
};


struct int2 {
	int dir;
	int col;
	int2(int dir,int col) : dir(dir), col(col) {};
};
int2 gsearch(string& s) {
	auto ibe=s.begin();
	auto iep=s.end();
	int j=0;
	for(auto cr=ibe;cr<iep;++cr,++j) {
		if(*cr=='^') {return int2(0,j);}
		else if(*cr=='>') {return int2(1,j);}
		else if(*cr=='v') {return int2(2,j);}
		else if(*cr=='<') {return int2(3,j);}
	}
	return int2(-1,-1);
}
int csrch(const vector<webnd>& lab) {
	int tmp=0;
	for(int i=0;i<static_cast<int>(lab.size());++i) {
		if(lab[i].x =='X') {++tmp;}
	}
	return tmp;
}
		
int main(int argv, char** argc) {
	ifstream file(argc[1]);
	vector<vector<webnd>> labs{};
	vector<string> raw{};
	string line;
	guard lady{};
	int i=0;
	int sprow=0;
	int spcol =0;
	int spdir=0;
	while(getline(file,line)){
		int2 tup= gsearch(line);
		if(tup.dir>=0 && tup.col >=0) {spdir=tup.dir; spcol=tup.col; sprow=i;}
		labs.push_back(stitchH(line));
//		cout<<line<<endl;
		raw.push_back(line);
		++i;
//		std::cout<<"stitched into web row startingg with \n"<<(web[i][0].x)<<std::endl;
	};
	stitchV(labs);
	lady.respawn(labs[sprow][spcol],spdir);
	lady.ping();
	while(lady.curr != nullptr) {
		lady.cj();
	}
	lady.ping();
	for(auto x :  labs) {
		rprintr(x[0]);
		cout<<endl;
	}
	cout<<(labs[9][7].s==nullptr)<<endl;
//	return 0;
	//Counting X's
	int sum=0;
	for(auto x : labs) {
		sum+=csrch(x);
//		cout<<" "<<sum<<" ";
	};
	cout<<endl<<sum<<endl;
}
