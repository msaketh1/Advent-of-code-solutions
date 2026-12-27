/*
 * Advent of Code 2025, day 5: Cafeteria
 * https://adventofcode.com/2025/day/5
 *
 * Part 1.
 * Tests each ID against the ranges.
 *
 * Usage: ./day05_part1 input
 */
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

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
  }
  size_t count=0; size_t sum=0;
  while(std::getline(in,line)) {
    std::stringstream lines(line);
    size_t input;
    lines>>input;
    std::cout<<"Need to search for "<<input<<std::endl;
    for(size_t i=0;i<ranges.size();i++) {
      if(input>=ranges[i].first && input<=ranges[i].second) {
        count++;
      }
      if(count!=0) {sum+=count;std::cout<<" Found "<<input<<std::endl;count=0;break;};
    }
  }
  std::cout<<"Found "<<sum<<" many objects in ranges."<<std::endl;
}
