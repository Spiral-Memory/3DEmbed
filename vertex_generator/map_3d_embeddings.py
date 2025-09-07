import torch
import numpy as np
import matplotlib.pyplot as plt
from sklearn.manifold import TSNE
import umap

# Load your embeddings
embeddings_dict = torch.load("face_embeddings.pt", weights_only=True)

# Prepare data for dimensionality reduction
X = []
labels = []

for person, embeddings in embeddings_dict.items():
    for emb in embeddings:
        X.append(emb.numpy())  # convert tensor to numpy array
        labels.append(person)

X = np.array(X)

# --- t-SNE 3D ---
tsne = TSNE(n_components=3, perplexity=2, random_state=42)
X_tsne = tsne.fit_transform(X)

# --- UMAP 3D ---
umap_reducer = umap.UMAP(n_components=3, random_state=42)
X_umap = umap_reducer.fit_transform(X)

# Visualization function
def plot_3d(X_3d, labels, title="3D Embeddings"):
    from mpl_toolkits.mplot3d import Axes3D
    fig = plt.figure(figsize=(10,7))
    ax = fig.add_subplot(111, projection='3d')
    
    people = list(set(labels))
    colors = plt.cm.tab10.colors
    
    for i, person in enumerate(people):
        indices = [j for j, l in enumerate(labels) if l == person]
        ax.scatter(X_3d[indices, 0], X_3d[indices, 1], X_3d[indices, 2],
                   label=person, s=60, color=colors[i % len(colors)])
    
    ax.set_title(title)
    ax.legend()
    plt.show()

# Plot t-SNE
# plot_3d(X_tsne, labels, title="t-SNE 3D Embeddings")

# Plot UMAP
for coords, label in zip(X_umap, labels):
    print(f"Person: {label}, Coordinates: {coords}")
plot_3d(X_umap, labels, title="UMAP 3D Embeddings")


# Person: Sagar, Coordinates: [ 3.122443  15.430913   5.5146723]
# Person: Sagar, Coordinates: [ 3.4543374 15.452851   6.047774 ]
# Person: Sagar, Coordinates: [ 3.402715 14.851722  5.776669]
# Person: Sagar, Coordinates: [ 2.8322334 15.124871   6.0593295]
# Person: Sagar, Coordinates: [ 2.4062233 14.372879   5.148    ]
# Person: Zishan, Coordinates: [ 2.5067728 15.474681   4.69557  ]
# Person: Zishan, Coordinates: [ 2.5835288 15.972144   4.9559913]
# Person: Zishan, Coordinates: [ 3.147036  15.71711    4.7098475]
# Person: Zishan, Coordinates: [ 2.6927898 14.339975   4.686185 ]
# Person: Zishan, Coordinates: [ 2.714761  15.616349   4.2114134]
# Person: Vatsal, Coordinates: [ 3.5396562 13.774856   4.978505 ]
# Person: Vatsal, Coordinates: [ 3.5924346 13.467845   4.4449863]
# Person: Vatsal, Coordinates: [ 3.8969135 13.51127    5.428962 ]
# Person: Vatsal, Coordinates: [ 3.6481771 13.078087   4.982453 ]
# Person: Vatsal, Coordinates: [ 3.1734028 13.187743   4.9110465]
# Person: Yogesh, Coordinates: [ 4.8276944 15.491402   5.0982137]
# Person: Yogesh, Coordinates: [ 4.603001  15.751807   5.5547123]
# Person: Yogesh, Coordinates: [ 4.394741  15.194863   5.3542852]
# Person: Yogesh, Coordinates: [ 4.6704125 15.213437   5.953021 ]
# Person: Yogesh, Coordinates: [ 5.1170797 15.020179   5.5017347]
