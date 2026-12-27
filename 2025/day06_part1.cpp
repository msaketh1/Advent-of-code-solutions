/*
 * Advent of Code 2025, day 6: Trash Compactor
 * https://adventofcode.com/2025/day/6
 *
 * Part 1.
 * Reads the numbers row by row and combines them by column.
 *
 * Usage: ./day06_part1 input
 */
#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using llint = long long int;
int main(int argc, char** argv) {
  std::ifstream in(argv[1]);
  std::ifstream in2(argv[1]);
  std::string line;
  std::vector<llint> vec; 
  size_t rows=0; size_t cols=0; size_t iter=0;
  while(std::getline(in,line)) {
    std::stringstream load(line);
    if(line[0]=='*' || line[0]=='+')  {break;};
    size_t tmp;
    while(load>>tmp) {
      if(iter==0) {cols++;}
      vec.push_back(tmp);
    }
    iter++;
  }
  rows=iter;
  std::cout<<" Grid size is "<<rows<<" x "<<cols<<std::endl;
  std::string ops;
  std::stringstream opstream(line);
  for(size_t i=0;i<cols;i++) {
    char tmp;
    opstream>>tmp;
    ops.push_back(tmp);
  }
  std::cout<<ops<<std::endl;
  llint sum=0;
  for(size_t i=0;i<cols;i++) {
    llint part= (ops[i]=='+') ? 0 : 1;
    for(size_t j=0;j<rows;j++) {
      if(ops[i]=='+') {
        part+=vec[cols*j+i];
      }
      if(ops[i]=='*') {
        part*=vec[cols*j+i];
      }
    }
    std::cout<<"part for column "<<i<<" is "<<part<<std::endl;
    sum+=part;
  }
  std::cout<<"Sum of parts is "<<sum<<std::endl;
}
