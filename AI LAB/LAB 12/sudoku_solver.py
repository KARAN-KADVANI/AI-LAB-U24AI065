#Queue Class
class Queue:
    def __init__(self):
        self.items = []

    def enqueue(self, item):
        self.items.append(item)

    def dequeue(self):
        if not self.is_empty():
            return self.items.pop(0)

    def is_empty(self):
        return len(self.items) == 0


def solve_sudoku_ac3(grid_str):
    # 1. Initialize Domains
    digits = "123456789"
    rows = "ABCDEFGHI"
    cols = digits
    cells = [r + c for r in rows for c in cols]
    
    # Create domain for each cell
    domains = {s: (list(digits) if grid_str[i] == '0' else [grid_str[i]]) 
               for i, s in enumerate(cells)}
    
    # 2. Generate Neighbors (Constraints)
    def get_neighbors(s):
        r, c = s[0], s[1]
        
        # Row neighbors
        row_neigh = [r + c1 for c1 in cols if r + c1 != s]
        
        # Column neighbors
        col_neigh = [r1 + c for r1 in rows if r1 + c != s]
        
        # 3x3 box neighbors
        r_start = (rows.index(r) // 3) * 3
        c_start = (cols.index(c) // 3) * 3
        
        box_neigh = [
            rows[rs] + cols[cs]
            for rs in range(r_start, r_start + 3)
            for cs in range(c_start, c_start + 3)
            if rows[rs] + cols[cs] != s
        ]
        
        return set(row_neigh + col_neigh + box_neigh)

    all_neighbors = {s: get_neighbors(s) for s in cells}

    # Initialize user-defined queue
    queue = Queue()
    for u in cells:
        for v in all_neighbors[u]:
            queue.enqueue((u, v))
    
    # 3. AC-3 Algorithm
    removed_count = 0

    while not queue.is_empty():
        xi, xj = queue.dequeue()

        if revise(domains, xi, xj):
            removed_count += 1

            # If domain becomes empty → no solution
            if len(domains[xi]) == 0:
                return None, 0

            # Add neighbors again (propagation)
            for xk in all_neighbors[xi] - {xj}:
                queue.enqueue((xk, xi))
    
    return domains, removed_count


def revise(domains, xi, xj):
    revised = False

    for x in domains[xi][:]:
        # Constraint: xi != xj
        if all(x == y for y in domains[xj]):
            domains[xi].remove(x)
            revised = True

    return revised


# Input grid from assignment
input_grid = "000006000059000008200008000045000000003000000006003050000007000000000000000050002"

final_domains, removals = solve_sudoku_ac3(input_grid)

# Output
print(f"Total values removed: {removals}")