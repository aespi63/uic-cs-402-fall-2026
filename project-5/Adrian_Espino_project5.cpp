#include <vector>
#include <string>


// be sure to change FIRSTNAME and LASTNAME with your own first and last name
#include "Adrian_Espino_project5.h"

using namespace std;


/****************
 * INSTRUCTIONS *
 ****************
 *
 * - Replace all instances of "Firstname_Lastname" with your firstname and
 *   your last name. This include the .h and .cpp files, along with the
 *   header guards at the top of the .h file.
 *
 * - Implement solutions to the problems described below.
 *   You must follow the specifications as written below.
 *
 * - Certain function signatures may not be modified (as it will affect auto
 *   grading). These functions will be specified.
 *
 * - You are allowed to add helper functions. Be sure to add the appropriate
 *   function prototypes in "Fistname_Lastname_project3.h."
 *
 * - If you are working in a group, please modify the comments directly below.
 *   
 * - IMPORTANT: If you are working in a group, every member is expected to submit their
 *   source code individually.
 *
 */


/*** GROUP PROJECT ***/
// Please list ALL of your other group members as comments below.
//   Member 1
//   Member 2



/* Problem 1: Light Post Problem (Trees + Dynamic Programming)
 *
 * 25 points
 *
 * This problem is an extension of the Binary Tree Cameras problem from LeetCode 
 * we did in class (https://leetcode.com/problems/binary-tree-cameras/description/).
 *
 * Problem: You are given an "unrooted" tree (i.e., an undirected graph with no 
 * cycles and exactly n-1 edges for n nodes). Any node could be picked arbitrarily
 * as the root. Moreover, this is a general tree in that a node can have any
 * number of children.
 *
 * You need to select a subset of nodes to place light towers to illuminate all
 * nodes. When a light tower is placed on a node, it illuminates:
 *  - The node the light tower is placed on; and
 *  - All neighbors of that node (i.e., all children and its parent).
 * Additionally, each node has a cost associated with placing a light tower on it.
 *
 * Your objective is to illuminate all nodes in the graph such that the cost
 * of the placed light towers is minimized. 
 *
 * The output of your solution will be a pair<int, vector<Node>>. The first
 * element of the pair is the cost of the 
 *
 * Assumptions
 *  - The given graph has nodes uniquely labeled from 0 to n-1.
 *  - The function has 3 input parameters:
 *      - int n: number of Nodes in the graph.
 *      - vector<Edge>& edges: list of edges in the graph.
 *      - vector<int>& costs: vector of costs such that node i has cost 
 *        costs[i].
 *  - The function outputs a pair of type <int, vector<Node>> with the
 *    following properties:
 *      - pair.first is an integer representing the minimum computed cost
 *      - pair.second is a vector of integers representing the ids of each
 *        node which has a light post placed on it (in other words, this
 *        is your subset of nodes you have chosen to minimize the costs).
 *  - edges will be a valid tree (though it will not have a root).
 *
 * Additional Information
 *  - There is a "Node" struct defined in the header file which you may use
 *    in your implementation if you think it will be helfpul.
 *  - Think about if it matters which node you choose as the root
 *
 * Grading
 *  - Your algorithm must run in poolynoimial time in the size of the input.
 * 
 * Examples
 *  - (n=1, edges = {}, costs = {5}) -> { 5, {0}}
 *  - (n=2, edges = { (0,1) }, costs = {1,2}) -> { 1, {0}}
 *  - (n=3, edges = { (0,1), (0,2) }, costs = {50, 2, 3}) -> {5, {1,2}}
 */

