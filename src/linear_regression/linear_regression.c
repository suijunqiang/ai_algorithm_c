// Linear Regression Algorithm Implementation

#include "../../include/ai_algorithm.h"
#include "../../include/linear_regression/linear_regression.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// AIAlgorithm is already defined in ai_algorithm.h as typedef struct AIAlgorithmImpl AIAlgorithm;

// Forward declarations of internal functions
static int linear_regression_train(AIAlgorithm* algorithm, const float* data, size_t data_size, 
                                  const float* labels, size_t label_size);
static int linear_regression_predict(AIAlgorithm* algorithm, const float* input, size_t input_size,
                                    float* output, size_t output_size);
static int linear_regression_save(AIAlgorithm* algorithm, const char* filename);
static int linear_regression_load(AIAlgorithm* algorithm, const char* filename);
static void linear_regression_destroy_model(AIAlgorithm* algorithm);

// Internal implementation function for creating linear regression algorithm
int linear_regression_create_impl(AIAlgorithm* algorithm) {
    if (!algorithm) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    // AIAlgorithm is already the implementation type, no need to cast
    AIAlgorithm* impl = algorithm;
    
    // Create context with model
    LinearRegressionModel* model = (LinearRegressionModel*)malloc(sizeof(LinearRegressionModel));
    if (!model) {
        return AI_ERROR_MEMORY_ALLOCATION;
    }
    
    // Initialize model
    model->weights = NULL;
    model->bias = 0.0f;
    model->input_dim = 0;
    
    // Setup implementation
    impl->model_data = model;
    impl->model_data = NULL; // Will be initialized during init
    
    // Set function pointers
    impl->train_func = linear_regression_train;
    impl->predict_func = linear_regression_predict;
    impl->save_func = linear_regression_save;
    impl->load_func = linear_regression_load;
    impl->destroy_model_func = linear_regression_destroy_model;
    
    return AI_SUCCESS;
}

// API function to create linear regression algorithm
int linear_regression_create(AIAlgorithm** algorithm) {
    if (!algorithm) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    // Create algorithm instance
    *algorithm = (AIAlgorithm*)malloc(sizeof(AIAlgorithm));
    if (!*algorithm) {
        return AI_ERROR_MEMORY_ALLOCATION;
    }
    
    // Initialize base structure
    (*algorithm)->type = AI_ALGORITHM_TYPE_LINEAR_REGRESSION;
    (*algorithm)->status = AI_ALGORITHM_STATUS_UNINITIALIZED;
    
    // Call implementation to set up the algorithm
    int result = linear_regression_create_impl(*algorithm);
    if (result != AI_SUCCESS) {
        free(*algorithm);
        *algorithm = NULL;
        return result;
    }
    
    return AI_SUCCESS;
}

// Initialize linear regression with specific configuration
int linear_regression_init(AIAlgorithm* algorithm, const AIAlgorithmConfig* base_config,
                          const LinearRegressionConfig* lr_config) {
    if (!algorithm || !base_config) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    // Cast algorithm to AIAlgorithmImpl
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    LinearRegressionModel* model = (LinearRegressionModel*)impl->model_data;
    
    // Allocate weights based on input size
    model->input_dim = base_config->input_size;
    model->weights = (float*)malloc(model->input_dim * sizeof(float));
    if (!model->weights) {
        return AI_ERROR_MEMORY_ALLOCATION;
    }
    
    // Initialize weights to zeros
    memset(model->weights, 0, model->input_dim * sizeof(float));
    model->bias = 0.0f;
    
    // Store configuration if needed
    // For this simple implementation, we'll use default values
    
    impl->status = AI_ALGORITHM_STATUS_INITIALIZED;
    return AI_SUCCESS;
}

// Get linear regression model
LinearRegressionModel* linear_regression_get_model(const AIAlgorithm* algorithm) {
    if (!algorithm) {
        return NULL;
    }
    
    // Return the model data for read-only access
    return (LinearRegressionModel*)algorithm->model_data;
    
    // This line is just for safety, should never reach here
    return NULL;
}

