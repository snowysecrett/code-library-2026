struct GeneralisedSuffixArray {
  vi sa;
  GeneralisedSuffixArray(vector<int> s, vector<int> next) {
    int n = sz(s);
    vector<pair<pii, int>> ord(n);
    vi equiv_class(n), pos(n);
    for (int i=0; i<n; i++) ord[i] = {{s[i], 0}, i};
    sort(all(ord));
    for (int i=0; i<n; i++) {
      equiv_class[i] = (i == 0 || ord[i].fi != ord[i-1].fi ? i : equiv_class[i-1]);
      pos[ord[i].se] = i;
    }
    for (int i=0; i<n; i++) {
      ord[i].fi.fi = equiv_class[i];
    }
    for (int i=0; i<20; i++) {
      for (int j=0; j<n; j++) {
        int cur_idx = ord[j].se;
        ord[j].fi.se = ord[pos[next[cur_idx]]].fi.fi;
      }
      vi freq(n, 0);
      for (int j=0; j<n; j++) freq[ord[j].fi.se]++;
      for (int j=1; j<n; j++) freq[j] += freq[j-1];
      vector<pair<pii, int>> new_ord(n);
      for (int j=n-1; j>=0; j--) {
        new_ord[--freq[ord[j].fi.se]] = ord[j];
      }
      ord = new_ord;
      freq = vi(n, 0);
      for (int j=0; j<n; j++) freq[ord[j].fi.fi]++;
      for (int j=1; j<n; j++) freq[j] += freq[j-1];
      for (int j=n-1; j>=0; j--) {
        new_ord[--freq[ord[j].fi.fi]] = ord[j];
      }
      ord = new_ord;
      for (int j=0; j<n; j++) {
        equiv_class[j] = (j == 0 || ord[j].fi != ord[j-1].fi ? j : equiv_class[j-1]);
        pos[ord[j].se] = j;
      }
      for (int j=0; j<n; j++) {
        ord[j].fi = {equiv_class[j], 0};
      }
      vi new_next(n);
      for (int j=0; j<n; j++) {
        new_next[j] = next[next[j]];
      }
      next = new_next;
    }
    for (int i=0; i<n; i++) sa.pb(ord[i].se);
  }
};
