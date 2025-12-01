// Logistic Regression Algorithm Header
// This file defines the specific structures and interfaces for logistic regression algorithm

#ifndef LOGISTIC_REGRESSION_H
#define LOGISTIC_REGRESSION_H

#include "../ai_algorithm.h"

// Logistic regression specific configuration
typedef struct {
    float regularization;    // L2 regularization parameter
    int batch_size;          // Batch size for training (0 for full batch)
    int num_classes;         // Number of classes for multi-class classification
} LogisticRegressionConfig;

// Logistic regression model structure
typedef struct {
    float* weights;          // Model weights
    float* bias;             // Bias terms
    int input_dim;           // Input dimension
    int output_dim;          // Output dimension (number of classes)
} LogisticRegressionModel;

// Create logistic regression specific algorithm instance
int logistic_regression_create(AIAlgorithm** algorithm);

// Initialize logistic regression algorithm with specific configuration
int logistic_regression_init(AIAlgorithm* algorithm, const AIAlgorithmConfig* base_config,
                            const LogisticRegressionConfig* lr_config);

// Get logistic regression specific model data (for advanced usage)
LogisticRegressionModel* logistic_regression_get_model(const AIAlgorithm* algorithm);

#endif // LOGISTIC_REGRESSION_H