// Do not modify this function signature
pair<int, vector<int>> light_post_problem(int n, const vector<Edge>& edges, const vector<int>& costs) {
     if (n <= 0) return {0, {}};

    const long long INF = 1000000000000000000LL;   // 10^18, far larger than any real total cost
    // addition that saturates at INF instead of overflowing
    auto add = [&](long long a, long long b) -> long long {
        if (a >= INF || b >= INF) return INF;
        return min(INF, a + b);
    };

    // adjacency list
    vector<vector<int>> adj(n);
    for (const Edge& e : edges) {
        adj[e.u].push_back(e.v);
        adj[e.v].push_back(e.u);
    }

    // root the tree at 0; BFS gives an order where parents come before children
    vector<int> parent(n, -1), order;
    vector<bool> seen(n, false);
    order.reserve(n);
    order.push_back(0);
    seen[0] = true;
    for (size_t i = 0; i < order.size(); ++i) {
        int v = order[i];
        for (int u : adj[v]) {
            if (!seen[u]) { seen[u] = true; parent[u] = v; order.push_back(u); }
        }
    }

    // DP states:
    //   lit[v]      : tower on v
    //   byChild[v]  : no tower on v, v lit by at least one child
    //   byParent[v] : no tower on v, v NOT lit by children (parent must light it);
    //                 every child must still be lit from within its own subtree
    vector<long long> lit(n), byChild(n), byParent(n);
    vector<int> forced(n, -1);   // child forced to hold a tower in the byChild state

    for (int i = n - 1; i >= 0; --i) {   // children before parents
        int v = order[i];
        long long sumLit = costs[v], sumMin = 0, sumCov = 0, bestDelta = INF;

        for (int c : adj[v]) {
            if (c == parent[v]) continue;
            sumLit = add(sumLit, min({lit[c], byChild[c], byParent[c]}));

            long long m = min(lit[c], byChild[c]);
            sumMin = add(sumMin, m);
            sumCov = add(sumCov, byChild[c]);

            long long delta = lit[c] - m;   // extra cost to force a tower on c
            if (delta < bestDelta) { bestDelta = delta; forced[v] = c; }
        }
        lit[v] = sumLit;
        byChild[v] = add(sumMin, bestDelta);   // INF for leaves (no children)
        byParent[v] = sumCov;
    }

    // reconstruct: 0 = lit, 1 = byChild, 2 = byParent
    vector<int> state(n, -1);
    state[0] = (lit[0] <= byChild[0]) ? 0 : 1;
    vector<int> chosen;

    for (int v : order) {   // parents before children
        if (state[v] == 0) chosen.push_back(v);
        for (int c : adj[v]) {
            if (c == parent[v]) continue;
            if (state[v] == 0) {
                long long b = min({lit[c], byChild[c], byParent[c]});
                state[c] = (lit[c] == b) ? 0 : (byChild[c] == b ? 1 : 2);
            } else if (state[v] == 1) {
                state[c] = (c == forced[v] || lit[c] <= byChild[c]) ? 0 : 1;
            } else {
                state[c] = 1;
            }
        }
    }

    sort(chosen.begin(), chosen.end());
    return { (int)min(lit[0], byChild[0]), chosen };
}


/* Problem 2: Smallest Subset Sum (Dynamic Programming)
 * 
 * 25 points
 *
 * In this problem, you will tackle the classic subset sum problem, but with a twist.
 *
 * Subset Sum Overview: First, recall the subset sum problem. 
 *  - Input: A list of n positive integers A = {a_1, ..., a_n} and a target value T.
 *  - Output: true if there exists a set S, which is a subset of {1,...,n} such that
 *      sum(A[i], i in S) = T, false otherwise.
 *    Equivalently written in C++:
 *      int sum = 0;
 *      for(i in S): sum += A[i];
 *      return (sum == T);
 *
 * Basic Dynamic Programming Algorithm; Runtime: O(nT)
 *  - We can solve the above formulation of the subset sum problem using
 *    a table of booleans M of dimensions M [1..n][0..T]. For every i=1 to
 *    n and j=0 to T, set M[i][j] = true if and only if a target sum of
 *    j can be formed from a subset of {a_1, ..., a_i} (and false otherwise).
 *      - Base cases:
 *          - M[i][0] = true for all i=1 to n (empty set has zero sum).
 *          - M[1][a_1] = true (singleton case).
 *          - M[1][j] = false for all j != a_1.
 *      - Induction: for i > 1
 *          M[i][j] = true if 
 *              M[i-1][j] = true || (j >= a_i) && (M[i-1][j-a_i] = true)
 *          (false otherwise)
 *  - Then, M[n][T] is the answer to the problem (i.e., if it is true then
 *    there exists a subset satisfying the subset sum property).
 *
 * Smallest Subset Sum: In this problem, you are tasked with solving the subset
 * sum problem, but with the following twists: 
 *  1. You must return the subset S such that sum(A[i], i in S) = T.
 *  2. S must be the smallest possible subset satisfying 1 above.
 *  3. S must be the lexicographically first subset (as there could be multiple
 *     smallest subsets).
 * Consider the following example to help your understanding:
 *  - Input: A = {1, 1, 2, 3, 1, 4}, T = 5
 *  - There are 8 possible subsets for the target sum:
 *      1. {A[1], A[2], A[3], A[5]} = {1, 1, 2, 1}
 *      2. {A[1], A[2], A[4]} = {1, 1, 3}
 *      3. {A[1], A[4], A[5]} = {1, 3, 1}
 *      4. {A[1], A[6]} = {1, 4}
 *      5. {A[2], A[4], A[5]} = {1, 3, 1}
 *      6. {A[2], A[6]} = {1, 4}
 *      7. {A[3], A[4]} = {2, 3}
 *      8. {A[5], A[6]} = {1, 4}
 *    Subsets 4, 6, 7, 8 are all of size 2, so they are the smallest ones.
 *  - Output: S = {1, 6}
 *      Reason: A[1]+A[6] == 5 
 *              && S.size() == 2 
 *              && {1,6} is lexicographically smaller than {2,6}, {3,4}, and {5,6}
 *              (note this is left-right ordering of the vector).
 *  
 * Assumptions
 *  - The function has 3 input parameters
 *      - unsigned int n: number of elements in the vector 'values'.
 *      - unsigned int t: target sum (assumed >= 1).
 *      - vector<pair<unsigned int, string>>& values: vector of pairs with 
 *        the following properties: for i=0 to n-1, p = values[i]:
 *          - p.first = A[i+1] (the vector of values to be summed to target t).
 *            Always assumed to be >= 1.
 *          - p.second = just some string that is tied to the value A[i+1].
 *  - The function outputs a vector<pair<unsigned int, string>> with the following
 *    properties: let out be this vector
 *      unsigned int sum = 0;
 *      vector<unsigned int> order;
 *      for(i = 0; i < out.size(); ++i) {
 *          unsigned int idx = out[i].first;
 *          sum += values[idx].first;
 *          out[i].second == values[idx].second; // the strings match as well!
 *          order.push_back(idx);
 *      }
 *      sum == t; // should be true!
 *      order is lexicographic minimum subset
 *
 * Other Information
 *  - The strings in pair<unsigned int, string> here are to help distinguish elements of
 *    the set from each other, since integers within the set are not assumed to be unique.
 *    For exmple, if we modify the above example to
 *      values = { {1, "dog"}, {1, "cat"}, {2, "bird"}, {3, "mouse"}, {1, "snake"}, {4, "fish"} }
 *    Then setting t = 5, the returned answer would be
 *      out = { {1, "dog"}, {4, "fish"} }.
 *
 * Grading
 *  - Your solution must be asymptotically equivalent to the basic subset sum problem.
 *    That is, you must run in time O(nT). Note this means that you cannot enumerate
 *    all possible subsets! Doing so will only give you a maximum of 5 points.
 *  - A maximum of 15 points will be given to those who return a minimum sized solution, but
 *    not the lexicographically smallest one.
 */

