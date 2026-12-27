/*
 * Advent of Code 2024, day 16: Reindeer Maze
 * https://adventofcode.com/2024/day/16
 *
 * Parts 1 and 2.
 * Breadth-first search over position and direction, keeping the paths.
 * Part 1: use a generous max-score such as 100000. Part 2: run again with the
 * minimum score as max-score, so that only the best paths are counted.
 *
 * Usage: ./day16 input max-score
 */
#include <cctype>
#include <fstream>
#include <limits>
#include <string>
#include <vector>
#include <format>
#include <iostream>
#include <algorithm>
#include <array>
#include <cmath>
#include <cassert>

using str = std::string;
using vstr= std::vector<str>;
using std::cout; using std::endl;
using arr =std::array<int,2>;
using arr3=std::array<int,3>;
using arrb3=std::array<bool,3>;
using arrb4=std::array<bool,4>;
using arrc4=std::array<char,4>;
using arrpc4=std::array<char*,4>;
using varr=std::vector<std::array<int,2>>;
using vint=std::vector<int>;
using vvint=std::vector<std::vector<int>>;
using std::format;
using std::sin;
using std::cos;
#include <cstdlib> // for system()
#include <chrono>
#include <thread>
#include <random>

arr operator+(arr A, arr B) {
	return arr{A[0]+B[0], A[1]+B[1]};
}


void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}
int mod(int a, int b) {
	return (a%b+b)%b;
}

enum class Direction {Right, Up, Left, Down};

Direction rotate(Direction dir,int b) {
	return static_cast<Direction>(mod(static_cast<int>(dir)+b,4));
}
Direction operator-(Direction dir1, Direction dir2) {
	return static_cast<Direction>(mod(static_cast<int>(dir1)-static_cast<int>(dir2),4));
}

struct Maze {
	const vstr layout;
	const arr st;
	const arr fin;
	Maze(vstr layout, arr st, arr fin) : layout(layout), st(st), fin(fin) {};

	void display() const {
		for(auto y : layout) {
			cout<<y<<endl;
		}
	}
}; //Maze stores the vector of strings (grid with maze elements), start point, and finish point. 

struct PlayerState {
	arr pos;
	Direction dir;
	int points;
	PlayerState(arr pos, Direction dir,int points) : pos(pos), dir(dir), points(points) {}
}; //PlayerState is a struct containing the position on the grid and the direction facing.

using PlayerPath = std::vector<PlayerState>;

struct Offset {
	int drow; //change in row number
	int dcol; //change in column number
}; //For convenience in mapping direction to change in position on grid.
arr operator+(arr A,Offset B) {
	return arr{A[0]+B.drow,A[1]+B.dcol};
}

static const Offset give_offset(const Direction dir) {
	Offset result{0,0};
	if(dir==Direction::Right) {result.dcol+=1;}
	else if(dir==Direction::Up) {result.drow-=1;}
	else if(dir==Direction::Left) {result.dcol-=1;}
	else if(dir==Direction::Down) {result.drow+=1;}
	return result;
}


char face_symbol(Direction dir) {
	char face='\0';
	if(dir==Direction::Right) {face='>';}
	else if(dir==Direction::Up) {face='^';}
	else if(dir==Direction::Left) {face='<';}
	else if(dir==Direction::Down) {face='v';}
	return face;
}



bool operator==(arr A, arr B) {
	if(A[0]==B[0] && A[1]==B[1]) return 1;
	else return 0;
}


