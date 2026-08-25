#include "graph.h"
#include <iostream>
#include <limits>
#include <string>
#include <algorithm>

using namespace std;

// ═══════════════════════════════════════════════════════════════
//  SAMPLE SIMULATION — Demonstrates all features end-to-end
// ═══════════════════════════════════════════════════════════════

void runSimulation(Graph& net) {
    cout << "\n  ╔══════════════════════════════════════════════════════╗\n";
    cout << "  ║           RUNNING SAMPLE SIMULATION                 ║\n";
    cout << "  ╚══════════════════════════════════════════════════════╝\n\n";

    // ── Step 1: Add Users Dynamically ──
    cout << "  -- Step 1: Adding Users --\n";
    string users[] = {"Alice", "Bob", "Charlie", "Diana", "Eve",
                      "Frank", "Grace", "Hank"};
    for (const auto& u : users) net.addUser(u);

    // ── Step 2: Add Weighted Friendships ──
    cout << "\n  -- Step 2: Adding Weighted Friendships --\n";
    // Main cluster
    net.addFriendship("Alice",   "Bob",     5);
    net.addFriendship("Alice",   "Charlie", 3);
    net.addFriendship("Bob",     "Charlie", 2);
    net.addFriendship("Bob",     "Diana",   4);
    net.addFriendship("Charlie", "Eve",     1);
    net.addFriendship("Diana",   "Eve",     6);
    // Separate community
    net.addFriendship("Frank",   "Grace",   2);
    // Hank remains isolated — demonstrates community detection

    // ── Step 3: Display Full Network ──
    cout << "\n  -- Step 3: Network Overview --";
    net.displayNetwork();

    // ── Step 4: BFS Traversal ──
    cout << "\n  -- Step 4: BFS Traversal from Alice --\n  ";
    vector<string> bfsResult = net.bfs("Alice");
    for (size_t i = 0; i < bfsResult.size(); i++) {
        cout << bfsResult[i];
        if (i < bfsResult.size() - 1) cout << " -> ";
    }
    cout << "\n";

    // ── Step 5: DFS Traversal ──
    cout << "\n  -- Step 5: DFS Traversal from Alice --\n  ";
    vector<string> dfsResult = net.dfs("Alice");
    for (size_t i = 0; i < dfsResult.size(); i++) {
        cout << dfsResult[i];
        if (i < dfsResult.size() - 1) cout << " -> ";
    }
    cout << "\n";

    // ── Step 6: Shortest Path (Dijkstra) ──
    cout << "\n  -- Step 6: Shortest Path (Alice -> Eve) --\n";
    pair<vector<string>, int> spResult = net.shortestPath("Alice", "Eve");
    vector<string> path = spResult.first;
    int dist = spResult.second;
    if (dist >= 0) {
        cout << "  Path: ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << "\n  Total weight: " << dist << "\n";
    } else {
        cout << "  No path found.\n";
    }

    // ── Step 7: All Shortest Distances from Alice ──
    cout << "\n  -- Step 7: Dijkstra Distances from Alice --\n";
    unordered_map<string, int> distances = net.dijkstra("Alice");
    vector<pair<string, int>> sortedDist(distances.begin(), distances.end());
    sort(sortedDist.begin(), sortedDist.end());
    for (const auto& entry : sortedDist) {
        if (entry.second == numeric_limits<int>::max())
            cout << "  " << entry.first << ": UNREACHABLE\n";
        else
            cout << "  " << entry.first << ": " << entry.second << "\n";
    }

    // ── Step 8: Mutual Friends ──
    cout << "\n  -- Step 8: Mutual Friends (Alice & Diana) --\n  ";
    vector<string> mutual = net.findMutualFriends("Alice", "Diana");
    if (mutual.empty()) {
        cout << "None\n";
    } else {
        for (const auto& f : mutual) cout << f << " ";
        cout << "\n";
    }

    // ── Step 9: Top-3 Friend Suggestions ──
    cout << "\n  -- Step 9: Top-3 Friend Suggestions for Alice --\n";
    vector<pair<string, int>> suggestions = net.suggestFriends("Alice", 3);
    if (suggestions.empty()) {
        cout << "  No suggestions available.\n";
    } else {
        for (size_t i = 0; i < suggestions.size(); i++) {
            cout << "  " << (i + 1) << ". " << suggestions[i].first
                 << " (" << suggestions[i].second << " mutual friend"
                 << (suggestions[i].second > 1 ? "s" : "") << ")\n";
        }
    }

    // ── Step 10: Community Detection ──
    cout << "\n  -- Step 10: Community Detection --\n";
    vector<vector<string>> communities = net.detectCommunities();
    for (size_t i = 0; i < communities.size(); i++) {
        cout << "  Community " << (i + 1) << " (" << communities[i].size() << " members): ";
        for (const auto& u : communities[i]) cout << u << " ";
        cout << "\n";
    }

    // ── Step 11: Dynamic User Removal ──
    cout << "\n  -- Step 11: Dynamic Removal --\n";
    net.removeUser("Hank");
    cout << "  Network now: " << net.getUserCount() << " users, "
         << net.getEdgeCount() << " friendships.\n";

    // ── Step 12: File Operations ──
    cout << "\n  -- Step 12: File Persistence --\n";
    net.saveToFile("data/network_data.txt");
    net.exportForVisualization("data/visualization_data.txt");

    cout << "\n  ══════════════════════════════════════════════════════\n";
    cout << "  Simulation complete. Run 'python src/visualize.py' to\n";
    cout << "  see the network graph.\n";
    cout << "  ══════════════════════════════════════════════════════\n";
}