// Do not modify this function signature
vector<pair<unsigned int,string>> smallest_subset_sum(unsigned int n, unsigned int t, const vector<pair<unsigned int, string>>& values) {
    vector<pair<unsigned int, string>> out;
    const unsigned int INF = n + 1;   // more elements than exist = impossible

    // best[i][j] = fewest elements from values[i..n-1] summing to exactly j
    vector<vector<unsigned int>> best(n + 1, vector<unsigned int>(t + 1, INF));
    best[n][0] = 0;

    for (int i = (int)n - 1; i >= 0; --i) {
        unsigned int a = values[i].first;
        for (unsigned int j = 0; j <= t; ++j) {
            unsigned int b = best[i + 1][j];                  // skip element i
            if (a <= j && best[i + 1][j - a] + 1 < b)         // take element i
                b = best[i + 1][j - a] + 1;
            best[i][j] = b;
        }
    }

    if (best[0][t] >= INF) return out;   // no subset sums to t

    // Greedy forward walk: take the earliest index that still allows a
    // minimum-size completion. This gives the lexicographically smallest subset.
    unsigned int remaining = t;
    unsigned int need = best[0][t];
    for (unsigned int i = 0; i < n && need > 0; ++i) {
        unsigned int a = values[i].first;
        if (a <= remaining && best[i + 1][remaining - a] == need - 1) {
            out.push_back(values[i]);
            remaining -= a;
            --need;
        }
    }
    return out;

}

