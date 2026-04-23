# Queue Class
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


def ac3_scheduling():
    teams = ['P1', 'P2', 'P3', 'P4', 'P5', 'P6']
    rooms = ['R1', 'R2', 'R3']
    domains = {t: list(rooms) for t in teams}
    
    # Constraint: P1 fixed to R1
    domains['P1'] = ['R1']

    neighbors = {
        'P1': ['P2', 'P3', 'P6'],
        'P2': ['P1', 'P3', 'P4'],
        'P3': ['P1', 'P2', 'P5'],
        'P4': ['P2', 'P6'],
        'P5': ['P3', 'P6'],
        'P6': ['P1', 'P4', 'P5']
    }

    # Initialize user-defined queue
    queue = Queue()
    for u in neighbors:
        for v in neighbors[u]:
            queue.enqueue((u, v))

    def revise(xi, xj):
        revised = False
        for x in domains[xi][:]:
            if all(x == y for y in domains[xj]):
                domains[xi].remove(x)
                revised = True
        return revised

    print("Step-by-Step Trace (First 5 Reductions): ")
    reductions = 0

    while not queue.is_empty():
        xi, xj = queue.dequeue()

        if revise(xi, xj):
            reductions += 1
            if reductions <= 5:
                print(f"Reduction {reductions}: Arc ({xi}, {xj}) revised. {xi} domain: {domains[xi]}")

            for xk in neighbors[xi]:
                if xk != xj:
                    queue.enqueue((xk, xi))

    return domains


final_domains = ac3_scheduling()
print("\nFinal Consistent Domains:", final_domains)