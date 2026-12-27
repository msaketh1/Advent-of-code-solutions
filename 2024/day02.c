/*
 * Advent of Code 2024, day 2: Red-Nosed Reports
 * https://adventofcode.com/2024/day/2
 *
 * Parts 1 and 2.
 * Counts turning points in each report to decide which single level to drop.
 *
 * Usage: ./day02 input
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
struct intline {
	int* start;
	int size;
};
struct intline clb1(struct intline l1, int idrop) {
	int* res = (int*) malloc((l1.size-1)*sizeof(int));
	int counter=0;
	for(int i=0;i<l1.size;++i) {
		if(i!=idrop) {
			res[counter]=l1.start[i];
			++counter;
		};
	};
	struct intline result = {res,counter};
	return result;
}
struct tuple {
	int status;
	int index;
};


//printer
void print_intline(struct intline l) {
	for(int i=0;i<l.size;++i) {
		printf("%d ",*(l.start+i));
	}
	printf("\n");
}

char* clear_initial_space(char* string){
	int N = strlen(string);
	for (int i=0; i<N; ++i) {
		if(string[i]==' ')
			++string;
		else
			return string;
	};
	return string;
}
void clear_nl(char* string){
	int N = strlen(string);
	if (string[N-1]=='\n') {
		string[N-1]='\0';
	}
}
int ctoi(char c) {
	return (int)c -(int)('0');
}
struct intline parse(char* string, int* store) {
	int count=0;
	int tmp = 0;
	for(;;) {
//		printf("%c ",*string);
		if(*string!=' ' && *string!='\0'){
			tmp = 10*tmp+ctoi(*string);
			++string;
//			printf("%c ",*string);
		} else {
			store[count]=tmp;
			++count;
			tmp=0;
			if(*string=='\0') {
				break;
			}
			++string;
		}
	}
	struct intline il = {&store[0], count};
	return il;
}
//sign check
int getsign(int a, int b) {
	if(b-a>0) {
		return 1;
	} else if(b-a<0) {
		return -1;
	} else {
		return 0;
	};
}
//Almost sorted check
int almost2(struct intline ll, struct intline sgns, struct intline og) {
		int len = og.size;
		if(len==3 && sgns.start[0]==0 && sgns.start[1]==0) {
			return 0;
		}
		if(ll.start[0]==1 || ll.start[0]==len-2 ) {
			return 1;
		}
		else {
			return 0;
		}
		
}
struct tuple almost2p(struct intline ll, struct intline sgns, struct intline og) {
		struct tuple nres={0,-1};
		int len = og.size;
		if(len==3 && sgns.start[0]==0 && sgns.start[1]==0) {
			return nres;
		};
		if(ll.start[0]==1 || ll.start[0]==len-2 ) {
			if(ll.start[0]==1) {
				if(getsign(og.start[2],og.start[0])==getsign(og.start[2],og.start[1])) {
					struct tuple result = {1,1};
					return result;
				} else {
					struct tuple result={1,0};
					return result;
				}
			}else {
				if(getsign(og.start[len-3],og.start[len-2])==getsign(og.start[len-3],og.start[len-1])) {
					struct tuple result = {1,len-2};
					return result;
				} else {
					struct tuple result={1,len-1};
					return result;
				}
			}
		}
		else {
			return nres;
		};
		
}

int almost3(struct intline l1,struct intline sgns, struct intline og) {
	if(l1.start[1]-l1.start[0]!=1) {
		printf("Too long middle");
		return 0;
	};
	if(sgns.start[0]!=sgns.start[2]) {
		printf("Incompatible sides");
		return 0;
	};
	int maybe1=1;
	int maybe2=1;
	if(getsign(og.start[l1.start[0]-1],og.start[l1.start[1]])!=sgns.start[2])  {
		maybe1=0;
		printf("Cannot drop first turn point");
	};
	if(getsign(og.start[l1.start[0]],og.start[l1.start[1]+1])!=sgns.start[2])  {
		maybe2=0;
		printf("Cannot drop second turn point.");
	};

	return maybe1||maybe2;
}
struct tuple almost3p(struct intline l1,struct intline sgns, struct intline og) {
	struct tuple nres={0,-1};
	if(l1.start[1]-l1.start[0]!=1) {
		return nres;
	};
	if(sgns.start[0]!=sgns.start[2]) {
		return nres;
	};
	int maybe1=1;
	int maybe2=1;
	if(getsign(og.start[l1.start[0]-1],og.start[l1.start[1]])!=sgns.start[2])  {
		maybe1=0;
	};
	if(getsign(og.start[l1.start[0]],og.start[l1.start[1]+1])!=sgns.start[2])  {
		maybe2=0;
	};
	if(maybe1==1) {
		struct tuple result  = {1,l1.start[0]};
		return result;
	} else if(maybe2==1) {
		struct tuple result = {1,l1.start[1]};
		return result;
	}
	return nres;
}
int almost(struct intline ll, struct intline sgns, struct intline og) {
	if(ll.size==1) {
		return almost2(ll,sgns,og);
	} else if(ll.size==2) {
		return almost3(ll,sgns,og);
	};
	return 0;
}
struct tuple almostp(struct intline ll, struct intline sgns, struct intline og) {
	if(sgns.size==1) {
		struct tuple sorted= {1,-1};
		return sorted;
	};
	struct tuple nres ={0,-1};
	if(ll.size==1) {
		return almost2p(ll,sgns,og);
	} else if(ll.size==2) {
		return almost3p(ll,sgns,og);
	};
	return nres;
}
// strict sorted check
int gradcheck(struct intline ll) {
	int* p = ll.start;
	for(int i=0; i<ll.size-1; ++i) {
		if(p[i+1]>p[i]+3 || p[i+1]<p[i]-3) {
			return 0;
		}
	}
	return 1;
}
// off by one sorted check
int onegradcheck(struct intline ll) {
	int* p = ll.start;
	int viol=0;
//	printf("\n Length is %d, threshold is %d \n",ll.size,ll.size -2); 
	for(int i=0; i<ll.size-1; ++i) {
//		printf("\n Yep this is me %d, and i am at %d and waiting for %d \n" , i==0||((i==ll.size-2)),i,ll.size-2 );
		if(p[i+1]>p[i]+3 || p[i+1]<p[i]-3) {
			if(i==0||(i==(ll.size-2))) {
//				printf("triggered");
				++viol;
			} else {
//				printf("\n %d \n %d",i, ll.size-1);
//				printf("triggered again");
				viol+=2;
			};
			if(viol>=2) {
				return 0;
			};
		};
	};
	return 1;
}
int main(int argc, char** argv) {
	FILE* f = fopen(argv[1], "r"); 
	char v=' ';
	char* sol=&v;
	int looper=1;
	int succ=0;
	int succ0a=0;
	int succ0=0;
	int i=0;
	while (sol!=NULL && looper!=0) {
		char buffer[256];
		sol=fgets(&buffer[0],256,f);
		if(sol==NULL) {
			break;
		}
		clear_nl(sol);
		int store[strlen(sol)];
		struct intline ints = parse(sol,store);
		printf("%d : ",i+1);
		++i;
		print_intline(ints);
		int seg=1;
		int sign = getsign(ints.start[0],ints.start[1]);
		int psign=0;
		int count=0;
		// time to quantif sortedness
		int turns[10];
		int ss[10];
		ss[0]=sign;
		for(int i=2; i<ints.size; ++i) {
			psign=getsign(ints.start[i-1],ints.start[i]);
			if(psign !=  sign || psign==0) {
				++seg;
				sign = psign;
				turns[count]=i-1;
				ss[count+1]=sign;
				++count;
			};
		};
		struct intline signs ={&ss[0],seg};
		struct intline segs = {&turns[0],seg-1};
		struct tuple potp = almostp(segs,signs,ints);
		if(potp.status==0) {
			int verdict=0;
//			printf("no dice, needs more than one drop \n");
			printf("Verdict= %d\n",verdict);

		} else {
			if(potp.index<0) {
				int verdict = onegradcheck(ints);
				int verdict0 = gradcheck(ints);
				if(verdict0==1) {
					++succ0;
//					printf("OG \n");
//					printf("Verdict= %d\n",verdict);
				} if(verdict == 1) {
					++succ;
					++succ0a;
//					if(verdict0!=1) {printf("pre_sorted \n");};
					printf("Verdict= %d\n",verdict);
				} else {
//					printf("Sorted no dice, needs more than one drop \n");
					printf("Verdict= %d\n",verdict);
				}
			} else {
//				printf("post_sorted \n");
				struct intline afin = clb1(ints,potp.index);
//				print_intline(afin);
				int verdict = gradcheck(afin);
				if(verdict == 1) {++succ;};
				printf("Verdict= %d\n",verdict);
			};
		};
	//print_intline(segs);
	};
	printf("base = %d, basedj=%d, with1drop=%d \n",succ0,succ0a,succ);
	//printf("%d\n",seg);
	//int arr[100]={51, 54, 55, 56, 60, 66};
	//struct intline tmp = {&arr[0],6};
	//printf("%d", onegradcheck(tmp));
}
