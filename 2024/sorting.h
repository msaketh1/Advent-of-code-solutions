#ifndef SORTER_H
#define SORTER_H
#include <stdlib.h>
#include <stdio.h>

//list struct, methods
struct list {
	int* be;
	int* ep;
	int size;
	int malloced;
};
struct list err = {NULL, NULL, -1, 0};
void prlist (struct list l) {
	if(l.be==NULL || l.ep==NULL || l.size<0) {
		return;
	}
	int* p = l.be;
	while(p!=l.ep) {
		printf("%d ",*p);
		++p;
	}
	printf("\n");
}
void write (struct list bk, struct list cb, int st) {
	int n1=bk.size;
	int n2=cb.size;
	if(n1<=0 || n2<=0) {
		return;
	}
	int* sp = bk.be+st;
	int* sip=cb.be;
	int* stcb=cb.ep;
	int * stbk=bk.ep;
	while(sip!=stcb && sp!=stbk) {
		*sip=*sp;
		++sip;
		++sp;
	}
}
void abslist(struct list a) {
	int n = a.size;
	if(n==0) {return;}
	int* cr=a.be;
	int* stop=a.ep;
	while(cr!=stop) {
		if(*cr<0) {*cr=-*cr;};
		++cr;
	}
}
int trace(struct list a) {
	int n=a.size;
	if(n==0) {return -1;};
	int* cr=a.be;
	int* stop=a.ep;
	int sum=0;
	while(cr!=stop) {
		sum+=*cr;
		++cr;
	}
	return sum;
}
struct list mins(struct list a, struct list b) {
	if(a.size!=b.size || a.size==0) {return err;}
	int n=a.size;
	int* cr1=a.be;
	int* cr2=b.be;
	int* scr1=a.ep;
	int* res = (int*) malloc(n*sizeof(int));
	int* cres=res;
	while(cr1!=scr1) {
		*cres=*cr1-*cr2;
		++cr1;
		++cr2;
		++cres;

	};
	struct list result = {res,res+n,n,1};
	return result;
}
//Sorting
//searching int in list
int sint(int fd, struct list b) {
	int n=b.size;
	if(n<1) {return -1;}
	int* cr=b.be;
	int* stop=b.ep;
	int res=0;
	while(cr!=stop) {
		if(fd==*cr){
			++res;
		}
		++cr;
	}
	return res;
}
//combine two sorted lists;
struct list merge(struct list l1, struct list l2) {
	int s1=l1.size;
	int s2= l2.size;
	if(s1==0 && s2==0) {
		return err;
	}
	if(s1==0) {
		return l2;
	} else if(s2==0) {
		return l1;
	};
	int s12=s1+s2;
	int* p1=l1.be;
	int* p2=l2.be;
	int* result = malloc(s12*sizeof(int));
	for(int i=0;i<s12;++i) {
		if(p1<l1.ep && p2<l2.ep) {
			if(*p1<=*p2) {
				result[i]=*p1;
				++p1;
			} else {
				result[i]=*p2;
				++p2;
			}
		} else if(p1==l1.ep) {
			result[i]=*p2;
			++p2;
		} else {
			result[i]=*p1;
			++p1;
		}
	};
	struct list restruct = {result,result+s12,s12, 1};
	return restruct;
}
//recursion for merge sort
void swapv(int* p1, int* p2) {
	if(*p1>*p2) {
		int tmp=*p2;
		*p2=*p1;
		*p1=tmp;
	}
}
void hsrt(struct list l) {
	int n=l.size;
	if(n<2) {
		return;
	}else if(n==2) {
		if(*l.be>*(l.ep-1)) {
			swapv(l.be,l.ep-1);
			return ;
		} else {
			return;
		}
	}
	int n1=n/2;
	int n2=n-n/2;
	int* mem1= (int*) malloc(n1*sizeof(int));
	int* mem2 = (int*) malloc(n2*sizeof(int));
	struct list sl1= {mem1,mem1+n1,n1,1};
	write(l,sl1,0);
	hsrt(sl1);
	struct list sl2 ={mem2,mem2+n2,n2,1};
	write(l,sl2,n/2);
	hsrt(sl2);
	write(merge(sl1,sl2),l,0);
	free(sl1.be);
	free(sl2.be);
}

//Search through sorted list (adding sorting inside will increase cost)
int rsint(int fd, struct list l) {
	int n= l.size;
	if(n<1) {return -1;};
	int* cr=l.be;
	int* ecr=l.ep-1;
	if(fd<*cr || fd > *ecr) {
		return 0;
	} else if(n==1) {
		return 1;
	}
	int n1=n/2;
	int n2=n-n/2;
	int* mem1= (int*) malloc(n1*sizeof(int));
	int* mem2 = (int*) malloc(n2*sizeof(int));
	struct list sl1= {mem1,mem1+n1,n1,1};
	write(l,sl1,0);
	struct list sl2 ={mem2,mem2+n2,n2,1};
	write(l,sl2,n/2);
	int hold = rsint(fd,sl1)+rsint(fd,sl2);
	free(sl1.be);
	free(sl2.be);
	return hold;
}

int rslistsum(struct list l1, struct list l2) {
	if(l1.size!=l2.size) {
		return -1;
	}
	int* cr=l1.be;
	int* stop=l1.ep;
	int sum=0;
	while(cr!=stop) {
		sum+=(*cr)*(rsint(*cr,l2));
		++cr;
	};
	return sum;
}

#endif
