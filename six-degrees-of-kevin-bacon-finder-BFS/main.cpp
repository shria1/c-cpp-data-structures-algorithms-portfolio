#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;
unordered_map<string, vector<pair<string,string>>> adj;

/*string format_name(const string &s) {
	string result = s;
	replace(result.begin(), result.end(), '_', ' ');
	return result;
}
*/
void build_graph() {
	ifstream file("cleaned_movielist.txt");
	string line;

	while(getline(file, line)) {
		stringstream ss(line);
		string movie;
		ss >> movie;
		vector<string> actors;
		string actor; 
		while(ss >> actor) {
			actors.push_back(actor);
		}
		for(size_t i = 0; i < actors.size(); i++) {
			for(size_t j = i+1; j < actors.size(); j++) {
				adj[actors[i]].push_back({actors[j], movie});
				adj[actors[j]].push_back({actors[i], movie});	
			}
		}
	} 
	file.close();
}

bool bfs(const string &start, const string&end, unordered_map<string, pair<string,string>> &parent) {
	queue<string> q;
	unordered_map<string, bool> visited;
	q.push(start);
	visited[start] = true;
	while(!q.empty()) {
		string curr = q.front();
		q.pop();
		if(curr == end) return true;
		for (auto &neighbor : adj[curr]) {
			string next_actor = neighbor.first;
			string movie = neighbor.second;
			if(!visited[next_actor]) {
				visited[next_actor] = true;
				parent[next_actor] = {curr, movie};
				q.push(next_actor);
			}
		}
	}
	return false;
}

int main(int argc, char* argv[]) {
	if(argc != 3) {
		cout << "Usage: ./sixdegrees input.txt output.txt\n";
		return 1;
	}
	string input_file = argv[1];
	string output_file = argv[2];
	build_graph();

	ifstream infile(input_file);
	ofstream outfile(output_file);
	string actor1, actor2;

	while(infile >> actor1 >> actor2) {
		if(adj.find(actor1) == adj.end() || adj.find(actor2) == adj.end()) {
			outfile << "Not present\n";
			continue;
		}
		if(actor1 == actor2) {
			outfile << (actor1) << "\n";
			continue;
		}
		unordered_map<string, pair<string,string>> parent;
		bool found = bfs(actor1, actor2, parent);

		if(!found) {
			outfile << "Not present\n";
			continue;
		}
		vector<string> path;
		vector<string> movies;
		string curr = actor2;
		while(curr!=actor1){
			path.push_back(curr);
			movies.push_back(parent[curr].second);
			curr = parent[curr].first;
		}
		path.push_back(actor1);
		reverse(path.begin(), path.end());
		reverse(movies.begin(), movies.end());
		outfile << (path[0]);
		for(size_t i = 1; i< path.size(); i++) {
			outfile << " -(" << (movies[i-1]) << ")- " << (path[i]);
		}
		outfile << "\n";
	}
infile.close();
outfile.close();
return 0; 
}