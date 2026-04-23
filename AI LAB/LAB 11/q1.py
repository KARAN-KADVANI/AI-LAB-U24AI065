def is_safe(node, color, assignment, neighbors):
    for neighbor in neighbors.get(node, []):
        if neighbor in assignment and assignment[neighbor] == color:
            return False
    return True

def map_coloring(node_idx, nodes, colors, assignment, neighbors):
    if node_idx == len(nodes):
        return assignment

    node = nodes[node_idx]
    for color in colors:
        if is_safe(node, color, assignment, neighbors):
            assignment[node] = color
            result = map_coloring(node_idx + 1, nodes, colors, assignment, neighbors)
            if result: return result
            del assignment[node] # Backtrack
    return None

# District Adjacency List (Partial based on your map)
districts = ["Ahmedabad", "Surendranagar", "Rajkot", "Surat", "Navsari", "Anand", "Vadodara"]
adj = {
    "Ahmedabad": ["Surendranagar", "Anand", "Vadodara"],
    "Surendranagar": ["Ahmedabad", "Rajkot"],
    "Anand": ["Ahmedabad", "Vadodara"],
    "Surat": ["Navsari", "Bharuch"],
    "Navsari": ["Surat", "Valsad"]
}

colors = ["Red", "Green", "Blue", "Yellow"]
solution = map_coloring(0, districts, colors, {}, adj)
print("Map Coloring Solution:", solution)