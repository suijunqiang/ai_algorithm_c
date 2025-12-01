# ai_algorithm_c: Pure C Neural Network Library

A high-performance, dependency-free neural network algorithm library implemented entirely in **standard C11**. Designed to balance educational clarity and production-grade efficiency, this project eliminates external dependencies and complex abstractions to deliver a lightweight, portable solution for AI/ML applications—from embedded systems to desktop environments.

## Project Overview

This open-source initiative was born from two core motivations:

1. **Educational Empowerment**: Demystify neural network fundamentals by exposing raw, readable C code—no hidden frameworks or OOP layers. Ideal for learners to grasp the math (e.g., backpropagation, convolution) and logic behind AI algorithms.

2. **Efficient Portability**: Leverage C’s minimal overhead, memory control, and cross-compiler compatibility to build an algorithm library that outperforms abstraction-heavy alternatives, especially on resource-constrained hardware.

## Contribution Guidelines

We warmly welcome developers, AI enthusiasts, and learners to collaborate! Whether you want to:

- Deepen your understanding of neural networks through hands-on C implementation,

- Optimize existing algorithms for speed/memory,

- Contribute new architectures or utility functions,

- Fix bugs or improve documentation,

your contributions are invaluable. To get started:

1. Fork the repository

2. Create a feature branch (`git checkout -b feature/your-feature`)

3. Commit your changes (`git commit -m 'Add X functionality'`)

4. Open a Pull Request with a clear description of your work

Feel free to open issues for bug reports, feature requests, or technical discussions—let’s build something impactful together!

## Feature Status

### ✅ Completed Features

- **Foundational Math Utilities**

- Vector/matrix operations (creation, destruction, dot product, element-wise arithmetic)

- 2D convolution (valid/same padding, configurable stride)

- Basic linear algebra helpers (scalar multiplication, matrix transpose)

- **Core Neural Network Primitives**

- Activation functions: ReLU, Sigmoid, Softmax, Tanh

- Loss functions: Mean Squared Error (MSE), Categorical Cross-Entropy

- Safe memory management (error-checked allocation/free to prevent leaks)

- **Multi-Layer Perceptron (MLP)**

- Dense (fully connected) layers with configurable input/output dimensions

- Forward propagation with activation integration

- Backward propagation (gradient descent for weight/bias updates)

- End-to-end MLP training/inference pipeline

- **Example Applications**

- MLP for XOR problem (validation of core logic)

- Simple regression task demo

### 🚧 Roadmap (Upcoming Features)

- **Convolutional Neural Network (CNN)**

- Convolutional layers (multi-channel input/output, configurable kernels)

- Max/Average pooling layers

- Flatten layer (bridge between spatial and dense layers)

- Batch normalization for training stability

- MNIST/CIFAR-10 image classification examples

- **Transformer Architecture**

- Scaled dot-product self-attention

- Multi-head attention mechanism

- Position-wise feed-forward networks

- Positional encoding (sinusoidal/learnable)

- Sequence classification/regression demos

- **Optimization Enhancements**

- Advanced optimizers: Adam, RMSProp, SGD with momentum

- Learning rate scheduling (step decay, cosine annealing)

- Regularization (L1/L2, dropout)

- **Utility & Tooling**

- Dataset loaders (MNIST, CIFAR-10, custom CSV)

- Model serialization (save/load weights to/from binary files)

- Performance profiling (execution time, memory usage metrics)

- Cross-platform build scripts (Windows/Linux/macOS)

- **Embedded & Edge Support**

- Memory-optimized versions of core algorithms

- Compilation guides for microcontrollers (STM32, Arduino)

- Low-precision arithmetic support (fixed-point for resource-constrained devices)

## Key Advantages of Pure C

- **Zero Dependencies**: Runs on any system with a standard C compiler (GCC ≥ 7.0, Clang ≥ 6.0, or MSVC ≥ 2019)—no BLAS, GPU frameworks, or C++ runtime required.

- **Ultra-Lightweight**: Minimal memory footprint (no unnecessary abstractions) makes it ideal for embedded/IoT devices.

- **Transparent & Learnable**: Every algorithm is implemented with readable, annotated code—perfect for understanding "how neural networks really work."

- **High Performance**: Direct memory control and lack of runtime overhead deliver faster inference/training compared to interpreted or abstraction-heavy libraries.

- **Universal Portability**: Compiles and runs seamlessly on desktops, servers, microcontrollers, and edge devices without modification.

## Getting Started

### Prerequisites

- A standard C compiler (GCC ≥ 7.0, Clang ≥ 6.0, or MSVC ≥ 2019)

- Make (for build automation) or CMake (optional, for cross-platform builds)

### Build & Run Examples

1. Clone the repository:

`Bash     
git clone https://github.com/suijunqiang/ai_algorithm_c.git     
cd ai_algorithm_c     `

1. Compile the project using Make:

```
make all     `

```
1. Run the MLP XOR example:

```
./bin/mlp_xor_demo     `

```
### Usage Example (MLP)

```C

#include "mlp/mlp.h"
#include "common/activations.h"
#include "common/loss.h"

int main() {
    // Initialize MLP: 2 input → 4 hidden → 1 output
    MLP mlp;
    mlp_init(&mlp, 3); // 3 layers (input + hidden + output)
    mlp_add_layer(&mlp, 2, 4, relu_forward); // Input → Hidden (ReLU)
    mlp_add_layer(&mlp, 4, 1, sigmoid_forward); // Hidden → Output (Sigmoid)

    // Training data (XOR problem)
    float inputs[4][2] = {{0,0}, {0,1}, {1,0}, {1,1}};
    float targets[4][1] = {{0}, {1}, {1}, {0}};

    // Train the MLP
    mlp_train(&mlp, inputs, targets, 4, 10000, 0.1, mse_loss);

    // Inference
    float output[1];
    mlp_predict(&mlp, inputs[1], output);
    printf("Input: [0,1] → Output: %.4f (Expected: 1.0)\n", output[0]);

    // Cleanup
    mlp_destroy(&mlp);
    return 0;
}
```

## License

This project is licensed under the **MIT License**—see the [LICENSE](LICENSE) file for full details. You are free to use, modify, and distribute this library for personal, educational, or commercial purposes.

## Contact

For questions, suggestions, or collaboration inquiries, feel free to open an issue on GitHub or reach out to the maintainers via the repository’s discussion board.

---

*Built with ❤️ for C developers and AI learners. Let’s make neural networks accessible and efficient!*