/* Tree Optimization (Trees + Dynamic Programming)
 *
 * 25 points
 *
 * In this problem, you are given the root of a binary tree (given in the
 * defined TreeNode struct). Each node in the tree has a unique ID, a delay
 * (given as a double), and a pointer to its left and right child.
 *
 * This binary tree represents a "data processing system" which operates as
 * follows:
 * - data enters the leaves of the tree at time zero
 * - nodes/vertices in the tree perform some abstract processing operations
 *   on their inputs. Internal nodes receive inputs from their children.
 * - Each node v in the tree behaves as follows:
 *   - When *all* of its inputs are available, it begins its processing
 *     operation.
 *   - If v is a leaf node, it begins processing at time zero.
 *   - If v is an internal node, it begins its processing when its children
 *     have completed their processing.
 *   - The "processing time" of v is given as the double delay.
 * - The "latency" of the entire tree is determined by the recursive function
 *   latency defined in the header file, given by the following pseudocode:
 *
 *   float latency(TreeNode* v):
 *      if v is null: return 0.0
 *      otherwise return max(latency(v->left), latency(v->right)) + v->delay;
 *
 *   In other words, an internal node must wait until both of its children
 *   have finished processing their data before performing its processing. The
 *   latency of the entire tree rooted at TreeNode* root is given by
 *   latency(root).
 *
 * In this problem, you are tasked with minimizing the overall latency of the 
 * given tree rooted at TreeNode* root. To do this, you are given two 
 * additional inputs:
 * - vector<double> node_upgrade: a vector of size n, representing the upgraded
 *   delay of a node v. In other words, upgrading a node v is done as:
 *      v->delay = node_upgrade[v->id]
 *   Note: this means that node_upgrade[v->id] < v->delay for every node v.
 * - unsigned int upgrade_budget: the number of node upgrades you can perform.
 *   For example, if upgrade_budget = 5, then you can only upgrade 5 nodes in 
 *   the tree. Note taht upgrade_budget will always be at least 1, and can be
 *   at most n.
 *
 * You are required to output the new optimized latency of the tree after
 * performing upgrade_budget number of upgrades.
 *
 * To get started:
 * - Assume TreeNode* r is the root of the entire tree
 * - For a node v and number of upgrades k, let OPT[v->id, k] be the minimum
 *   achievable latency of the *subtree* rooted at v with at most x nodes in
 *   this subtree being upgrades
 *      - So OPT[r->id, upgrade_budget] is your overall answer
 * 
 * Determine how to compute OPT[v->id, k] and think about how to ensure this
 * is both correct and optimal.
 *
 * Something to think about: imagine you are in charge of the subtree rooted
 *  at some node v and you have a budget of k upgrades. Your task is to, at
 *  a minimum, determine "how to best distribute my budget of k upgrades
 *  between myself and my two substrees".
 *
 */
double tree_optimization(int n, TreeNode* root, vector<double>& node_upgrade, unsigned int upgrade_budget) {
    // Your code here!
    if (root == nullptr) return 0.0;

    const double INF = 1e300;   // larger than any possible latency
    const size_t B = upgrade_budget;

    // Build an order where every node comes before its children (iterative DFS);
    // iterating it in reverse processes children before parents.
    vector<TreeNode*> order, stk{ root };
    while (!stk.empty()) {
        TreeNode* v = stk.back(); stk.pop_back();
        order.push_back(v);
        if (v->left_child)  stk.push_back(v->left_child);
        if (v->right_child) stk.push_back(v->right_child);
    }

    // opt[id][k] = min latency of subtree rooted at node id with at most k upgrades.
    // Each vector has length min(B, subtree size) + 1; extra budget beyond
    // that can't help, so OPT for larger k equals the last entry.
    vector<vector<double>> opt(n);
    const vector<double> EMPTY{ 0.0 };   // null subtree: latency 0

    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        TreeNode* v = *it;
        const vector<double>& L = v->left_child  ? opt[v->left_child->id]  : EMPTY;
        const vector<double>& R = v->right_child ? opt[v->right_child->id] : EMPTY;
        size_t lmax = L.size() - 1, rmax = R.size() - 1;

        // C[m] = best way to split m upgrades between the two subtrees
        size_t cap = min(B, lmax + rmax);
        vector<double> C(cap + 1, INF);
        for (size_t m = 0; m <= cap; ++m) {
            for (size_t a = 0; a <= min(m, lmax); ++a) {
                size_t b = m - a;
                if (b > rmax) continue;
                C[m] = min(C[m], max(L[a], R[b]));
            }
        }

        // decide whether to spend one upgrade on v itself
        size_t sz = min(B, cap + 1);
        vector<double> f(sz + 1);
        for (size_t k = 0; k <= sz; ++k) {
            double noUpgrade = v->delay + C[min(k, cap)];
            double upgrade   = (k >= 1) ? node_upgrade[v->id] + C[min(k - 1, cap)] : INF;
            f[k] = min(noUpgrade, upgrade);
        }

        opt[v->id] = move(f);
        // free children's tables; they're no longer needed
        if (v->left_child)  vector<double>().swap(opt[v->left_child->id]);
        if (v->right_child) vector<double>().swap(opt[v->right_child->id]);
    }

    const vector<double>& rootOpt = opt[root->id];
    return rootOpt[min(B, rootOpt.size() - 1)];

}

int main() {
    return 0;
}

