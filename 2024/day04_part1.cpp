/*
 * Advent of Code 2024, day 4: Ceres Search
 * https://adventofcode.com/2024/day/4
 *
 * Part 1.
 * The grid is a web of nodes linked to their eight neighbours. "Spiders" crawl it
 * recursively in one direction each, looking for XMAS.
 *
 * Usage: ./day04_part1 input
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
	//Constructors
	spider(webnd& x) : curr(&x){};
};
// guiding function to help spider spawn more spiders and discover pattern matches
int guide(spider& sm, const array<char,4>& pattern, int index) {
	if (sm.read()!=pattern[index]) {
		return 0;
	}
	if(sm.read()==pattern[3] && sm.age==3) {
		return 1;
	}
	if(sm.mem==0) {	
		spider sm1=sm;
		spider sm2=sm;
		spider sm3=sm;
		spider sm4=sm;
		spider sm5=sm;
		spider sm6=sm;
		spider sm7=sm;
		spider sm8=sm;
		sm1.ej();
		sm2.wj();
		sm3.nj();
		sm4.sj();
		sm5.nej();
		sm6.nwj();
		sm7.sej();
		sm8.swj();
		return guide(sm1,pattern,index+1)+guide(sm2,pattern,index+1)+guide(sm3,pattern,index+1)+guide(sm4,pattern,index+1)+guide(sm5,pattern,index+1)+guide(sm6,pattern,index+1)+guide(sm7,pattern,index+1)+guide(sm8,pattern,index+1);
	} else
	{
		if(sm.mem==1) {spider sm1=sm; sm1.ej(); return guide(sm1,pattern,index+1);}
		if(sm.mem==2) {spider sm1=sm; sm1.wj(); return guide(sm1,pattern,index+1);}
		if(sm.mem==3) {spider sm1=sm; sm1.nj(); return guide(sm1,pattern,index+1);}
		if(sm.mem==4) {spider sm1=sm; sm1.sj(); return guide(sm1,pattern,index+1);}
		if(sm.mem==5) {spider sm1=sm; sm1.nej(); return guide(sm1,pattern,index+1);}
		if(sm.mem==6) {spider sm1=sm; sm1.nwj(); return guide(sm1,pattern,index+1);}
		if(sm.mem==7) {spider sm1=sm; sm1.sej(); return guide(sm1,pattern,index+1);}
		if(sm.mem==8) {spider sm1=sm; sm1.swj(); return guide(sm1,pattern,index+1);}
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
	const array<char,4> match={'X','M','A','S'};
	int count=0;
	int sum=0;
	for(auto y : web) {
		for(auto x:y) {
			spider sm(x);
			if(x.x == match[0]){
				count=guide(sm,match,0);
				sum+=count;
				if(count) {
					std::cout<<x.x;\
				} else std::cout<<".";
			} else std::cout<<".";
		}
		cout<<endl;
	}
	cout<<"Found "<<sum<<" matches"<<endl;
	return 0;
}
