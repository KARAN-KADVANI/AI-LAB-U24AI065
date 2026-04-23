def is_goal(state):
    loc, A, B = state
    return A == "Clean" and B == "Clean"


def results(state, action):
    loc, A, B = state
    res = []

    if action == "Suck":
        if loc == "A":
            if A == "Dirty":
                res.append(("A", "Clean", B))
                res.append(("A", "Clean", "Clean"))
            else:
                res.append(("A", "Clean", B))
                res.append(("A", "Dirty", B))
        else:
            if B == "Dirty":
                res.append(("B", A, "Clean"))
                res.append(("B", "Clean", "Clean"))
            else:
                res.append(("B", A, "Clean"))
                res.append(("B", A, "Dirty"))

    elif action == "Left":
        res.append(("A", A, B))

    elif action == "Right":
        res.append(("B", A, B))

    return res


def actions(state):
    return ["Suck", "Left", "Right"]


def and_or_search(state, path):
    if is_goal(state):
        return []

    if state in path:
        return None

    for action in actions(state):
        result_states = results(state, action)

        plans = []
        success = True

        for s in result_states:
            subplan = and_or_search(s, path + [state])
            if subplan is None:
                success = False
                break
            plans.append(subplan)

        if success:
            return [action, plans]

    return None


start = ("A", "Dirty", "Dirty")

plan = and_or_search(start, [])

print("Plan:")
print(plan)