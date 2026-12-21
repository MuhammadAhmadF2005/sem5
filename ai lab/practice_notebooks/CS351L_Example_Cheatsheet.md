# CS351L Final Lab Exam — Example Reference Sheet (Labs 6, 7, 8, 11)

> This mirrors the kind of syntax/hint reference sheet you can expect in the exam. Use it while attempting [CS351L_Mock_Exam.ipynb](CS351L_Mock_Exam.ipynb).

---

## 1. Common Imports & Preprocessing
```python
import numpy as np
import matplotlib.pyplot as plt

from sklearn.model_selection import train_test_split, StratifiedKFold, cross_validate, learning_curve
from sklearn.preprocessing import StandardScaler
from sklearn.metrics import accuracy_score, classification_report, confusion_matrix
```

### Train/Test Split & Scaling (No Data Leakage!)
```python
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42, stratify=y
)

# ALWAYS fit scaler on X_train ONLY, then transform both
scaler = StandardScaler()
X_train_scaled = scaler.fit_transform(X_train)
X_test_scaled = scaler.transform(X_test)
```
> **Rule:** Always scale before **SVM**, **ANN/Keras**, and **K-Means**.

---

## 2. Lab 6 & 11 — Neural Networks & Backpropagation

### Matrix vs Element-wise Multiply
- `Z = W @ X + b` → Matrix multiplication (weighted sum)
- `dZ1 = dA1 * A1 * (1 - A1)` → Element-wise multiplication

### Activation Functions
| Function | Formula | Range | Typical Use |
| --- | --- | --- | --- |
| **Sigmoid** | `1 / (1 + np.exp(-z))` | (0, 1) | Binary classification output |
| **Tanh** | `np.tanh(z)` | (-1, 1) | Hidden layers (zero-centered) |
| **ReLU** | `np.maximum(0, z)` | [0, ∞) | Hidden layers (fast, default) |
| **Softmax** | $e^{z_i} / \sum e^{z_j}$ | (0, 1), sums to 1 | Multi-class output |

### Single-Neuron Backprop Step (4 Steps)
1. Forward pass: `z = w * x + b`, `a = 1 / (1 + np.exp(-z))`
2. Loss: `loss = (a - y) ** 2`
3. Backward pass (chain rule): `dL/dw = dL/da * da/dz * dz/dw`
4. Weight update: `w = w - lr * dL_dw`, `b = b - lr * dL_db`

### Keras / TensorFlow Pattern
```python
from tensorflow.keras.models import Sequential
from tensorflow.keras.layers import Dense

# Binary classification (e.g., Breast Cancer)
model = Sequential([
    Dense(16, activation="relu", input_shape=(X_train.shape[1],)),
    Dense(8, activation="relu"),
    Dense(1, activation="sigmoid"),
])
model.compile(optimizer="adam", loss="binary_crossentropy", metrics=["accuracy"])

# Multi-class classification (e.g., Iris / Wine with integer labels 0, 1, 2)
# Output layer: Dense(num_classes, activation="softmax")
# Loss: "sparse_categorical_crossentropy"

history = model.fit(X_train_scaled, y_train, epochs=30, validation_split=0.2, verbose=0)
loss, acc = model.evaluate(X_test_scaled, y_test, verbose=0)
```

---

## 3. Lab 7 — Naïve Bayes, SVM, Decision Trees
```python
from sklearn.naive_bayes import GaussianNB
from sklearn.svm import SVC
from sklearn.tree import DecisionTreeClassifier

nb = GaussianNB()
svm = SVC(kernel="rbf", C=1.0, random_state=42)       # or kernel="linear"
dt = DecisionTreeClassifier(max_depth=3, random_state=42)

# Fit, predict, evaluate
clf.fit(X_train_scaled, y_train)
y_pred = clf.predict(X_test_scaled)
print(accuracy_score(y_test, y_pred))
print(confusion_matrix(y_test, y_pred))
print(classification_report(y_test, y_pred))
```

---

## 4. Lab 8 — Debugging & Improving ML Models
```python
from sklearn.dummy import DummyClassifier

# 1. Baseline
baseline = DummyClassifier(strategy="most_frequent")
baseline.fit(X_train, y_train)
baseline_acc = accuracy_score(y_test, baseline.predict(X_test))

# 2. Cross-validation cost (neg_log_loss -> negate to get positive cost)
cv = StratifiedKFold(n_splits=5, shuffle=True, random_state=42)
results = cross_validate(
    model, X_train, y_train, cv=cv,
    scoring="neg_log_loss", return_train_score=True
)
J_train = -results["train_score"].mean()
J_cv = -results["test_score"].mean()

# 3. Learning Curves
train_sizes, train_scores, val_scores = learning_curve(
    model, X_train, y_train, cv=cv, scoring="neg_log_loss",
    train_sizes=np.linspace(0.2, 1.0, 5)
)
train_cost = -train_scores.mean(axis=1)
val_cost = -val_scores.mean(axis=1)
```

---

## 5. Lab 11 — Unsupervised Learning (K-Means & Elbow Method)
```python
from sklearn.cluster import KMeans
from sklearn.decomposition import PCA

# K-Means
kmeans = KMeans(n_clusters=3, n_init=10, random_state=42)
labels = kmeans.fit_predict(X_scaled)
centers = kmeans.cluster_centers_
inertia = kmeans.inertia_

# Elbow Method
inertias = []
for k in range(1, 9):
    km = KMeans(n_clusters=k, n_init=10, random_state=42).fit(X_scaled)
    inertias.append(km.inertia_)
plt.plot(range(1, 9), inertias, marker="o")

# PCA (optional)
pca = PCA(n_components=2)
X_2d = pca.fit_transform(X_scaled)
print(pca.explained_variance_ratio_)
```

---

## 6. Quick Interpretation Cheat Table (Easy Marks!)
| Observation | Diagnosis | What to do next |
| --- | --- | --- |
| High `J_train` **and** high `J_cv` (small gap) | **High bias (underfitting)** | Increase model complexity (deeper tree, more neurons), add features |
| Low `J_train` **and** high `J_cv` (large gap) | **High variance (overfitting)** | More training data, simpler model (`max_depth` lower), regularization |
| Low `J_train` **and** low `J_cv` | **Good fit** | Ready for final evaluation on untouched test set |
| SVM accuracy jumps after `StandardScaler` | Distance/margin sensitive to feature scale | Always scale features before SVM |
| Learning rate `lr` too small / too large | Too slow to converge / overshoots & diverges | Tune `lr` to a moderate value |
| Elbow curve drops sharply then flattens at `K` | Diminishing returns past `K` | Choose the elbow `K` as number of clusters |
