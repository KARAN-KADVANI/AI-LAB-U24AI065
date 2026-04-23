import random

class RailwayReflexAgent:
    def __init__(self):

        # The Rule Table (Condition-Action Mapping)
        # Key: (Emergency, Obstacle, Train_Detected) 
        # Value: (Gate, Hooter, Signal)
        
        self.rules = {
            # Highest Priority: Emergencies or Obstacles (Safety First)
            (True, False, False): ("Raise", "On", "Red"),   # Manual Emergency only
            (False, True, False): ("Raise", "On", "Red"),   # Obstacle only
            (True, True, True):   ("Raise", "On", "Red"),   # Combined Emergency
            
            # Normal Operations
            (False, False, True):  ("Lower", "On", "Green"), # Train coming, track clear
            (False, False, False): ("Raise", "Off", "Green") # Idle/Clear highway
        }

    def act(self, emergency, obstacle, train_in, train_out):
        # 1. Process Raw Sensors into simplified boolean percepts
        is_emergency = (emergency == "Active")
        is_obstacle = (obstacle == "Blocked")
        is_train = (train_in == "Detected" or train_out == "Detected")
        
        # 2. Look up the rule in the dictionary
        # Default to Emergency Stop (Red) if the specific combination isn't found
        percept = (is_emergency, is_obstacle, is_train)
        action = self.rules.get(percept, ("Raise", "On", "Red"))
        return action

def simulate_railway():
    agent = RailwayReflexAgent()
    
    # Pre-defined scenarios to test priorities
    test_scenarios = [
        ("Neutral", "Clear", "Detected", "NotDetected"),   # Case 1: Normal Train
        ("Neutral", "Blocked", "Detected", "NotDetected"), # Case 2: Train + Obstacle (Should be Red!)
        ("Active", "Clear", "NotDetected", "NotDetected"), # Case 3: Manual Emergency
        ("Neutral", "Clear", "NotDetected", "NotDetected") # Case 4: Idle
    ]

    print("Emergency\tObstacle\tTrain_In\tAction (Gate, Hooter, Signal)")
    print("-" * 80)

    for em, obs, tin, tout in test_scenarios:
        action = agent.act(em, obs, tin, tout)
        print(f"{em}\t\t{obs}\t\t{tin}\t\t{action}")


simulate_railway()c