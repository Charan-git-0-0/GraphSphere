#include "graph.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <stack>
#include <algorithm>
#include <limits>
#include <functional>

// ═══════════════════════════════════════════════════════════════
//  PRIVATE HELPERS
// ═══════════════════════════════════════════════════════════════

bool Graph::areDirectFriends(const string& u1, const string& u2) const {
    auto it = adjList.find(u1);
    if (it == adjList.end()) return false;
    for (const auto& p : it->second) {
        if (p.first == u2) return true;
    }
    return false;
}

// ═══════════════════════════════════════════════════════════════
//  USER MANAGEMENT (Dynamic add/remove at runtime)
// ═══════════════════════════════════════════════════════════════

void Graph::addUser(const string& user) {
    if (adjList.find(user) == adjList.end()) {
        adjList[user] = {};
        cout << "  [+] User '" << user << "' added.\n";
    } else {
        cout << "  [!] User '" << user << "' already exists.\n";
    }
}

bool Graph::removeUser(const string& user) {
    auto it = adjList.find(user);
    if (it == adjList.end()) {
        cout << "  [!] User '" << user << "' not found.\n";
        return false;
    }
    // Remove this user from every other user's adjacency list
    for (auto& entry : adjList) {
        auto& neighbors = entry.second;
        neighbors.erase(
            remove_if(neighbors.begin(), neighbors.end(),
                [&user](const pair<string, int>& p) { return p.first == user; }),
            neighbors.end()
        );
    }
    adjList.erase(it);
    cout << "  [-] User '" << user << "' and all their connections removed.\n";
    return true;
}

bool Graph::userExists(const string& user) const {
    return adjList.find(user) != adjList.end();
}

int Graph::getUserCount() const {
    return static_cast<int>(adjList.size());
}

int Graph::getEdgeCount() const {
    int count = 0;
    for (const auto& entry : adjList) {
        count += static_cast<int>(entry.second.size());
    }
    return count / 2;  // Each undirected edge is stored twice
}

vector<string> Graph::getAllUsers() const {
    vector<string> users;
    users.reserve(adjList.size());
    for (const auto& entry : adjList) {
        users.push_back(entry.first);
    }
    sort(users.begin(), users.end());
    return users;
}

// ═══════════════════════════════════════════════════════════════
//  FRIENDSHIP MANAGEMENT
// ═══════════════════════════════════════════════════════════════

bool Graph::addFriendship(const string& u1, const string& u2, int weight) {
    if (!userExists(u1) || !userExists(u2)) {
        cout << "  [!] One or both users do not exist. Add them first.\n";
        return false;
    }
    if (u1 == u2) {
        cout << "  [!] Cannot create self-friendship.\n";
        return false;
    }
    if (weight <= 0) {
        cout << "  [!] Weight must be a positive integer.\n";
        return false;
    }
    if (areDirectFriends(u1, u2)) {
        cout << "  [!] Friendship already exists between '" << u1 << "' and '" << u2 << "'.\n";
        return false;
    }
    adjList[u1].push_back({u2, weight});
    adjList[u2].push_back({u1, weight});
    cout << "  [+] Friendship: " << u1 << " <-> " << u2 << " (weight: " << weight << ")\n";
    return true;
}

bool Graph::removeFriendship(const string& u1, const string& u2) {
    if (!areDirectFriends(u1, u2)) {
        cout << "  [!] No friendship exists between '" << u1 << "' and '" << u2 << "'.\n";
        return false;
    }
    auto& list1 = adjList[u1];
    list1.erase(remove_if(list1.begin(), list1.end(),
        [&u2](const pair<string, int>& p) { return p.first == u2; }), list1.end());

    auto& list2 = adjList[u2];
    list2.erase(remove_if(list2.begin(), list2.end(),
        [&u1](const pair<string, int>& p) { return p.first == u1; }), list2.end());

    cout << "  [-] Friendship removed: " << u1 << " <-> " << u2 << "\n";
    return true;
}

vector<pair<string, int>> Graph::getFriends(const string& user) const {
    auto it = adjList.find(user);
    if (it == adjList.end()) return {};
    return it->second;
}

// ═══════════════════════════════════════════════════════════════
//  GRAPH TRAVERSALS: BFS & DFS
// ═══════════════════════════════════════════════════════════════

/**
 * BFS (Breadth-First Search)
 * Explores the graph level-by-level using a FIFO queue.
 * Time:  O(V + E)
 * Space: O(V) for the visited set and queue
 */
vector<string> Graph::bfs(const string& start) const {
    vector<string> result;
    if (!userExists(start)) return result;

    unordered_set<string> visited;
    queue<string> q;

    q.push(start);
    visited.insert(start);

    while (!q.empty()) {
        string curr = q.front();
        q.pop();
        result.push_back(curr);

        auto it = adjList.find(curr);
        if (it != adjList.end()) {
            for (const auto& neighbor : it->second) {
                if (visited.find(neighbor.first) == visited.end()) {
                    visited.insert(neighbor.first);
                    q.push(neighbor.first);
                }
            }
        }
    }
    return result;
}

