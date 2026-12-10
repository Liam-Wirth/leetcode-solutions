#include <unordered_map>
#include <string>
using namespace std;

class Trie {
  // NOTE: to self: C treats chars as numerical values so you could technically
  // get a free hash function by checking if any value is stored in a 26 long
  // array, with values indexed by word[i] - 'a' for example if word is apple
  // then word[0] - 'a' = 0 in that children array. Very minor runtime
  // optimization. 
private:
    struct Node {
        // using unique_ptr to indicate that this node struct owns the pointer
        // to the children to make mem cleanup easier
        std::unordered_map<char, std::unique_ptr<Node>> children;
        bool isWord = false;
    };

    Node root;

public:
    Trie() {
        // reminder that in c++ an empty initializer is enough
    }

    void insert(string word) {
      Node *current = &root;
      for (int i = 0; i < word.length(); i++) {
        if (!current->children.contains(
                word[i])) { // we need to update the child branch
          current->children[word[i]] = std::make_unique<Node>();
        }
        current = current->children[word[i]].get();
      }
      current->isWord = true;
    }

    bool search(string word) {
        Node* current = &root;
        for (int i = 0; i < word.length(); i++) {
            if (current->children.contains(word[i])) {
                current = current->children[word[i]].get();
                continue;
            } else {
                return false;
            }
        }
        if (current->isWord) {
            return true;
        }
        return false;
    }

    bool startsWith(string prefix) {
        Node* current = &root;
        for (int i = 0; i < prefix.length(); i++) {
            if (current->children.contains(prefix[i])) {
                current = current->children[prefix[i]].get();
                continue;
            } else {
                return false;
            }
        }
        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */
