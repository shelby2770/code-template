/**
 * Author: Istiaque
 * Date:
 * License:
 * Source:
 * Description: Persistent segment tree implementation. Each update creates a
 * new version of the tree while preserving the previous versions. (1 based
 * indexing) Time: O(log n) per query/update Status: Tested
 */

struct Node {
    int val;
    Node *l, *r;
    Node(int _val = 0, Node* _l = nullptr, Node* _r = nullptr)
        : val(_val), l(_l), r(_r) {}
};

int merge(int a, int b) { return a + b; }

Node* build(int b, int e, const vector<int>& v) {
    Node* cur = new Node();
    if (b == e) {
        cur->val = v[b];
        return cur;
    }
    int m = (b + e) >> 1;
    cur->l = build(b, m, v);
    cur->r = build(m + 1, e, v);
    cur->val = merge(cur->l->val, cur->r->val);
    return cur;
}

Node* copy(Node* node) { return new Node(*node); }

Node* upd(Node* node, int b, int e, int i, int v) {
    Node* cur = new Node(*node);
    if (b == e) {
        cur->val = node->val + v;
        return cur;
    }
    int m = (b + e) >> 1;
    if (i <= m) cur->l = upd(node->l, b, m, i, v);
    else
        cur->r = upd(node->r, m + 1, e, i, v);
    cur->val = merge(cur->l->val, cur->r->val);
    return cur;
}

int query(Node* node, int b, int e, int l, int r) {
    if (!node || b > r || e < l) return 0;
    if (b >= l && e <= r) return node->val;
    int m = (b + e) >> 1;
    return merge(query(node->l, b, m, l, r), query(node->r, m + 1, e, l, r));
}

int kth(Node* nodeL, Node* nodeR, int b, int e, int k) {
    if (b == e) return b;
    int m = (b + e) >> 1;
    int left_cnt = nodeR->l->val - nodeL->l->val;
    if (k <= left_cnt) return kth(nodeL->l, nodeR->l, b, m, k);
    return kth(nodeL->r, nodeR->r, m + 1, e, k - left_cnt);
}

vector<Node*> version;

/*
Example usage:
int main() {
  int n = 5;
  vector<int> arr = {0, 1, 2, 3, 4, 5};

  // Build initial tree (version 0) for range [1, n]
  version.push_back(build(1, n, arr));

  // Create version 1 by updating index 3 with value 10 (incremental update)
  version.push_back(upd(version[0], 1, n, 3, 10));

  // Query both versions
  int sum_v0 = query(version[0], 1, n, 2, 4); // Sum of elements [2,3,4] in
version 0 int sum_v1 = query(version[1], 1, n, 2, 4); // Sum of elements [2,3,4]
in version 1

  // For kth element query (useful for coordinate compression scenarios)
  // int kth_element = kth(version[0], version[1], 1, n, k);

  cout << "Sum in version 0: " << sum_v0 << '\n'; // Output: 9
  cout << "Sum in version 1: " << sum_v1 << '\n'; // Output: 19 (since upd adds
value)

}
*/