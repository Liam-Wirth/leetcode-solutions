# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right
class Solution:
    def tree2str(self, root: Optional[TreeNode]) -> str:
        fin = []

        def dfs(node: Optional[TreeNode], out: List):
            if node is None:
                return
            out.append(str(node.val))
            if node.left is None and node.right is None:
                return
            out.append("(")
            dfs(node.left, out)
            out.append(")")
            if node.right is not None:  # God I hate python boolean shit
                out.append("(")
                dfs(node.right, out)
                out.append(")")
            

        dfs(root, fin)
        return ''.join(fin)