// Simple linear regression training implementation using gradient descent
static int linear_regression_train(AIAlgorithm* algorithm, const float* data, size_t data_size, 
                                  const float* labels, size_t label_size) {
    if (data_size != label_size) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    LinearRegressionModel* model = (LinearRegressionModel*)algorithm->model_data;
    
    // Simple implementation for 1D input (for demonstration purposes)
    // In a real implementation, this would support multi-dimensional input
    
    // For this example, we'll use a closed-form solution (normal equation) for simplicity
    // In practice, gradient descent would be used for larger datasets
    
    float sum_x = 0.0f;
    float sum_y = 0.0f;
    float sum_xy = 0.0f;
    float sum_x2 = 0.0f;
    size_t n = data_size;
    
    // Calculate necessary sums
    for (size_t i = 0; i < n; i++) {
        sum_x += data[i];
        sum_y += labels[i];
        sum_xy += data[i] * labels[i];
        sum_x2 += data[i] * data[i];
    }
    
    // Avoid division by zero
    if (n * sum_x2 - sum_x * sum_x == 0) {
        return AI_ERROR_UNSUPPORTED_TYPE;
    }
    
    // Calculate weights using closed-form solution
    model->weights[0] = (n * sum_xy - sum_x * sum_y) / (n * sum_x2 - sum_x * sum_x);
    model->bias = (sum_y - model->weights[0] * sum_x) / n;
    
    return AI_SUCCESS;
}

// Linear regression prediction implementation
static int linear_regression_predict(AIAlgorithm* algorithm, const float* input, size_t input_size,
                                    float* output, size_t output_size) {
    LinearRegressionModel* model = (LinearRegressionModel*)algorithm->model_data;
    
    if ((size_t)model->input_dim != input_size || output_size != 1) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    // Calculate prediction: y = w*x + b
    float prediction = model->bias;
    for (size_t i = 0; i < input_size; i++) {
        prediction += model->weights[i] * input[i];
    }
    
    output[0] = prediction;
    return AI_SUCCESS;
}

// Save linear regression model to file
static int linear_regression_save(AIAlgorithm* algorithm, const char* filename) {
    LinearRegressionModel* model = (LinearRegressionModel*)algorithm->model_data;
    
    FILE* file = fopen(filename, "wb");
    if (!file) {
        return AI_ERROR_FILE_OPERATION;
    }
    
    // Write model parameters
    fwrite(&model->input_dim, sizeof(int), 1, file);
    fwrite(&model->bias, sizeof(float), 1, file);
    fwrite(model->weights, sizeof(float), model->input_dim, file);
    
    fclose(file);
    return AI_SUCCESS;
}

// Load linear regression model from file
static int linear_regression_load(AIAlgorithm* algorithm, const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        return AI_ERROR_FILE_OPERATION;
    }
    
    LinearRegressionModel* model = (LinearRegressionModel*)algorithm->model_data;
    
    // Read input dimension first
    int input_dim = 0;
    fread(&input_dim, sizeof(int), 1, file);
    
    // Allocate weights if needed
    if (model->input_dim != input_dim) {
        free(model->weights);
        model->weights = (float*)malloc(input_dim * sizeof(float));
        if (!model->weights) {
            fclose(file);
            return AI_ERROR_MEMORY_ALLOCATION;
        }
        model->input_dim = input_dim;
    }
    
    // Read model parameters
    fread(&model->bias, sizeof(float), 1, file);
    fread(model->weights, sizeof(float), model->input_dim, file);
    
    fclose(file);
    return AI_SUCCESS;
}

// Destroy linear regression model
static void linear_regression_destroy_model(AIAlgorithm* algorithm) {
    LinearRegressionModel* model = (LinearRegressionModel*)algorithm->model_data;
    if (model) {
        if (model->weights) {
            free(model->weights);
        }
        free(model);
        algorithm->model_data = NULL;
    }
}