/**
 * DFS (Depth-First Search)
 * Explores as deep as possible before backtracking, using a LIFO stack.
 * Time:  O(V + E)
 * Space: O(V) for the visited set and stack
 */
vector<string> Graph::dfs(const string& start) const {
    vector<string> result;
    if (!userExists(start)) return result;

    unordered_set<string> visited;
    stack<string> st;

    st.push(start);

    while (!st.empty()) {
        string curr = st.top();
        st.pop();

        if (visited.find(curr) != visited.end()) continue;
        visited.insert(curr);
        result.push_back(curr);

        auto it = adjList.find(curr);
        if (it != adjList.end()) {
            // Push neighbors in reverse to maintain natural order
            for (auto rit = it->second.rbegin(); rit != it->second.rend(); ++rit) {
                if (visited.find(rit->first) == visited.end()) {
                    st.push(rit->first);
                }
            }
        }
    }
    return result;
}

// ═══════════════════════════════════════════════════════════════
//  SHORTEST PATH: DIJKSTRA'S ALGORITHM
// ═══════════════════════════════════════════════════════════════

/**
 * Dijkstra's Algorithm — Single Source Shortest Path
 * Returns a map of shortest distances from src to all reachable nodes.
 * Uses a min-heap (priority queue with greater<> comparator).
 *
 * Time:  O((V + E) log V)
 * Space: O(V) for distance map + priority queue
 *
 * Assumption: All edge weights are positive (guaranteed by addFriendship).
 */
unordered_map<string, int> Graph::dijkstra(const string& src) const {
    unordered_map<string, int> dist;
    for (const auto& entry : adjList) {
        dist[entry.first] = numeric_limits<int>::max();
    }
    if (!userExists(src)) return dist;
    dist[src] = 0;

    // Min-heap: (distance, node_name)
    typedef pair<int, string> PQItem;
    struct CompareDistance {
        bool operator()(const PQItem& a, const PQItem& b) const {
            return a.first > b.first;  // Min-heap: smaller distance = higher priority
        }
    };
    priority_queue<PQItem, vector<PQItem>, CompareDistance> pq;
    pq.push(make_pair(0, src));

    while (!pq.empty()) {
        PQItem top = pq.top();
        pq.pop();
        int d = top.first;
        string curr = top.second;

        if (d > dist[curr]) continue;  // Skip stale entries

        auto it = adjList.find(curr);
        if (it != adjList.end()) {
            for (const auto& neighbor : it->second) {
                int newDist = dist[curr] + neighbor.second;
                if (newDist < dist[neighbor.first]) {
                    dist[neighbor.first] = newDist;
                    pq.push(make_pair(newDist, neighbor.first));
                }
            }
        }
    }
    return dist;
}

/**
 * Shortest Path with full path reconstruction.
 * Returns: { path_as_vector, total_distance }
 * If unreachable, returns { {}, -1 }.
 */
pair<vector<string>, int> Graph::shortestPath(const string& src, const string& dest) const {
    if (!userExists(src) || !userExists(dest)) return make_pair(vector<string>(), -1);
    if (src == dest) return make_pair(vector<string>(1, src), 0);

    unordered_map<string, int> dist;
    unordered_map<string, string> parent;

    for (const auto& entry : adjList) {
        dist[entry.first] = numeric_limits<int>::max();
    }
    dist[src] = 0;
    parent[src] = "";

    typedef pair<int, string> PQItem;
    struct CompareDistance {
        bool operator()(const PQItem& a, const PQItem& b) const {
            return a.first > b.first;
        }
    };
    priority_queue<PQItem, vector<PQItem>, CompareDistance> pq;
    pq.push(make_pair(0, src));

    while (!pq.empty()) {
        PQItem top = pq.top();
        pq.pop();
        int d = top.first;
        string curr = top.second;

        if (d > dist[curr]) continue;
        if (curr == dest) break;  // Early termination once dest is finalized

        auto it = adjList.find(curr);
        if (it != adjList.end()) {
            for (const auto& neighbor : it->second) {
                int newDist = dist[curr] + neighbor.second;
                if (newDist < dist[neighbor.first]) {
                    dist[neighbor.first] = newDist;
                    parent[neighbor.first] = curr;
                    pq.push(make_pair(newDist, neighbor.first));
                }
            }
        }
    }

    if (dist[dest] == numeric_limits<int>::max()) return make_pair(vector<string>(), -1);

    // Reconstruct path from dest back to src using parent pointers
    vector<string> path;
    string curr = dest;
    while (!curr.empty()) {
        path.push_back(curr);
        auto pit = parent.find(curr);
        if (pit == parent.end()) break;
        curr = pit->second;
    }
    reverse(path.begin(), path.end());
    return make_pair(path, dist[dest]);
}

