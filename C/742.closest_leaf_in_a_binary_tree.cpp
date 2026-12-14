#include <iostream>
#include <string>
#using namespace std
class Solution {
    TreeNode* target; //this is because I implemented half of this keying on treenodes and don't feel like rewriting
public:
    int findClosestLeaf(TreeNode* root, int k) {
        unordered_map<TreeNode*, vector<TreeNode*>> adj_list = build_adj(root, k);
        //print_adj(adj_list);

        std::unordered_set<TreeNode*> visited;
        std::queue<TreeNode*> q;
        q.push(target);
        visited.insert(target);
        while(!q.empty()) {
            TreeNode* curr = q.front();
            q.pop();
            visited.insert(curr);
            // first leaf we find is gaurunteed to be a leaf node cause BFS is faster than Dijkstra when weights are equal
            if (isLeaf(curr)){
                return curr->val;
            } else {
                for(TreeNode* neighbor : adj_list[curr]) {
                    if(visited.count(neighbor)==0){
                        visited.insert(neighbor);
                        q.push(neighbor);
                    }
                }

            }

        }
        return -1;
    }
    unordered_map<TreeNode*, vector<TreeNode*>> build_adj(TreeNode* root, int k) { //should have read the problem
        unordered_map<TreeNode*, vector<TreeNode*>> out;
        if (root == nullptr) {
            return out;
        }
        std::queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* curr = q.front();
            if(curr->val == k) target = curr;
            q.pop();
            if (curr->left != nullptr) {
                out[curr].push_back(curr->left);
                out[curr->left].push_back(curr);
                q.push(curr->left);
            }
            if (curr->right != nullptr) {
                out[curr].push_back(curr->right);
                out[curr->right].push_back(curr);
                q.push(curr->right);
            }
        }
        return out;
    }
    bool isLeaf(TreeNode* curr) {
        return curr != nullptr && curr->left == nullptr &&
               curr->right == nullptr;
    }

    void print_adj(
        const std::unordered_map<TreeNode*, std::vector<TreeNode*>>& adj) {
        for (const auto& [node, neighbors] : adj) {
            std::cout << node->val << " -> [ ";
            for (const TreeNode* neighbor : neighbors) {
                std::cout << neighbor->val << " ";
            }
            std::cout << "]\n";
        }
    }
};

