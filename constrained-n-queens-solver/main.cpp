#include <iostream>
#include <fstream>
#include <vector>
#include <stack>
#include <sstream>

using namespace std;

struct State {
	int col;
	int next_row;
};

int main(int argc, char* argv[]){
	if(argc!=3){
		return 1;
	}

ifstream fin(argv[1]);
ofstream fout(argv[2]);

string line;
while(getline(fin, line)) {
	if(line.empty()) continue;
	stringstream iss(line);
	int n;
	iss >> n;
	vector<int> input;
	int x;
	while(iss >> x) {
		input.push_back(x);
	}

	vector<int> queen_row(n + 1, 0);
	vector<bool> row_used(n + 1, false);
	vector<bool> diag1_used(2 * n+1, false);
	vector<bool> diag2_used(2 * n + 1, false);
	vector<bool> fixed_col(n + 1, false); // tracks pre-placed columns
	
	bool conflict = false; 
	for(size_t i = 0; i+1 < input.size(); i+=2) { //for pre-placed queens
		int c = input[i];
		int r = input[i+1];
		
		if(queen_row[c] != 0 || row_used[r] || diag1_used[c-r+n] || diag2_used[c+r]) {
			conflict = true; 
			break;
		}

		queen_row[c] = r;
		row_used[r] = true;
		diag1_used[c-r+n]= true;
		diag2_used[c+r]= true;
		fixed_col[c] = true; 
	}

	if(conflict){
		fout << "No solution\n"; //no solution output message
		continue; 
	}

	stack<State> st;
	
	int first_col = 1; //finds first empty non-fixed column
	while(first_col <= n && fixed_col[first_col]) { first_col++; }
	bool solved = false;
	if(first_col > n) {
		solved = true;
	} else {
		st.push({first_col, 1});
	}
	
	while(!st.empty()) {
		State cur = st.top();
		st.pop();

		int col = cur.col;
		int start_row = cur.next_row;

		if(!fixed_col[col] && queen_row[col] != 0) {
			int old_r = queen_row[col];
			queen_row[col] = 0;
			row_used[old_r] = false;
			diag1_used[col - old_r + n] = false;
			diag2_used[col + old_r] = false;
		}

		bool placed = false;

		for (int r = start_row; r <= n; r++) {
			if(!row_used[r] && !diag1_used[col - r + n] && !diag2_used[col + r]){
				queen_row[col] = r; //places queen
				row_used[r] = true;
				diag1_used[col-r+n] = true;
				diag2_used[col+r] = true;

				st.push({col, r+1}); //pushing backtrack state to save it
				
				int next_col = col + 1; //moves to next empty column
				while(next_col <= n && fixed_col[next_col]) { next_col++; }
				
				if(next_col > n) {
					solved = true;
				} else {
					st.push({next_col, 1});
				}
				placed = true; 
				break;
			}
		}
		if (solved) break;
	}

	if(!solved){
		fout << "No solution\n";
		} else { 
			for(int c = 1; c <= n; c++){
				fout << c << " " << queen_row[c] << " ";
				} 
				fout << '\n';
			}
		}
		return 0;
	}