using Queue= std::vector<PlayerState>;
using PathQueue=std::vector<PlayerPath>;	
bool operator==(PlayerState A, PlayerState B) {
	if(A.pos==B.pos && A.dir==B.dir) return 1;
	return 0;
}
struct BFS_Solver {
	int max_pts=10000;
	int victory_score=0;
	Queue queue{};
	Queue unique_states{};
	PathQueue paths{};
	PathQueue victory_runs{};
	Maze& track;
	BFS_Solver(PlayerState initial_state, Maze& track, int max_pts) : max_pts(max_pts),queue{initial_state}, track(track)  {
	victory_score=max_pts;
	paths.push_back(PlayerPath{initial_state});
	//unique_states.push_back(initial_state);
	}
	int occupied_cells();
	arrb4 environment(PlayerState current_state) const{
		arr loc=current_state.pos;
		arrb4 obstacles{0,0,0,0};
		Direction dir=current_state.dir;
		Offset front=give_offset(dir); Offset rleft=give_offset(rotate(dir,1)); Offset rright=give_offset(rotate(dir,-1));
		Offset behind=give_offset(rotate(dir,2));
		arr frontcell=loc+front; arr rleftcell=loc+rleft; arr rrightcell=loc+rright;
		arr behindcell=loc+behind;
		const vstr& layout=track.layout;

		if(layout[frontcell[0]][frontcell[1]]=='#') obstacles[0]+=1;
		if(layout[rleftcell[0]][rleftcell[1]]=='#') obstacles[1]+=1;
		if(layout[behindcell[0]][behindcell[1]]=='#') obstacles[2]+=1;
		if(layout[rrightcell[0]][rrightcell[1]]=='#') obstacles[3]+=1;
		return obstacles;
	}
	bool at_junction(PlayerState current_state) {
		arrb4 obstacles=environment(current_state);
		int splits=!obstacles[0]+!obstacles[1]+!obstacles[3];
		if(splits>=2) return 1;
		else return 0;
	}

	PlayerState move_ahead(const PlayerState& current_state) {
		Offset shift=give_offset(current_state.dir);
		arr next_pos=current_state.pos+shift;
	//	cout<<next_pos[0]<<next_pos[1]<<endl;
		assert(track.layout[next_pos[0]][next_pos[1]]!='#' && "Blocked");
		PlayerState next_state(next_pos,current_state.dir,current_state.points+1);
		return next_state;
	}
	PlayerState turn_clockwise(const PlayerState& current_state) {
		Direction new_dir=rotate(current_state.dir,-1);
		PlayerState next_state(current_state.pos,new_dir,current_state.points+1000);
		return next_state;
	}
	PlayerState turn_anticlockwise(const PlayerState& current_state) {
		Direction new_dir=rotate(current_state.dir,+1);
		PlayerState next_state(current_state.pos,new_dir,current_state.points+1000);
		return next_state;
	}
		
	void evolve_queue();
	bool solve();
	int search_unique(PlayerState queiry) const {
			size_t i=0;
			size_t N=unique_states.size();
			if(!N) return -1;
			for(i=0;i<N;++i) {
				if(unique_states[i]==queiry) break;
			}
			if(i!=N) return static_cast<int>(i);
			return -1;
	}
	int search_queue(arr queiry) const {
		size_t i=0;
		for(i=0;i<queue.size();++i) {
			if(queue[i].pos==queiry) break;
		}
		if(i!=queue.size()) return static_cast<int>(i);
		return -1;
	}
	int search_path(arr queiry, PlayerPath path) const {
		size_t i=0;
		for(i=0;i<path.size();++i) {
			if(path[i].pos==queiry) break;
		}
		if(i!=path.size()) return static_cast<int>(i);
		return -1;
	}


	//display
	void show_players() {
		const vstr& layout = track.layout;
		int rows = layout.size(); int cols = layout[0].size();

		for (int i = 0; i < rows; ++i) {
			for (int j = 0; j < cols; ++j) {
				if(int index = search_queue(arr{i,j}); index!=-1) {
					cout<<"\033[31m"<<face_symbol(queue[index].dir)<<"\033[0m";
				} else cout<<layout[i][j];
			}
			cout << endl;
		}
	}

};



