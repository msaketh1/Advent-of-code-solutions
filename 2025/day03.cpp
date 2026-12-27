/*
 * Advent of Code 2025, day 3: Lobby
 * https://adventofcode.com/2025/day/3
 *
 * Parts 1 and 2.
 * Greedy choice of the largest digit that leaves enough digits after it.
 * digits = 2 for part 1 and 12 for part 2.
 *
 * Usage: ./day03 input digits
 */
#include <fstream>
#include <string>
#include <vector>
#include <iostream>

size_t set_to_max(const std::string& line, size_t lb, size_t ub, size_t& mark) {
  size_t val=0;
  for(size_t i=lb;i<=ub;i++) {
    if(static_cast<size_t>(line[i]-'0')>val) {
      val=line[i]-'0';
      mark=i;
    }
  }
  return val;
}

int main(int argc, char** argv) {
  std::fstream in(argv[1]); size_t num=std::stoull(argv[2]);
  std::string line; size_t msum=0;
  while(std::getline(in,line)) {
    size_t sum=0;
    size_t mark=-1;
    for(size_t i=0;i<num;i++) {
      size_t lb=mark+1; size_t ub=line.size()-num+i;
      size_t val=set_to_max(line,lb,ub,mark);
      sum=sum*10+val;
    }
    std::cout<<" Max for "<<line<<" is "<<sum<<std::endl;
    msum+=sum;
  }
  std::cout<<"Total is "<<msum<<std::endl;
}
