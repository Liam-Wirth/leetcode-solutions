#include <iostream>
#include <stack>
#include <string>

using namespace std;
 struct TreeNode {
     int val;
     TreeNode *left;
     TreeNode *right;
     TreeNode() : val(0), left(nullptr), right(nullptr) {}
     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 right(right) {}
 };
 

/**
preorder traversal:
vector<int> result;
if (!root) return result;
stack<TreeNode*> st;
st.push(root)

while(!st.empty()){
TreeNode* curr = st.top();
st.pop();
result.push_back(curr->val);
// need to push the right val first so left gets popped first
if (curr->right) st.push(curr->right)
if (curr->left) st.push(curr->left)
}
*/
class Solution {
public:
    string tree2str(TreeNode* root) {
        stack<TreeNode*> st;
        st.push(root);
        string out;
        dfs(root, &out);
        cout << out << endl;
        return out;
    }
    void dfs(TreeNode* node, string* out) {
        if (node == nullptr) {
            return;
        }
        *out += std::to_string(node->val);
        if (node->left == nullptr && node->right == nullptr) {
            return;
        }
        *out += '(';
        dfs(node->left, out);
        *out += ')';
        if (node->right != nullptr) {
            *out += '(';
            dfs(node->right, out);
            *out += ')';
        }
    }
};

