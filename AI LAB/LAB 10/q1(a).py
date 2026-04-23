import numpy as np

data = []
# Fixed: Use default split() to handle spaces/tabs/newlines automatically
with open("cities.csv") as f:
    for line in f:
        row = line.strip()
        if row:
            # .split() without arguments handles any whitespace
            x, y = map(float, row.replace(',', ' ').split()) 
            data.append([x, y])

data = np.array(data)

# Initialization: Pick first 3 unique points
centers = data[:3].copy().astype(float)
alpha = 0.05  # Learning rate

# Optimization loop
for _ in range(50): # Increased epochs for better convergence
    clusters = [[], [], []]
    
    # 1. Assignment Step (Voronoi Partitioning)
    for point in data:
        d = [np.linalg.norm(point - c) for c in centers]
        idx = np.argmin(d)
        clusters[idx].append(point)

    # 2. Update Step (Gradient Descent)
    for i in range(3):
        if len(clusters[i]) > 0:
            points_in_cluster = np.array(clusters[i])
            # The derivative of sum((c - p)^2) is sum(2 * (c - p))
            grad = np.sum(2 * (centers[i] - points_in_cluster), axis=0)
            
            # Update the center by moving against the average gradient
            centers[i] = centers[i] - alpha * (grad / len(clusters[i]))

print("Final Optimized Airport Centers:")
print(centers)

# Final SSD calculation for your report
ssd = 0
for i in range(3):
    for p in clusters[i]:
        ssd += np.sum((p - centers[i])**2)
print(f"\nTotal Sum of Squared Distances (SSD): {ssd:.4f}")