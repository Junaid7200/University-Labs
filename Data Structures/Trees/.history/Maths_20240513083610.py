import numpy as np
import matplotlib.pyplot as plt

# Sample fruit data (replace with your actual data)
size = np.array([7, 20, 8, 25, 15])  # cm
weight = np.array([150, 120, 180, 5000, 300])  # g

# Calculate means for centering
mean_size = np.mean(size)
mean_weight = np.mean(weight)

# Centering the data (subtract mean from each value)
centered_size = size - mean_size
centered_weight = weight - mean_weight

# Stack data into a single matrix (each row represents a fruit)
data = np.stack((centered_size, centered_weight), axis=1)

# Calculate the covariance matrix
covariance_matrix = np.cov(data.T)  # .T for transpose

# Function to find eigenvalues and eigenvectors (using NumPy)
def calculate_eigenvalues_eigenvectors(matrix):
    eigenvalues, eigenvectors = np.linalg.eig(matrix)
    return eigenvalues, eigenvectors

# Calculate eigenvalues and eigenvectors
eigenvalues, eigenvectors = calculate_eigenvalues_eigenvectors(covariance_matrix)

# Sort eigenvalues and eigenvectors in descending order by eigenvalue
sorted_index = np.argsort(eigenvalues)[::-1]  # Descending order
eigenvalues = eigenvalues[sorted_index]
eigenvectors = eigenvectors[:, sorted_index]

# Choose the number of principal components (e.g., 1 for most important direction)
num_components = 1

# Select the top 'num_components' eigenvectors (representing principal components)
principal_components = eigenvectors[:, :num_components]

# Plot original data points
plt.figure(figsize=(8, 6))
plt.scatter(centered_size, centered_weight, color='blue', label='Original Data')

# Plot principal component
plt.plot([0, principal_components[0, 0]*max(centered_size)], [0, principal_components[1, 0]*max(centered_weight)],
         color='red', linewidth=2, label='Principal Component')

plt.xlabel('Centered Size')
plt.ylabel('Centered Weight')
plt.title('PCA: Dimensionality Reduction and Visualization')
plt.legend()
plt.grid(True)
plt.show()
