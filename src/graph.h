#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <utility>

using namespace std;

/**
 * Graph class representing a social network as a weighted, undirected graph.
 * 
 * Internal representation: Adjacency List
 *   unordered_map<string, vector<pair<string, int>>>
 *   Key   = user name
 *   Value = list of (neighbor_name, friendship_weight) pairs
 * 
 * Weights represent friendship strength (higher = closer relationship).
 * The graph is undirected: if A is friends with B, B is friends with A.
 */
class Graph {
private:
    unordered_map<string, vector<pair<string, int>>> adjList;

    // Helper: check if two users are directly connected
    bool areDirectFriends(const string& u1, const string& u2) const;

public:
    // ── User Management (Dynamic) ──────────────────────────────
    void addUser(const string& user);
    bool removeUser(const string& user);
    bool userExists(const string& user) const;
    int getUserCount() const;
    int getEdgeCount() const;
    vector<string> getAllUsers() const;

    // ── Friendship Management ──────────────────────────────────
    bool addFriendship(const string& u1, const string& u2, int weight);
    bool removeFriendship(const string& u1, const string& u2);
    vector<pair<string, int>> getFriends(const string& user) const;

    // ── Graph Traversals ───────────────────────────────────────
    vector<string> bfs(const string& start) const;
    vector<string> dfs(const string& start) const;

    // ── Shortest Path (Dijkstra) ───────────────────────────────
    unordered_map<string, int> dijkstra(const string& src) const;
    pair<vector<string>, int> shortestPath(const string& src, const string& dest) const;

    // ── Social Features ────────────────────────────────────────
    vector<string> findMutualFriends(const string& u1, const string& u2) const;
    vector<pair<string, int>> suggestFriends(const string& user, int topN = 3) const;

    // ── Community Detection ────────────────────────────────────
    vector<vector<string>> detectCommunities() const;

    // ── Display ────────────────────────────────────────────────
    void displayNetwork() const;
    void displayUserProfile(const string& user) const;

    // ── File I/O (Persistence) ─────────────────────────────────
    bool saveToFile(const string& filename) const;
    bool loadFromFile(const string& filename);
    void exportForVisualization(const string& filename) const;
};

#endif
