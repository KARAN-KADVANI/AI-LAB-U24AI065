import numpy as np

data = []

with open("cities.csv") as f:
    for line in f:
        x, y = map(float, line.split())
        data.append([x, y])

data = np.array(data)

centers = data[:3].astype(float)

for _ in range(10):
    clusters = [[], [], []]

    for point in data:
        d = [np.linalg.norm(point - c) for c in centers]
        idx = np.argmin(d)
        clusters[idx].append(point)

    for i in range(3):
        if len(clusters[i]) > 0:
            centers[i] = np.mean(clusters[i], axis=0)

print("Newton Method Centers:")
print(centers)

ssd_newton = 0
for i in range(3):
    for p in clusters[i]:
        ssd_newton += np.sum((p - centers[i])**2)

print("SSD (Newton):", ssd_newton)