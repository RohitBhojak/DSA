#include <bits/stdc++.h>

using namespace std;

using vi = vector<int>;

class UnionFind
{
    vi parent, size; // parent and size array
    int components;  // number of disjoint components

public:
    UnionFind(int n)
    {
        components = n;
        parent.assign(n + 1, 0);
        size.assign(n + 1, 1);

        // Initially, all nodes are parent of themselves
        for (int i = 0; i <= n; i++)
            parent[i] = i;
    }

    // Finds the parent of the node
    int find(int a)
    {
        if (a == parent[a])
            return a;
        return parent[a] = find(parent[a]); // Path compression
    }

    // Components are connected/same if they have the same parent
    bool same(int a, int b)
    {
        return find(a) == find(b);
    }

    // Unite two nodes, returns false if already connected, otherwise returns true
    bool unite(int a, int b)
    {
        int pa = find(a), pb = find(b);

        if (pa == pb)
            return false;

        // Swap removes if/else redundancy
        if (size[pa] < size[pb])
            swap(pa, pb);

        size[pa] += size[pb]; // Smaller set gets added in the size of the larger set
        parent[pb] = pa;      // Larger set's parent becomes smaller set's parent
        components--;         // Number of disjoint component decreases

        return true;
    }

    // Returns the size of a set based on the node
    int componentSize(int a)
    {
        return size[find(a)];
    }

    int count() const
    {
        return components;
    }
};