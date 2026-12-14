class Solution {
    public String tree2str(TreeNode root) {
        StringBuilder sb = new StringBuilder();
        dfs(sb, root);
        return sb.toString();
    }
    private void dfs(StringBuilder sb, TreeNode node) {
        if (node == null) {
            return;
        }
        sb.append(node.val);
        if (node.left == null && node.right == null) {
            return;
        }
        sb.append("(");
        dfs(sb, node.left);
        sb.append(")");
        if (node.right != null) {
            sb.append("(");
            dfs(sb, node.right);
            sb.append(")");
        }
    }
}
