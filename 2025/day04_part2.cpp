/*
 * Advent of Code 2025, day 4: Printing Department
 * https://adventofcode.com/2025/day/4
 *
 * Part 2.
 * Repeats part 1, removing rolls until nothing changes.
 *
 * Usage: ./day04_part2 input
 */
#include <fstream>
#include <iostream>
#include <string>

struct Grid {
  const std::string& grid;
  size_t rows;
  size_t cols;
  void print() {
    for(size_t i=0;i<cols;i++) {
      for(size_t j=0;j<rows;j++) {
        std::cout<<grid[i*cols+j];
      }
      std::cout<<std::endl;
    }
  }
};

char access(const Grid& grid, size_t r, size_t c) {
  if(r>=grid.rows || c>=grid.cols) {return '\0';}
  return grid.grid[r*grid.cols+c];
}

size_t nbc(const Grid& grid, size_t r, size_t c) {
  size_t checks[8];
  checks[0]=(access(grid,r+1,c)=='@');
  checks[1]=(access(grid,r,c+1)=='@');
  checks[2]=(access(grid,r+1,c+1)=='@');
  checks[3]=(access(grid,r-1,c)=='@');
  checks[4]=(access(grid,r,c-1)=='@');
  checks[5]=(access(grid,r-1,c-1)=='@');
  checks[6]=(access(grid,r+1,c-1)=='@');
  checks[7]=(access(grid,r-1,c+1)=='@');
  size_t sum=0;
  for(int i=0;i<8;i++) {
    sum+=checks[i];
  }
  return sum;
}


int main(int argc, char** argv) {
  std::ifstream in(argv[1]);
  size_t cols,rows=0;
  std::string line; std::string grid;
  while(std::getline(in,line)) {
    rows++;
    cols=line.size();
    grid+=line;
  }
  Grid map({grid,rows,cols});
  std::cout<<"Grid dimensions are "<<rows<<" "<<cols<<std::endl;
  size_t count=0; size_t iter=0;
  size_t scount=0;
  while((iter<4) || count) {
    count=0;
    ++iter;
    for(size_t r=0;r<rows;r++) {
      for(size_t c=0;c<cols;c++) {
        if(access(map,r,c)=='@') {
          if(nbc(map,r,c)<4) {
            grid[r*cols+c]='.';
            count++;
            scount++;
          }
        }
      }
    }
    map.print();
    std::cout<<" Removed "<<count<<" rolls by "<<iter<<"-th iteration."<<std::endl;
  }
  std::cout<<"Accessible ones are at "<<scount<<std::endl;
}
