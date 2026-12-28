#pragma once
#include <string>
#include <vector>
#include <array>
#include <iostream>


inline std::string::iterator string_search(char c, std::string::iterator init, std::string::iterator end) {
	auto it=init;
	while(it!=end) {
		if(*it==c) {return it;}
		it++;
	}
	return end;
}

template<int n>
inline std::array<std::string,n> string_split(char c,std::string &s) {
	std::array<std::string,n> ret({""});
	std::string::iterator it=s.begin();
	auto pit=it;
	for(size_t i=0;i<n;i++) {
		it=string_search(c,pit,s.end());
		if(it!=pit) {ret[i]=std::string(pit,it);};
		if(it==s.end()) {break;};
		it++;
		pit=it;
	}
	return ret;
}

inline std::vector<std::string> string_split(char c,std::string &s) {
	std::vector<std::string> ret(0);
	std::string::iterator it=s.begin();
	auto pit=it;
	while(1) {
		it=string_search(c,pit,s.end());
		if(it!=pit) {
//			std::cout<<std::string(pit,it)<<std::endl;
			ret.emplace_back(std::string(pit,it));};
		if(it==s.end()) {break;};
		it++;
		pit=it;
	}
	return ret;
}

inline std::string string_strip(char c, const std::string& s) {
	std::string ret;
	for(auto it=s.cbegin();it<s.cend(); it++) {
		if(*it!=c) {
			ret.push_back(*it);
		}
	}
	return ret;
}

inline std::vector<std::string> string_split_strip(char c1, char c2,std::string &s) {
	std::vector<std::string> ret=string_split(c1,s);
	//std::cout<<ret[0]<<std::endl;
	for(size_t i=0;i<ret.size();i++) {
		ret[i]=string_strip(c2,ret[i]);
	};
	return ret;
}
