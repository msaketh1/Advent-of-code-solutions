/*
 * Advent of Code 2024, day 9: Disk Fragmenter
 * https://adventofcode.com/2024/day/9
 *
 * Part 2.
 * The disk is a doubly linked list of files and gaps; whole files are moved.
 *
 * Usage: ./day09_part2 input
 */
#include <cstddef>
#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>


using namespace std;
struct block {
	long long fid =-1;
	long long mem;
	block (long long fid, long long mem) : fid(fid), mem(mem) {};
	block* left=nullptr;
	block* right=nullptr;
	long long onheap = 0;
	long long csum() {
		if(fid==-1) return 0;
		long long sum=0;
		for(long long i=0;i<mem;++i) {
			sum+=i*fid;
		}
		return sum;
	}
};
void transfer(block& empty, block& data) {
	if(empty.mem<data.mem || empty.fid!=-1 || data.fid==-1) {return;}
	else {
		long long swap=data.fid;
		data.fid=-1;
		empty.fid=swap;
		if(empty.mem>data.mem) {
			long long dm =empty.mem-data.mem;
			empty.mem=data.mem;
			block* surplus = new block(-1,dm);
			surplus->onheap=1;
			if(empty.right!=nullptr) {
				empty.right->left=surplus;
				surplus->right=empty.right;
			}
			empty.right=surplus;
			surplus->left=&empty;
		}
	}
}

void print(block& start) {
	for(long long i=0; i<start.mem; ++i) {
		start.fid!=-1 ? cout<<start.fid : cout<<'.';
	}
	cout<<" ";
	if(start.right!=nullptr) {print(*(start.right));}
}

long long csum(block& start, long long depth=0) {
	if(start.right==nullptr) {return start.csum();}
	else {	
		if(start.fid!=-1){
			return start.csum() + depth*(start.fid)*start.mem + csum(*(start.right),depth+start.mem);
		} else {return csum(*(start.right),depth+start.mem);};
	}
}

void printmem(block& start) {
	long long sum1=0,sum2=0;
	while(start.right!=nullptr) {
		sum2+=start.mem;
		if(start.fid==-1) {sum1+=start.mem;}
		start=*(start.right);
	};
	cout<<"spare memory "<<sum1<<" total memory "<<sum2<<endl;
}
void printlr(block& start) {
	cout<<"("<<start.fid<<","<<start.mem<<") ";
	if(start.left!=nullptr) {printlr(*(start.left));}
}
				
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
//
struct smart {
	block* curr;
	smart(block& bl) : curr(&bl) {};
	block* flag=nullptr;
	long long idflag=-1;
	//traversal
	void ping() {
		cout<<"I am at ("<<curr->fid<<","<<curr->mem<<")"<<curr->onheap<<" "<<endl;
	}
	void lj() {
		if(curr->left!=nullptr) {
			if(curr->fid!=curr->left->fid){
				curr=curr->left;
			} else {
				curr->mem+=curr->left->mem;
				block* temp=curr->left;
				curr->left=curr->left->left;
				if(temp->left!=nullptr){
					temp->right=curr;
				if(temp->onheap==1){delete(temp);};
				}
			}
		}
	}
	void rj() {
		if(curr->right!=nullptr) {
			if(curr->fid!=curr->right->fid){
				curr=curr->right;
			} else {
				curr->mem+=curr->right->mem;
				block* temp=curr->right;
				curr->right=curr->right->right;
				if(temp->right!=nullptr){
					temp->right->left=curr;
				}
				if(temp->onheap==1){delete(temp);};
			}
		}
	}
	void lm() {
		while(curr->left!=nullptr){
			lj();
		}
	}
	void rm() {
		while(curr->right!=nullptr){
			rj();
		}
	}
	void seekr() {
		if(curr->right==nullptr) {return;}
		else {
			while(curr->fid!=idflag) {
				rj();
				ping();
			}
		}
	}
	void seekl() {
		if(curr->left==nullptr) {return;}
		else {
			while(curr->fid!=idflag) {
				lj();
			}
		}
	}
	void respawn(block& bl) {
		curr=&bl;
	}
	void mark() {
		flag=curr;
	}
	void markfid(long long sfid) {
		idflag=sfid;
	}
};

struct dumb {
	block* curr;
	void next() {
		if(curr->right!=nullptr) {
			curr=curr->right;
		}
	}
	void prev() {
		if(curr->left!=nullptr) {
			curr=curr->left;
		}
	}
	void ping() {
		cout<<endl<<"fid=" <<curr->fid<<" mem= "<<curr->mem<<endl;
	}
	dumb(block& block) : curr(&block) {};
	void respawn(block& block) {
		curr=&block;
	}
	long long idflag=-1;
};
int main(int argc,char** argv) {
	fstream file(argv[1]);
	string line;
	line=line.substr(0,5);
	cout<<line<<endl;
	getline(file,line);
//	cout<<line<<endl;
	long long N=line.size();
	vector<block> files;
	string fc(1,'.');
	for(long long i=0;i<N;++i) {
		long long n=line[i]-'0';
		if(i%2==0) {
			if(n!=0){files.push_back(block(i/2,n));};	
		} else {
			if(n!=0){files.push_back(block(-1,n));};	
		}
	}
	long long fnum = files.size();
	for(long long i=0;i<fnum;++i) {
		if(i!=0) {files[i].left=&files[i-1];}
		if(i!=fnum-1) {files[i].right=&files[i+1];}
	}
	block& first = files[0];
	block& last = files[fnum-1];
//There can be no smart cursor.


	dumb f(last);
	long long iter=0;
	printlr(first);
	while(f.curr!=&first){
		++iter;
		if(f.curr->fid==-1 || f.curr->fid==f.idflag) {
//			f.ping();
			//cout<<endl<<" Seeking largest unchecked filed id in iteration number "<<iter<<endl;
			f.prev();
		}
		else {
			//cout<<" Found largest unchecked file id as "<<f.curr->fid<<" of size "<<f.curr->mem<<endl;
			block* temp=f.curr;
			f.idflag=temp->fid;
			f.respawn(first);
			//cout<<" Jumped to first element with "<<first.fid<<" of size "<<first.mem <<endl;
			while(f.curr!=temp) {
				if(f.curr->fid==-1 && f.curr->mem>=temp->mem) {
			//		cout<<"Found first suitable empty space with size "<<f.curr->mem<<endl;
					transfer(*f.curr,*temp);
			//		cout<<"Jumped back to the erstwhile file id block, currently empty ideally"<<endl;
			//		cout<<"check ping for verification"<<endl;
//					f.ping();
					break;
				}
				f.next();
			}
//			if(f.curr==temp) {cout<<endl<<"could not find sufficient empty space for"<<temp->fid<<endl;}
			f.respawn(*temp);
		}
//		cout<<endl<<"iteration "<<iter<<" over"<<endl;
	}
	cout<<endl; print(first);
	//csum
	cout<<endl<<csum(first)<<endl;
	return 0;
}