// ═══════════════════════════════════════════════════════════════
//  INTERACTIVE MENU
// ═══════════════════════════════════════════════════════════════

void printMenu() {
    cout << "\n  ╔══════════════════════════════════════════╗\n";
    cout << "  ║   Social Network Analysis Tool           ║\n";
    cout << "  ╠══════════════════════════════════════════╣\n";
    cout << "  ║  1.  Add User                            ║\n";
    cout << "  ║  2.  Remove User                         ║\n";
    cout << "  ║  3.  Add Friendship                      ║\n";
    cout << "  ║  4.  Remove Friendship                   ║\n";
    cout << "  ║  5.  Display Network                     ║\n";
    cout << "  ║  6.  View User Profile                   ║\n";
    cout << "  ║  7.  BFS Traversal                       ║\n";
    cout << "  ║  8.  DFS Traversal                       ║\n";
    cout << "  ║  9.  Shortest Path (Dijkstra)            ║\n";
    cout << "  ║  10. Find Mutual Friends                 ║\n";
    cout << "  ║  11. Friend Suggestions (Top-3)          ║\n";
    cout << "  ║  12. Detect Communities                  ║\n";
    cout << "  ║  13. Save Network to File                ║\n";
    cout << "  ║  14. Load Network from File              ║\n";
    cout << "  ║  15. Export for Visualization             ║\n";
    cout << "  ║  16. Run Sample Simulation               ║\n";
    cout << "  ║  0.  Exit                                ║\n";
    cout << "  ╚══════════════════════════════════════════╝\n";
    cout << "  Enter choice: ";
}

// ═══════════════════════════════════════════════════════════════
//  MAIN
// ═══════════════════════════════════════════════════════════════

