// Linear Regression Algorithm Header
// This file defines the specific structures and interfaces for linear regression algorithm

#ifndef LINEAR_REGRESSION_H
#define LINEAR_REGRESSION_H

#include "../ai_algorithm.h"

// Linear regression specific configuration
typedef struct {
    float regularization;    // L2 regularization parameter
    int batch_size;          // Batch size for training (0 for full batch)
} LinearRegressionConfig;

// Linear regression model structure
typedef struct {
    float* weights;          // Model weights
    float bias;              // Bias term
    int input_dim;           // Input dimension
} LinearRegressionModel;

// Create linear regression specific algorithm instance
int linear_regression_create(AIAlgorithm** algorithm);

// Initialize linear regression algorithm with specific configuration
int linear_regression_init(AIAlgorithm* algorithm, const AIAlgorithmConfig* base_config, 
                          const LinearRegressionConfig* lr_config);

// Get linear regression specific model data (for advanced usage)
LinearRegressionModel* linear_regression_get_model(const AIAlgorithm* algorithm);

#endif // LINEAR_REGRESSION_H