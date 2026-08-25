"""
Social Network Visualization Script
Reads the exported edge list and renders the graph with community-colored nodes.
"""
import networkx as nx
import matplotlib.pyplot as plt

def main():
    G = nx.Graph()

    # Read edge list exported by the C++ program
    try:
        with open("data/visualization_data.txt", "r") as f:
            for line in f:
                parts = line.strip().split()
                if len(parts) == 3:
                    u, v, w = parts[0], parts[1], int(parts[2])
                    G.add_edge(u, v, weight=w)
    except FileNotFoundError:
        print("Error: 'data/visualization_data.txt' not found.")
        print("Run the C++ program first and export the network (option 15 or 16).")
        return

    if G.number_of_nodes() == 0:
        print("No data to visualize.")
        return

    # Detect communities (connected components) for color coding
    communities = list(nx.connected_components(G))
    palette = ['#FF6B6B', '#4ECDC4', '#45B7D1', '#96CEB4',
               '#FFEAA7', '#DDA0DD', '#98D8C8', '#F7DC6F']
    color_map = {}
    for i, community in enumerate(communities):
        for node in community:
            color_map[node] = palette[i % len(palette)]

    node_colors = [color_map.get(node, '#CCCCCC') for node in G.nodes()]

    # Draw
    pos = nx.spring_layout(G, k=2, iterations=50, seed=42)
    plt.figure(figsize=(12, 8))

    nx.draw_networkx_nodes(G, pos, node_color=node_colors,
                           node_size=2500, edgecolors='black', linewidths=2)
    nx.draw_networkx_labels(G, pos, font_size=11, font_weight='bold')
    nx.draw_networkx_edges(G, pos, width=2, alpha=0.6, edge_color='gray')

    edge_labels = nx.get_edge_attributes(G, 'weight')
    nx.draw_networkx_edge_labels(G, pos, edge_labels=edge_labels, font_size=9)

    plt.title("Social Network Graph (Colors = Communities)", fontsize=14, fontweight='bold')
    plt.axis('off')
    plt.tight_layout()
    plt.savefig("data/network_graph.png", dpi=150, bbox_inches='tight')
    print("Graph saved to 'data/network_graph.png'")
    plt.show()

if __name__ == "__main__":
    main()
