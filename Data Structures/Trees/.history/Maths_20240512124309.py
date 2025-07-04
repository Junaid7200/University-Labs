import numpy as np

# Sample centered fruit data (replace with your actual data)
centered_size = np.array([-8,  5, -7, 10,  0])
centered_weight = np.array([-850, -890,  790, 3990, -710])

# Stack data into a single matrix (each row represents a fruit)
data = np.stack((centered_size, centered_weight), axis=1)

# Calculate the covariance matrix
covariance_matrix = np.cov(data.T)  # .T for transpose

print("Covariance Matrix:")
print(covariance_matrix)

# Function to find eigenvalues and eigenvectors (using NumPy)
def calculate_eigenvalues_eigenvectors(matrix):
  """
  This function calculates the eigenvalues and eigenvectors of a matrix.

  Args:
      matrix: A numpy array representing the matrix.

  Returns:
      A tuple containing two numpy arrays:
          - eigenvalues: An array of eigenvalues.
          - eigenvectors: An array of eigenvectors (one for each eigenvalue).
  """
  eigenvalues, eigenvectors = np.linalg.eig(matrix)
  return eigenvalues, eigenvectors

# Calculate eigenvalues and eigenvectors
eigenvalues, eigenvectors = calculate_eigenvalues_eigenvectors(covariance_matrix)

print("\nEigenvalues:")
print(eigenvalues)

print("\nEigenvectors:")
print(eigenvectors)

# Sort eigenvalues and eigenvectors in descending order by eigenvalue
sorted_index = np.argsort(eigenvalues)[::-1]  # Descending order
eigenvalues = eigenvalues[sorted_index]
eigenvectors = eigenvectors[:, sorted_index]

print("\nSorted Eigenvalues (descending order):")
print(eigenvalues)

print("\nSorted Eigenvectors (corresponding to sorted eigenvalues):")
print(eigenvectors)

# Choose the number of principal components (e.g., 1 for most important direction)
num_components = 1

# Select the top 'num_components' eigenvectors (representing principal components)
principal_components = eigenvectors[:, :num_components]

print("\nTop", num_components, "Principal Components:")
print(principal_components)





import numpy as np

# Sample fruit data (replace with your actual data)
size = np.array([7, 20, 8, 25, 15])  # cm
weight = np.array([150, 120, 180, 5000, 300])  # g

# Calculate means for centering
mean_size = np.mean(size)
mean_weight = np.mean(weight)

# Centering the data (subtract mean from each value)
centered_size = size - mean_size
centered_weight = weight - mean_weight

print("Centered Size:", centered_size)
print("Centered Weight:", centered_weight)

# Stack data into a single matrix (each row represents a fruit)
data = np.stack((centered_size, centered_weight), axis=1)

# ... Rest of the PCA code as before (refer to previous explanation)
