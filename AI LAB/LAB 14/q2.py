def backward_chaining(KB, facts, goal, visited):
    if goal in facts: return True
    if goal in visited: return False # Cycle detection
    visited.add(goal)
    
    for premises, conclusion in KB:
        if conclusion == goal:
            # Prove ALL premises for the rule to fire
            if all(backward_chaining(KB, facts, p, visited) for p in premises):
                return True
    return False

# Solution for 2(a) 
kb_2a = [(['P'], 'Q'), (['R'], 'Q'), (['A'], 'P'), (['B'], 'R')]
facts_2a = ['A', 'B']
print(f"2(a) Goal Q proven: {backward_chaining(kb_2a, facts_2a, 'Q', set())}")

# Solution for 2(b) 
kb_2b = [(['A'], 'B'), (['B', 'C'], 'D'), (['E'], 'C')]
facts_2b = ['A', 'E']
print(f"2(b) Goal D proven: {backward_chaining(kb_2b, facts_2b, 'D', set())}")