void BFS_Solver::evolve_queue() {
//	assert(queue.size() && "Queue should be initialized");
	Queue new_queue{};
	PathQueue new_paths{};
	for(int i=0;i<static_cast<int>(queue.size());++i){
		const PlayerState& current_state=queue[i];
		const PlayerPath& current_path=paths[i];
		if(current_state.points>max_pts) continue;
		int index=search_unique(current_state);
		if(index!=-1) {
			if(unique_states[index].points>current_state.points) {
				unique_states[index].points=current_state.points;
			} else if(unique_states[index].points < current_state.points){
				continue;
			}
		} else {
			unique_states.push_back(current_state);
		}
			
		arrb4 obstacles=environment(current_state);
		bool is_victor=(current_state.pos==track.fin);
		if(!obstacles[0] && !is_victor) {
			PlayerState tmp=move_ahead(current_state);
			PlayerPath tmPath=current_path; tmPath.push_back(tmp); new_paths.push_back(tmPath);
			new_queue.push_back(tmp);
		} 
		if(!obstacles[1] && !is_victor) {
			PlayerState tmp=move_ahead(turn_anticlockwise(current_state));
			PlayerPath tmPath=current_path; tmPath.push_back(tmp); new_paths.push_back(tmPath);
			new_queue.push_back(tmp);
		}
		if(!obstacles[3] && !is_victor) {
			PlayerState tmp=move_ahead(turn_clockwise(current_state));
			PlayerPath tmPath=current_path; tmPath.push_back(tmp); new_paths.push_back(tmPath);
			new_queue.push_back(tmp);
		}
	}
	queue=new_queue;
	paths=new_paths;
}
void show_maze_with_player_path_color(const Maze& track, const PlayerPath& path) {
	const vstr& layout = track.layout;
	int rows = layout.size(); int cols = layout[0].size();
	int age = path.size();

	varr cells{};
	for (int i = 0; i < age; ++i) {
		cells.push_back(path[i].pos);
	}

	for (int i = 0; i < rows; ++i) {
		for (int j = 0; j < cols; ++j) {
			if (auto it = find(cells.begin(), cells.end(), arr{i, j}); it != cells.end()) {
				int index = it - cells.begin();
				cout << "\033[31m" << face_symbol(path[index].dir) << "\033[0m"; // Blue for path history
			} else {
				cout << layout[i][j];
			}
		}
		cout << endl;
	}
}

bool BFS_Solver::solve() {
	cout<<queue.size()<<endl;
	if(!queue.size()) return 0;
//	cout << "\033[2J"; // Clear entire screen
//	cout << "\033[H";  // Move cursor to top-left
//	show_players();
	for(size_t i=0;i<queue.size();++i ) {
		auto& x=queue[i];
		if(x.pos==track.fin && x.points<=victory_score) {
			victory_score=x.points;
			victory_runs.push_back(paths[i]);
			show_maze_with_player_path_color(track,paths[i]);
			cout<<"Victory run updated"<<endl;
		}
	}
	evolve_queue();
	return solve();
}

varr extract_cells(PlayerPath path) {
	varr result{};
	for(auto& x: path) {
		result.push_back(x.pos);
	}
	return result;
}


void marker(vstr& layout, PlayerPath path) {
	int N=path.size();
	for(int i=0;i<N;++i) {
		int I=path[i].pos[0];
		int J=path[i].pos[1];
		layout[I][J]='O';
	}
}




int main(int argc,char** argv) {
	std::fstream file(argv[1]);
	str line;
	vstr grid{};
	vvint marks{};
	int count=0;
	arr st{0,0};
	arr fin{0,0};
	int cols;
	while(std::getline(file,line)) {
		if(line.size()) cols=line.size();
		if(!line.size()) break;
		marks.push_back(vint(line.size(),0));
		grid.push_back(line);
		if(auto it = find(line.begin(),line.end(),'S'); it!=line.end()) {st[1]=it-line.begin();st[0]=count;};
		if(auto it = find(line.begin(),line.end(),'E'); it!=line.end()) {fin[1]=it-line.begin();fin[0]=count;};
		++count;
	}
	int rows=count;




	cout<<"start at ("<<st[0]<<" "<<st[1]<<")"<<endl;
	cout<<"finish at ("<<fin[0]<<" "<<fin[1]<<")"<<endl;

	
	PlayerState initial_state(st,Direction::Right,0);
	Maze track(grid,st,fin);
	track.display();
	int max_pts=std::stoi(argv[2]);
	BFS_Solver first(initial_state,track,max_pts);

	first.solve();
	cout<<"Minimum score "<<first.victory_score<<endl;
	cout<<"Number of victory paths "<<first.victory_runs.size()<<endl;	
	
	int N=first.victory_runs.size();
	vstr edit_LO=track.layout;
	for(int i=0;i<N;++i) {
		marker(edit_LO,first.victory_runs[i]);
	}
	for(auto y : edit_LO) {
		cout<<y<<endl;
	}
	int sum=0;
	for(int i=0;i<rows;++i) {
		for(int j=0;j<rows;++j) {
			if(edit_LO[i][j]=='O') sum+=1;
		}
	}
	cout<<"Number of best seats = "<<sum<<endl;
		

	return 0;

}
