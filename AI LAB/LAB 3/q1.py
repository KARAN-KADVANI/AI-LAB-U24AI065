import random

class VacuumAgent:
    def __init__(self):
        
        self.rules = {
            ('A', 'dirt'): 'remove', 
            ('A', 'Clean'): 'Right',
            ('B', 'dirt'): 'remove', 
            ('B', 'Clean'): ['Right', 'Left'], 
            ('C', 'dirt'): 'remove', 
            ('C', 'Clean'): 'Left'
        }

    def act(self, location, status):
        action = self.rules.get((location, status))
        
        # Handle the random choice for Room B Clean status
        if isinstance(action, list):
            return random.choice(action)
        return action
    
def move(loc, action):
    # These checks now work because 'action' is a string
    if loc == 'A' and action == 'Right': return 'B'
    if loc == 'B' and action == 'Left':  return 'A'
    if loc == 'B' and action == 'Right': return 'C'
    if loc == 'C' and action == 'Left':  return 'B'
    return loc

def simulate_vacuum():
    rooms = {'A': 'dirt', 'B': 'dirt', 'C': 'dirt'} 
    agent = VacuumAgent()
    current_loc = 'B' 
    
    print(f"{'Step':<8} | {'Location':<10} | {'Status':<8} | {'Action':<10}")
    print("-" * 45)
    
    for i in range(8): # Increased steps to see it move through all rooms
        status = rooms[current_loc]
        action = agent.act(current_loc, status)
        
        print(f"Step {i+1:<3} | {current_loc:<10} | {status:<8} | {str(action):<10}")
        
        if action == 'remove':
            rooms[current_loc] = 'Clean'
        
        # Update location based on action string
        current_loc = move(current_loc, action)


simulate_vacuum()