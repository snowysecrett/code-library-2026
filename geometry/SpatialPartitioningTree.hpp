// Needs KACTL Point.h
// https://atcoder.jp/contests/awc0163/tasks/awc0163_e

struct Node {
  Node* lc;
  Node* rc;

  int x_min, x_max;
  int y_min, y_max;

  vector<P> pts;

  Node(int x_min, int x_max, int y_min, int y_max) :
    x_min(x_min), x_max(x_max), 
    y_min(y_min), y_max(y_max), 
    lc(nullptr), rc(nullptr) {}
  
  int min_sqdist(P p) {
    int x = max(x_min - p.x, p.x - x_max);
    int y = max(y_min - p.y, p.y - y_max);
    x = max(0ll, x);
    y = max(0ll, y);
    return x * x + y * y;
  }
  int max_sqdist(P p) {
    int ans = 0;
    for (int x : {x_min, x_max}) {
      for (int y : {y_min, y_max}) {
        ans = max(ans, (x - p.x) * (x - p.x) + (y - p.y) * (y - p.y));
      }
    }
    return ans;
  }
};

struct SpatialPartitioningTree {

  void build_tree(Node* cur, int x_min, int x_max, int y_min, int y_max, vector<P>& pts) {
    cur->pts = pts;
    if (sz(pts) <= 12) {  
      return;
    }
    if (x_max - x_min > y_max - y_min) { // Split along x-axis
      sort(all(pts), [&] (P& p1, P& p2) {
        return p1.x < p2.x;
      });
      vector<P> l, r;
      for (int i=0; i<sz(pts)/2; i++) {
        l.push_back(pts[i]);
      }
      for (int i=sz(pts)/2; i<sz(pts); i++) {
        r.push_back(pts[i]);
      }

      cur->lc = new Node(x_min, l.back().x, y_min, y_max);
      cur->rc = new Node(r[0].x, x_max, y_min, y_max);
      build_tree(cur->lc, x_min, l.back().x, y_min, y_max, l);
      build_tree(cur->rc, r[0].x, x_max, y_min, y_max, r);
    }
    else { // Split along y-axis
      sort(all(pts), [&] (P& p1, P& p2) {
        return p1.y < p2.y;
      });

      vector<P> l, r;
      for (int i=0; i<sz(pts)/2; i++) {
        l.push_back(pts[i]);
      }
      for (int i=sz(pts)/2; i<sz(pts); i++) {
        r.push_back(pts[i]);
      }

      cur->lc = new Node(x_min, x_max, y_min, l.back().y);
      cur->rc = new Node(x_min, x_max, r[0].y, y_max);
      build_tree(cur->lc, x_min, x_max, y_min, l.back().y, l);
      build_tree(cur->rc, x_min, x_max, r[0].y, y_max, r);
    }
  }

  Node* root;

  SpatialPartitioningTree(vector<P> pts) { // O(N log^2 N)
    int x_min = 1e18;
    int x_max = -1e18;
    int y_min = 1e18;
    int y_max = -1e18;
    for (const P& p : pts) {
      x_min = min(x_min, p.x);
      x_max = max(x_max, p.x);
      y_min = min(y_min, p.y);
      y_max = max(y_max, p.y);
    }
    root = new Node(x_min, x_max, y_min, y_max);
    build_tree(root, x_min, x_max, y_min, y_max, pts);
  }
  vector<P> adj;

  bool dfs(Node* cur, P p, int d) {
    if (cur->max_sqdist(p) <= d * d) {
      for (auto x : cur->pts) {
        adj.pb(x);
      }
      delete cur;
      return true;
    }
    if (cur->min_sqdist(p) > d * d) {
      return false;
    }
    if (cur->lc == nullptr && cur->rc == nullptr) {
      vector<P> rem;
      for (auto x : cur->pts) {
        if ((x - p).dist2() <= d * d) {
          adj.pb(x);
        }
        else {
          rem.pb(x);
        }
      }
      cur->pts = rem;
    }
    if (cur->lc != nullptr && dfs(cur->lc, p, d)) {
      cur->lc = nullptr;
    }
    if (cur->rc != nullptr && dfs(cur->rc, p, d)) {
      cur->rc = nullptr;
    }
    return false;
  }
  vector<P> visit(P p, int d) {
    adj.clear();
    if (root != nullptr && dfs(root, p, d)) {
      root = nullptr;
    }
    return adj;
  }
};