// ═══════════════════════════════════════════════════════════════
//  SOCIAL FEATURES: Mutual Friends & Friend Suggestions
// ═══════════════════════════════════════════════════════════════

/**
 * Find mutual friends between two users.
 * Computes the intersection of their neighbor sets.
 * Time: O(F1 + F2) where F1, F2 are friend counts.
 */
vector<string> Graph::findMutualFriends(const string& u1, const string& u2) const {
    vector<string> mutual;
    if (!userExists(u1) || !userExists(u2)) return mutual;

    unordered_set<string> friendsOfU1;
    auto it1 = adjList.find(u1);
    if (it1 != adjList.end()) {
        for (const auto& f : it1->second) {
            friendsOfU1.insert(f.first);
        }
    }

    auto it2 = adjList.find(u2);
    if (it2 != adjList.end()) {
        for (const auto& f : it2->second) {
            if (friendsOfU1.count(f.first)) {
                mutual.push_back(f.first);
            }
        }
    }
    sort(mutual.begin(), mutual.end());
    return mutual;
}

/**
 * Top-N Friend Suggestions using BFS-based friend-of-friend scoring.
 *
 * Algorithm:
 *   1. Collect the user's direct friends into a set.
 *   2. For each direct friend, iterate over THEIR friends (2-hop BFS).
 *   3. For each friend-of-friend (fof) that is NOT the user and NOT already
 *      a direct friend, increment their "mutual friends" score.
 *   4. Sort candidates by score descending (ties broken alphabetically).
 *   5. Return top N results.
 *
 * This mirrors how platforms like Facebook/LinkedIn suggest connections:
 * "People You May Know" = friends of your friends, ranked by overlap.
 *
 * Time:  O(F * F' * log(F * F'))  where F = user's friends, F' = avg friends per friend
 * Space: O(F * F') for the candidate map
 */
vector<pair<string, int>> Graph::suggestFriends(const string& user, int topN) const {
    vector<pair<string, int>> suggestions;
    auto userIt = adjList.find(user);
    if (userIt == adjList.end()) return suggestions;

    // Step 1: Collect direct friends
    unordered_set<string> directFriends;
    for (const auto& f : userIt->second) {
        directFriends.insert(f.first);
    }

    // Step 2-3: BFS 2-hop — count mutual connections for each candidate
    unordered_map<string, int> mutualCount;
    for (const auto& friendPair : userIt->second) {
        string friendName = friendPair.first;
        auto friendIt = adjList.find(friendName);
        if (friendIt == adjList.end()) continue;
        for (const auto& fofPair : friendIt->second) {
            string fofName = fofPair.first;
            if (fofName != user && !directFriends.count(fofName)) {
                mutualCount[fofName]++;
            }
        }
    }

    // Step 4: Sort by mutual count descending, alphabetical tie-break
    for (const auto& entry : mutualCount) {
        suggestions.push_back(make_pair(entry.first, entry.second));
    }
    sort(suggestions.begin(), suggestions.end(),
        [](const pair<string, int>& a, const pair<string, int>& b) {
            return a.second != b.second ? a.second > b.second : a.first < b.first;
        });

    // Step 5: Limit to top N
    if (static_cast<int>(suggestions.size()) > topN) {
        suggestions.resize(topN);
    }
    return suggestions;
}

// ═══════════════════════════════════════════════════════════════
//  COMMUNITY DETECTION (Connected Components via BFS)
// ═══════════════════════════════════════════════════════════════

/**
 * Detect communities by finding connected components.
 * Each connected component is a group of users who can all reach
 * each other through friendship chains.
 *
 * Uses BFS to flood-fill each unvisited node's component.
 * Time:  O(V + E) — each node and edge visited exactly once.
 * Space: O(V) for the visited set.
 *
 * Returns communities sorted by size (largest first).
 */
vector<vector<string>> Graph::detectCommunities() const {
    vector<vector<string>> communities;
    unordered_set<string> visited;

    for (const auto& entry : adjList) {
        string user = entry.first;
        if (visited.count(user)) continue;

        // BFS to discover the entire connected component
        vector<string> community;
        queue<string> q;
        q.push(user);
        visited.insert(user);

        while (!q.empty()) {
            string curr = q.front();
            q.pop();
            community.push_back(curr);

            auto it = adjList.find(curr);
            if (it != adjList.end()) {
                for (const auto& neighbor : it->second) {
                    if (!visited.count(neighbor.first)) {
                        visited.insert(neighbor.first);
                        q.push(neighbor.first);
                    }
                }
            }
        }
        sort(community.begin(), community.end());
        communities.push_back(community);
    }

    // Sort communities: largest first
    sort(communities.begin(), communities.end(),
        [](const vector<string>& a, const vector<string>& b) {
            return a.size() > b.size();
        });

    return communities;
}

