import numpy as np
import matplotlib.pyplot as plt

# Sample fruit data (replace with your actual data)
size = np.array([7, 20, 8, 25, 15])  # cm
weight = np.array([150, 120, 180, 5000, 300])  # g

# Calculate means for centering
mean_size = np.mean(size)
mean_weight = np.mean(weight)

# Original data (uncentered)
original_size = size
original_weight = weight

# Centered data
centered_size = size - mean_size
centered_weight = weight - mean_weight

# Stack data into a single matrix (each row represents a fruit)
data = np.stack((centered_size, centered_weight), axis=1)

# Calculate the covariance matrix
covariance_matrix = np.cov(data.T)  # .T for transpose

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

# Sort eigenvalues and eigenvectors in descending order by eigenvalue
sorted_index = np.argsort(eigenvalues)[::-1]  # Descending order
eigenvalues = eigenvalues[sorted_index]
eigenvectors = eigenvectors[:, sorted_index]

# Choose the number of principal components (e.g., 1 for most important direction)
num_components = 1

# Select the top 'num_components' eigenvectors (representing principal components)
principal_components = eigenvectors[:, :num_components]

# Create the plot
plt.figure(figsize=(18, 6))

# Subplot 1: Original data
plt.subplot(1, 3, 1)
plt.scatter(original_size, original_weight, color='blue', label='Original Data')
for i, (x, y) in enumerate(zip(original_size, original_weight)):
    plt.text(x, y, f'({x}, {y})', ha='center', va='bottom')
plt.xlabel('Original Size')
plt.ylabel('Original Weight')
plt.title('Original Data')
plt.legend()
plt.grid(True)

# Subplot 2: Centered data
plt.subplot(1, 3, 2)
plt.scatter(centered_size, centered_weight, color='blue', label='Centered Data')
for i, (x, y) in enumerate(zip(centered_size, centered_weight)):
    plt.text(x, y, f'({x}, {y})', ha='center', va='bottom')
plt.xlabel('Centered Size')
plt.ylabel('Centered Weight')
plt.title('Centered Data')
plt.legend()
plt.grid(True)

# Subplot 3: Centered data with principal component
plt.subplot(1, 3, 3)
plt.scatter(centered_size, centered_weight, color='blue', label='Centered Data')
plt.plot([0, principal_components[0, 0]*max(centered_size)], [0, principal_components[1, 0]*max(centered_weight)],
        color='red', linewidth=2, label='Principal Component')
for i, (x, y) in enumerate(zip(centered_size, centered_weight)):
    plt.text(x, y, f'({x}, {y})', ha='center', va='bottom')
plt.xlabel('Centered Size')
plt.ylabel('Centered Weight')
plt.title('Centered Data with Principal Component')
plt.legend()
plt.grid(True)

# Adjust overall plot layout
plt.tight_layout()
plt.show()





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

# Calculate the covariance matrix
covariance_matrix = np.cov(data.T)  # .T for transpose

print("\nCovariance Matrix:")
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

# Covariance matrix
covariance_matrix = np.array([[68.5, 352.5],
                            [352.5, 331503.75]])

# Calculate eigenvalues and eigenvectors
eigenvalues, eigenvectors = np.linalg.eig(covariance_matrix)

print("Eigenvalues:")
print(eigenvalues)

print("\nEigenvectors:")
print(eigenvectors)






# Original graph
import numpy as np
import matplotlib.pyplot as plt

# Sample fruit data (replace with your actual data)
size = np.array([7, 20, 8, 25, 15])  # cm
weight = np.array([150, 120, 180, 5000, 300])  # g

# Create the plot
plt.figure(figsize=(10, 6))  # Adjusted size for the original graph

# Original data (uncentered)
original_size = size
original_weight = weight

# Subplot 1: Original data
plt.scatter(original_size, original_weight, color='blue', label='Original Data')
# Annotate original data points with x, y values
for i, (x, y) in enumerate(zip(original_size, original_weight)):
    plt.text(x, y, f'({x}, {y})', ha='center', va='bottom')  # Annotation position
plt.xlabel('Original Size')
plt.ylabel('Original Weight')
plt.title('Original Data')
plt.legend()
plt.grid(True)

# Show the plot
plt.tight_layout()
plt.show()










# centered graphs
import numpy as np
import matplotlib.pyplot as plt

# Sample fruit data (replace with your actual data)
size = np.array([7, 20, 8, 25, 15])  # cm
weight = np.array([150, 120, 180, 5000, 300])  # g

# Calculate means for centering
mean_size = np.mean(size)
mean_weight = np.mean(weight)

# Centered data
centered_size = size - mean_size
centered_weight = weight - mean_weight

# Create the plot
plt.figure(figsize=(10, 6))  # Adjusted size for the centered graph

# Subplot 1: Centered data
plt.scatter(centered_size, centered_weight, color='blue', label='Centered Data')
# Annotate centered data points with x, y values
for i, (x, y) in enumerate(zip(centered_size, centered_weight)):
    plt.text(x, y + 50, f'({x}, {y})', ha='center', va='bottom')  # Adjusted annotation position
plt.xlabel('Centered Size')
plt.ylabel('Centered Weight')
plt.title('Centered Data')
plt.legend()
plt.grid(True)

# Show the plot
plt.tight_layout()
plt.show()
