def railway_agent(emergency, train_in, train_out, obstacle):
    # Priority 1: Manual Emergency
    # If the station master pulls the lever, safety is the only concern.
    if emergency == "Active":
        return ("Raise", "On", "Red")

    # Priority 2: Obstacle Detected (The "Yellow Box")
    # If a vehicle is stuck, we MUST stop the train and keep gates open for escape.
    if obstacle == "Blocked":
        return ("Raise", "On", "Red")

    # Priority 3: Train detected (Normal Operation)
    # If tracks are clear and a train is coming, lower the gates safely.
    if train_in == "Detected" or train_out == "Detected":
        return ("Lower", "On", "Green")

    # Priority 4: Normal / Default
    # No trains and no emergencies: keep the highway open.
    return ("Raise", "Off", "Green")

# --- Interactive Simulation Loop ---

# Get the number of test cases the user wants to enter
steps = int(input("Enter number of percepts to test: "))

print("\nPercepts Input Order: Emergency, Train_In, Train_Out, Obstacle")
print("Action Output Format: (Gate, Hooter, Signal)")
print("-" * 85)

for i in range(steps):
    print(f"\n--- Test Case {i+1} ---")
    emergency = input("Manual Emergency (Active/Neutral): ")
    train_in = input("Train Inbound (Detected/NotDetected): ")
    train_out = input("Train Outbound (Detected/NotDetected): ")
    obstacle = input("Obstacle Sensor (Blocked/Clear): ")

    # Calculate the action based on priorities
    action = railway_agent(emergency, train_in, train_out, obstacle)
    
    # Display the result formatted nicely
    print(f"\nRESULT for Case {i+1}:")
    print(f"Percepts: ({emergency}, {train_in}, {train_out}, {obstacle})")
    print(f"Action:   {action}")
    print("-" * 85)