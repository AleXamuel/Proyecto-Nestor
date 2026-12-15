struct state {
    int len{}, link{};
    int cnt = 0;
    array<int,26>next;
};


state st[MAX * 2];
int sz, last;

void sa_init() {
    sz = 1;
    st[0].len = 0;
    st[0].link = -1;
    st[0].cnt = 0;
    st[0].next.fill(-1);
    last = 0;
}

void sa_extend(int c) {
    int cur = sz++;
    st[cur].len = st[last].len + 1;
    st[cur].cnt = 1;
    st[cur].next.fill(-1);

    int p = last;

    while (p != -1 && st[p].next[c]==-1) {
        st[p].next[c] = cur;
        p = st[p].link;
    }

    if (p == -1) {
        st[cur].link = 0;
    } else {
        int q = st[p].next[c];

        if (st[p].len + 1 == st[q].len) {
            st[cur].link = q;
        } else {
            int clone = sz++;
            st[clone].len = st[p].len + 1;
            st[clone].next = st[q].next;
            st[clone].link = st[q].link;
            st[clone].cnt = 0;

            while (p != -1 && st[p].next[c] == q) {
                st[p].next[c] = clone;
                p = st[p].link;
            }

            st[q].link = st[cur].link = clone;
        }
    }

    last = cur;
}

void propagate() {
    vector<int> p(sz);
    iota(p.begin(), p.end(), 0);

    sort(p.begin(), p.end(), [&](int a, int b) {
        return st[a].len > st[b].len;
    });

    for (int v : p) {
        if (st[v].link != -1) {
            st[st[v].link].cnt += st[v].cnt;
        }
    }
}

int query(string& t) {
    int v = 0;

    for (char c : t) {
        if (st[v].next[c-'a']==-1)
            return 0;

        v = st[v].next[c-'a'];
    }

    return st[v].cnt;
}
