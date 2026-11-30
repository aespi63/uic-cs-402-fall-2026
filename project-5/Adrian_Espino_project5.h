#ifndef Adrian_Espino_project5
#define Adrian_Espino_project5

#include <vector>
#include <string>
#include <utility>
#include <algorithm>

using namespace std;

using Edge = pair<int,int>; // edge between two nodes u and v is represented as (u,v) or (v,u)

struct TreeNode {
    int id;
    double delay;
    TreeNode* left_child;
    TreeNode* right_child;
};


inline float latency(TreeNode* v) {
    if(v == nullptr) return 0.0;
    return max(latency(v->left_child), latency(v->right_child))+v->delay;
}



pair<int, vector<int>> light_post_problem(int n, const vector<Edge>& edges, const vector<int>& costs);
vector<pair<unsigned int,string>> smallest_subset_sum(unsigned int n, unsigned int t, const vector<pair<unsigned int, string>>& values);
double tree_optimization(int n, TreeNode* root, vector<double>& node_upgrade, unsigned int upgrade_budget);


#endif