int main() {
    Graph net;
    int choice;

    while (true) {
        printMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  [!] Invalid input. Please enter a number.\n";
            continue;
        }

        string u1, u2, filename;
        int weight;

        switch (choice) {
        case 0:
            cout << "\n  Goodbye!\n";
            return 0;

        case 1:  // Add User
            cout << "  Enter username: ";
            cin >> u1;
            net.addUser(u1);
            break;

        case 2:  // Remove User
            cout << "  Enter username to remove: ";
            cin >> u1;
            net.removeUser(u1);
            break;

        case 3:  // Add Friendship
            cout << "  Enter user 1: ";
            cin >> u1;
            cout << "  Enter user 2: ";
            cin >> u2;
            cout << "  Enter weight (1-10): ";
            cin >> weight;
            net.addFriendship(u1, u2, weight);
            break;

        case 4:  // Remove Friendship
            cout << "  Enter user 1: ";
            cin >> u1;
            cout << "  Enter user 2: ";
            cin >> u2;
            net.removeFriendship(u1, u2);
            break;

        case 5:  // Display Network
            net.displayNetwork();
            break;

        case 6:  // User Profile
            cout << "  Enter username: ";
            cin >> u1;
            net.displayUserProfile(u1);
            break;

        case 7:  // BFS
            cout << "  Enter start user: ";
            cin >> u1;
            {
                vector<string> result = net.bfs(u1);
                cout << "  BFS Order: ";
                for (size_t i = 0; i < result.size(); i++) {
                    cout << result[i];
                    if (i < result.size() - 1) cout << " -> ";
                }
                cout << "\n";
            }
            break;

        case 8:  // DFS
            cout << "  Enter start user: ";
            cin >> u1;
            {
                vector<string> result = net.dfs(u1);
                cout << "  DFS Order: ";
                for (size_t i = 0; i < result.size(); i++) {
                    cout << result[i];
                    if (i < result.size() - 1) cout << " -> ";
                }
                cout << "\n";
            }
            break;

        case 9:  // Shortest Path
            cout << "  Enter source user: ";
            cin >> u1;
            cout << "  Enter destination user: ";
            cin >> u2;
            {
                pair<vector<string>, int> sp = net.shortestPath(u1, u2);
                if (sp.second >= 0) {
                    cout << "  Path: ";
                    for (size_t i = 0; i < sp.first.size(); i++) {
                        cout << sp.first[i];
                        if (i < sp.first.size() - 1) cout << " -> ";
                    }
                    cout << "\n  Total weight: " << sp.second << "\n";
                } else {
                    cout << "  No path found (users may be in different communities).\n";
                }
            }
            break;

        case 10:  // Mutual Friends
            cout << "  Enter user 1: ";
            cin >> u1;
            cout << "  Enter user 2: ";
            cin >> u2;
            {
                vector<string> mutual = net.findMutualFriends(u1, u2);
                cout << "  Mutual Friends: ";
                if (mutual.empty()) cout << "None";
                for (const auto& f : mutual) cout << f << " ";
                cout << "\n";
            }
            break;

        case 11:  // Friend Suggestions
            cout << "  Enter username: ";
            cin >> u1;
            {
                vector<pair<string, int>> suggestions = net.suggestFriends(u1, 3);
                cout << "  Top-3 Suggestions for " << u1 << ":\n";
                if (suggestions.empty()) {
                    cout << "  No suggestions available.\n";
                } else {
                    for (size_t i = 0; i < suggestions.size(); i++) {
                        cout << "  " << (i + 1) << ". " << suggestions[i].first
                             << " (" << suggestions[i].second << " mutual friend"
                             << (suggestions[i].second > 1 ? "s" : "") << ")\n";
                    }
                }
            }
            break;

        case 12:  // Community Detection
        {
            vector<vector<string>> communities = net.detectCommunities();
            cout << "  Detected " << communities.size() << " communities:\n";
            for (size_t i = 0; i < communities.size(); i++) {
                cout << "  Community " << (i + 1)
                     << " (" << communities[i].size() << " members): ";
                for (const auto& u : communities[i]) cout << u << " ";
                cout << "\n";
            }
        }
        break;

        case 13:  // Save
            cout << "  Enter filename (e.g., data/network_data.txt): ";
            cin >> filename;
            net.saveToFile(filename);
            break;

        case 14:  // Load
            cout << "  Enter filename (e.g., data/sample_network.txt): ";
            cin >> filename;
            net.loadFromFile(filename);
            break;

        case 15:  // Export
            cout << "  Enter filename (e.g., data/visualization_data.txt): ";
            cin >> filename;
            net.exportForVisualization(filename);
            break;

        case 16:  // Run Simulation
            runSimulation(net);
            break;

        default:
            cout << "  [!] Invalid choice. Please try again.\n";
            break;
        }
    }

    return 0;
}
