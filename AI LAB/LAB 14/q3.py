def resolve(ci, cj):
    
    for di in ci:
        for dj in cj:
            # Check for complementary literals
            if di == ('NOT', dj) or dj == ('NOT', di):
                # Construct the resolvent
                res = (ci - {di}) | (cj - {dj})
                return res
    return None

def resolution_search(clauses):
   
    # Use a list to store clauses; frozenset makes clauses hashable for comparison
    clauses = list(clauses)
    new = set()
    
    while True:
        # Check all possible pairs of clauses
        n = len(clauses)
        pairs = [(clauses[i], clauses[j]) for i in range(n) for j in range(i+1, n)]
        
        for (ci, cj) in pairs:
            resolvent = resolve(ci, cj)
            
            if resolvent is not None:
                # If resolvent is an empty set, we found a contradiction (Goal reached)
                if len(resolvent) == 0:
                    return True 
                new.add(frozenset(resolvent))
        
        # If no new clauses were derived, the goal is not entailed
        if new.issubset(set(clauses)):
            return False
            
        # Add the newly discovered clauses to our knowledge base
        for c in new:
            if c not in clauses:
                clauses.append(c)

# PART A 
# KB: {P v Q}, {~P v R}, {~Q v S}, {~R v ~S} | Goal: S
# Clauses including negated conclusion (~S)
clauses_3a = [
    frozenset(['P', 'Q']), 
    frozenset([('NOT', 'P'), 'R']), 
    frozenset([('NOT', 'Q'), 'S']), 
    frozenset([('NOT', 'R'), ('NOT', 'S')]),
    frozenset([('NOT', 'S')]) # Negated Goal
]

#  PART B  
# KB: {~P v Q}, {~Q v R}, {~S v R}, {P} | Goal: S
# Clauses including negated conclusion (~S)
clauses_3b = [
    frozenset([('NOT', 'P'), 'Q']),
    frozenset([('NOT', 'Q'), 'R']),
    frozenset([('NOT', 'S'), 'R']),
    frozenset(['P']),
    frozenset([('NOT', 'S')]) # Negated Goal
]

# Execution and Results
print("RESOLUTION RESULTS:")
print("-" * 35)
result_a = resolution_search(clauses_3a)
print(f"Question 3(a): {'Contradiction Found (S is True)' if result_a else 'Failed'}")

result_b = resolution_search(clauses_3b)
print(f"Question 3(b): {'Contradiction Found (S is True)' if result_b else 'Failed'}")