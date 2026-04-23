def forward_chaining(KB, count, facts, goal):
    agenda = list(facts)
    inferred = {f: False for f in facts}
    
    while agenda:
        p = agenda.pop(0)
        if p == goal: return True
        if p not in inferred or not inferred[p]:
            inferred[p] = True
            for rule_id, (premises, conclusion) in KB.items():
                if p in premises:
                    count[rule_id] -= 1
                    if count[rule_id] == 0:
                        agenda.append(conclusion)
    return False

# Solution for 1(a) 
rules_1a = {1: (['P'], 'Q'), 2: (['L', 'M'], 'P'), 3: (['A', 'B'], 'L')}
counts_1a = {1: 1, 2: 2, 3: 2}
facts_1a = ['A', 'B', 'M']
print(f"1(a) Goal Q reached: {forward_chaining(rules_1a, counts_1a, facts_1a, 'Q')}")

# Solution for 1(b)
rules_1b = {1: (['A'], 'B'), 2: (['B'], 'C'), 3: (['C'], 'D'), 4: (['D', 'E'], 'F')}
counts_1b = {1: 1, 2: 1, 3: 1, 4: 2}
facts_1b = ['A', 'E']
print(f"1(b) Goal F reached: {forward_chaining(rules_1b, counts_1b, facts_1b, 'F')}")