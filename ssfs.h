#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <algorithm>

#include "automaton.h"

using namespace std;

class SSFS: public L_automaton{
	public:
		SSFS(vector<int> &alphabet, set<vector<int>> &fb_words);
		bool BFS(vector<int> &prefix, vector<int> &suffix, vector<int>& replace, int& overlap);
	private:
		void mark_sinks(vector<int> &suffix);
		vector<vector<node*>> trie_path;	//trie_path[i][j]: the node of the first j letters of M[i]
		vector<node*> nodes;			//all nodes of the trie, by non-decreasing depth
};

SSFS::SSFS(vector<int> &alphabet, set<vector<int>> &fb_words) : L_automaton(alphabet, fb_words){
	visited.clear();
	vector<vector<node*>> level;
	set<node*> seen;
	trie_path.resize(m);
	for(int i = 0; i < m; i++){
		node* iter = initial;
		trie_path[i].push_back(iter);
		for(int j = 0; j < (int)M[i].size(); j++){
			iter = iter->children[M[i][j]];
			trie_path[i].push_back(iter);
			if(seen.insert(iter).second){
				if((int)level.size() <= j)
					level.resize(j+1);
				level[j].push_back(iter);
			}
		}
	}
	nodes.push_back(initial);
	for(int j = 0; j < (int)level.size(); j++)
		nodes.insert(nodes.end(), level[j].begin(), level[j].end());
}

//A node is a sink if its string followed by suffix contains no forbidden pattern.
void SSFS::mark_sinks(vector<int> &suffix){
	for(int i = 0; i < (int)nodes.size(); i++)
		nodes[i]->sink = !nodes[i]->terminal;
	//If a forbidden pattern ends with a non-empty prefix of suffix, the node of the rest of
	//the pattern is not a sink. All such prefixes are found with the prefix function of suffix.
	int n = suffix.size();
	vector<int> pi(n, 0);
	for(int i = 1, q = 0; i < n; i++){
		while(q > 0 && suffix[i] != suffix[q])
			q = pi[q-1];
		if(suffix[i] == suffix[q])
			q++;
		pi[i] = q;
	}
	for(int i = 0; i < m; i++){
		vector<int>& s = M[i];
		int l = s.size();
		int q = 0;
		for(int j = 0; j < l; j++){
			while(q > 0 && (q == n || s[j] != suffix[q]))
				q = pi[q-1];
			if(q < n && s[j] == suffix[q])
				q++;
		}
		for(; q > 0; q = pi[q-1]){
			if(q < l)
				trie_path[i][l-q]->sink = false;
		}
	}
	//A node whose failure link leads to a node that is not a sink is not a sink either.
	for(int i = 1; i < (int)nodes.size(); i++){
		if(!nodes[i]->terminal && !nodes[i]->failure->sink)
			nodes[i]->sink = false;
	}
}

//Computes how to replace a # that has prefix on its left and suffix on its right, so that the
//result is as short as possible and contains no forbidden pattern.
//Returns false if this is not possible. Otherwise:
//if overlap > 0, the last overlap letters of prefix are equal to the first overlap letters of
//suffix, and these letters of prefix are deleted together with #;
//if overlap = 0, # is replaced by the string replace, which may be empty.
bool SSFS::BFS(vector<int> &prefix, vector<int> &suffix, vector<int>& replace, int& overlap){
	overlap = 0;
	int lp = prefix.size();
	int ls = suffix.size();
	//state[i]: the node reached by the first i letters of prefix
	//(a letter that is not in the alphabet leads to the initial node)
	vector<node*> state;
	node* iter = initial;
	state.push_back(iter);
	for(int i = 0; i < lp; i++){
		iter = iter->has(prefix[i]) ? iter->children[prefix[i]] : initial;
		if(iter->terminal)
			return false;
		state.push_back(iter);
	}
	iter = initial;
	for(int i = 0; i < ls; i++){
		iter = iter->has(suffix[i]) ? iter->children[suffix[i]] : initial;
		if(iter->terminal)
			return false;
	}
	mark_sinks(suffix);
	//Case 1: prefix and suffix overlap, or nothing needs to be inserted (overlap = 0)
	for(int o = lp < ls ? lp : ls; o >= 0; o--){
		if(equal(prefix.end()-o, prefix.end(), suffix.begin()) && state[lp-o]->sink){
			overlap = o;
			return true;
		}
	}
	//Case 2: a shortest path from the node of prefix to a sink
	node* v = state[lp];
	list<node*> queue;
	map<node*, node*> p;
	map<node*, int> path;
	visited.clear();
	visited[v] = true;
	node* end = NULL;

	p[v] = NULL;
	queue.push_back(v);
	map<int, node*>::iterator it;
	while(!queue.empty()){
		bool flag = false;
		node* u = queue.front();
		queue.pop_front();
		for(it = u->children.begin(); it != u->children.end(); it++){
			if(it->second->terminal)
				continue;	//this letter would complete a forbidden pattern
			if(!visited[it->second]){
				visited[it->second] = true;
				queue.push_back(it->second);
				p[it->second] = u;
				path[it->second] = it->first;
				if(it->second->sink){
					end = it->second;
					flag = true;
				}
			}
		}
		if(flag) break;
	}
	visited.clear();

	if(end == NULL)
		return false;
	vector<node*> result;
	node* track = end;
	result.push_back(track);
	while(p[track] != NULL){
		result.push_back(p[track]);
		track = p[track];
	}
	for(int i = result.size()-2; i >= 0; i--)
		replace.push_back(path[result[i]]);
	return true;
}