// ═══════════════════════════════════════════════════════════════
//  DISPLAY
// ═══════════════════════════════════════════════════════════════

void Graph::displayNetwork() const {
    cout << "\n  === Social Network (" << getUserCount() << " users, "
         << getEdgeCount() << " friendships) ===\n";

    vector<string> users = getAllUsers();
    for (const auto& user : users) {
        auto it = adjList.find(user);
        cout << "  " << user << " -> ";
        if (it != adjList.end() && !it->second.empty()) {
            for (size_t i = 0; i < it->second.size(); i++) {
                cout << "(" << it->second[i].first << ", w:" << it->second[i].second << ")";
                if (i < it->second.size() - 1) cout << ", ";
            }
        } else {
            cout << "[no connections]";
        }
        cout << "\n";
    }
}

void Graph::displayUserProfile(const string& user) const {
    if (!userExists(user)) {
        cout << "  [!] User '" << user << "' not found.\n";
        return;
    }
    auto it = adjList.find(user);
    cout << "\n  === Profile: " << user << " ===\n";
    cout << "  Connections: " << it->second.size() << "\n";

    if (!it->second.empty()) {
        cout << "  Friends:\n";
        for (const auto& f : it->second) {
            cout << "    - " << f.first << " (strength: " << f.second << ")\n";
        }
    } else {
        cout << "  [No connections yet]\n";
    }
}

// ═══════════════════════════════════════════════════════════════
//  FILE I/O: Save, Load, Export
// ═══════════════════════════════════════════════════════════════

/**
 * Save network to a structured text file.
 * Format:
 *   USER <name>
 *   FRIEND <user1> <user2> <weight>
 * Lines starting with # are comments.
 */
bool Graph::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "  [!] Could not open file for writing: " << filename << "\n";
        return false;
    }

    out << "# Social Network Data File\n";
    out << "# Generated by Social Network Analysis Tool\n\n";

    // Write all users
    vector<string> users = getAllUsers();
    for (const auto& user : users) {
        out << "USER " << user << "\n";
    }
    out << "\n";

    // Write all edges (each edge written once)
    unordered_set<string> written;
    for (const auto& entry : adjList) {
        string user = entry.first;
        for (const auto& neighbor : entry.second) {
            string edgeKey = (user < neighbor.first) ?
                user + "|" + neighbor.first : neighbor.first + "|" + user;
            if (!written.count(edgeKey)) {
                out << "FRIEND " << user << " " << neighbor.first
                    << " " << neighbor.second << "\n";
                written.insert(edgeKey);
            }
        }
    }

    out.close();
    cout << "  [+] Network saved to '" << filename << "'.\n";
    return true;
}

/**
 * Load network from a structured text file.
 * Clears the current network before loading.
 */
bool Graph::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "  [!] Could not open file: " << filename << "\n";
        return false;
    }

    adjList.clear();  // Reset the network

    string line;
    int edgesLoaded = 0;

    while (getline(in, line)) {
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#') continue;

        istringstream iss(line);
        string type;
        iss >> type;

        if (type == "USER") {
            string name;
            iss >> name;
            if (!name.empty()) {
                adjList[name] = {};
            }
        } else if (type == "FRIEND") {
            string u1, u2;
            int weight;
            if (iss >> u1 >> u2 >> weight) {
                // Auto-create users if not yet declared
                if (adjList.find(u1) == adjList.end()) adjList[u1] = {};
                if (adjList.find(u2) == adjList.end()) adjList[u2] = {};
                adjList[u1].push_back(make_pair(u2, weight));
                adjList[u2].push_back(make_pair(u1, weight));
                edgesLoaded++;
            }
        }
    }

    in.close();
    cout << "  [+] Loaded from '" << filename << "': "
         << getUserCount() << " users, " << edgesLoaded << " friendships.\n";
    return true;
}

/**
 * Export edge list for Python visualization script.
 * Format: <user1> <user2> <weight>  (one edge per line)
 */
void Graph::exportForVisualization(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "  [!] Could not open file: " << filename << "\n";
        return;
    }

    unordered_set<string> written;
    for (const auto& entry : adjList) {
        string user = entry.first;
        for (const auto& neighbor : entry.second) {
            string edgeKey = (user < neighbor.first) ?
                user + "|" + neighbor.first : neighbor.first + "|" + user;
            if (!written.count(edgeKey)) {
                out << user << " " << neighbor.first << " " << neighbor.second << "\n";
                written.insert(edgeKey);
            }
        }
    }

    out.close();
    cout << "  [+] Exported to '" << filename << "' for visualization.\n";
}
