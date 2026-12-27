/*
 * Advent of Code 2025, day 5: Cafeteria
 * https://adventofcode.com/2025/day/5
 *
 * Part 2.
 * Merges overlapping ranges in repeated passes and adds up their lengths.
 *
 * Usage: ./day05_part2 input
 */
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>


using pair=std::pair<size_t,size_t>;
bool intersect(const pair& one, const pair& two ) {
  if(one.first <= two.second && one.second >= two.first) {return 1;}
  return 0;
}
void merge(pair& one, pair& two) {
  if(intersect(one,two)) {
    if(one.first>two.first) {
      one.first=two.first;
    }
    if(one.second<two.second) {
      one.second=two.second;
    }
    two.first=0;
    two.second=0;
 //   std::cout<<"Merged "<<one.first<<"-"<<one.second<<" and "<<two.first<<"-"<<two.second<<std::endl;
  }
 // std::cout<<"No intersection for "<<one.first<<"-"<<one.second<<" and "<<two.first<<"-"<<two.second<<std::endl;
  return ;
}

void merge_neigbours(std::vector<pair>& vec) {
  for(size_t i=0;i<vec.size(); i++) {
    if((vec[i].first!=0 || vec[i].second!=0) && i!=vec.size()-1) {
      for(size_t j = 0;j<vec.size();j++) {
        if(j==i) {continue;}
        merge(vec[i],vec[j]);
      }
    }
  }
  for(const auto& x : vec) {
    std::cout<<x.first<<"-"<<x.second<<" ";
  }
}

size_t count(const std::vector<pair>& input) {
  size_t sum=0;
  for(const auto& x : input) {
    if(x.first!=0 || x.second!=0) {
      sum+=(x.second-x.first+1);
    }
  }
  return sum;
}


int main(int argc, char** argv) {
  std::ifstream in(argv[1]);
  std::string line;
  std::vector<std::pair<size_t, size_t>> ranges;
  while(std::getline(in,line)) {
    if(line.size()==0) {break;};
    std::stringstream lines(line);
    size_t ll; size_t ul; char hyp;
    std::cout<<"String is "<<line<<std::endl;
    lines>>ll>>hyp>>ul;
    std::cout<<"Ranges are "<<ll<<" "<<ul<<" split by "<<hyp<<std::endl;
    ranges.push_back(std::pair<size_t,size_t>(ll,ul));
    size_t diff=ul-ll+1;
  }
  for(const auto& x : ranges) {
    std::cout<<x.first<<"-"<<x.second<<" ";
  }
  std::cout<<"\n";
  //Process them into disjoint blobs iteratively using merge function.
  merge_neigbours(ranges);
  std::cout<<"Total number of valid ids =" << count(ranges)<<std::endl;
  std::cout<<std::endl;
  merge_neigbours(ranges);
  std::cout<<"Total number of valid ids =" << count(ranges)<<std::endl;
  std::cout<<std::endl;
  merge_neigbours(ranges);
  std::cout<<"Total number of valid ids =" << count(ranges)<<std::endl;
  std::cout<<std::endl;
  merge_neigbours(ranges);
  std::cout<<"Total number of valid ids =" << count(ranges)<<std::endl;
  
}
