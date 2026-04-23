import random

def vacuum_agent(location, status):
    if status == "Dirt":
        return "Remove"
    if location == "A":
        return "Move Right"
    if location == "C":
        return "Move Left"

    if location == "B":
        return random.choice(["Move Left", "Move Right"])

steps = int(input("Enter number of percepts: "))
print("\nPercept\t\tAction")
print("------------------------------")
for _ in range(steps):
    location = input("Enter Location (A/B/C): ")
    status = input("Enter Status (Dirt/No Dirt): ")
    action = vacuum_agent(location, status)
    print(f"({location}, {status})\t{action}")