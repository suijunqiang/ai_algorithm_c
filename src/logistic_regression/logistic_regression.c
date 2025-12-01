// Logistic Regression Algorithm Implementation

#include "../../include/logistic_regression/logistic_regression.h"
#include "../../include/ai_algorithm.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// Forward declarations of internal functions
static int logistic_regression_train(AIAlgorithm* algorithm, const float* data, size_t data_size, 
                                    const float* labels, size_t label_size);
static int logistic_regression_predict(AIAlgorithm* algorithm, const float* input, size_t input_size,
                                      float* output, size_t output_size);
static int logistic_regression_save(AIAlgorithm* algorithm, const char* filename);
static int logistic_regression_load(AIAlgorithm* algorithm, const char* filename);
static void logistic_regression_destroy_model(AIAlgorithm* algorithm);
static float sigmoid(float z);

// Internal implementation function for creating logistic regression algorithm
int logistic_regression_create_impl(AIAlgorithm* algorithm) {
    if (!algorithm) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    // Cast to implementation struct
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    
    // Create context with model
    LogisticRegressionModel* model = (LogisticRegressionModel*)malloc(sizeof(LogisticRegressionModel));
    if (!model) {
        return AI_ERROR_MEMORY_ALLOCATION;
    }
    
    // Initialize model
    model->weights = NULL;
    model->bias = NULL;
    model->input_dim = 0;
    model->output_dim = 0;
    
    // Setup implementation
    impl->model_data = model;
    
    // Set function pointers
    impl->train_func = logistic_regression_train;
    impl->predict_func = logistic_regression_predict;
    impl->save_func = logistic_regression_save;
    impl->load_func = logistic_regression_load;
    impl->destroy_model_func = logistic_regression_destroy_model;
    
    return AI_SUCCESS;
}

// Create logistic regression algorithm instance
int logistic_regression_create(AIAlgorithm** algorithm) {
    if (!algorithm) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    // Use the factory function to create instance
    *algorithm = ai_algorithm_create(AI_ALGORITHM_TYPE_LOGISTIC_REGRESSION);
    if (!*algorithm) {
        return AI_ERROR_MEMORY_ALLOCATION;
    }
    
    return AI_SUCCESS;
}

// Initialize logistic regression with specific configuration
int logistic_regression_init(AIAlgorithm* algorithm, const AIAlgorithmConfig* base_config,
                            const LogisticRegressionConfig* lr_config) {
    if (!algorithm || !base_config) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    LogisticRegressionModel* model = (LogisticRegressionModel*)impl->model_data;
    
    // Set dimensions
    model->input_dim = base_config->input_size;
    model->output_dim = (lr_config && lr_config->num_classes > 0) ? lr_config->num_classes : 1;
    
    // Allocate weights and bias
    model->weights = (float*)malloc(model->input_dim * model->output_dim * sizeof(float));
    if (!model->weights) {
        return AI_ERROR_MEMORY_ALLOCATION;
    }
    
    model->bias = (float*)malloc(model->output_dim * sizeof(float));
    if (!model->bias) {
        free(model->weights);
        return AI_ERROR_MEMORY_ALLOCATION;
    }
    
    // Initialize weights and bias to zeros
    memset(model->weights, 0, model->input_dim * model->output_dim * sizeof(float));
    memset(model->bias, 0, model->output_dim * sizeof(float));
    
    impl->status = AI_ALGORITHM_STATUS_INITIALIZED;
    return AI_SUCCESS;
}

// Get logistic regression model
LogisticRegressionModel* logistic_regression_get_model(const AIAlgorithm* algorithm) {
    if (!algorithm) {
        return NULL;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    // Return the model data for read-only access
    return (LogisticRegressionModel*)impl->model_data;
}

// Sigmoid activation function
static float sigmoid(float z) {
    // Using tanh for numerical stability
    return 1.0f / (1.0f + expf(-z));
}

// Logistic regression training implementation using gradient descent
static int logistic_regression_train(AIAlgorithm* algorithm, const float* data, size_t data_size, 
                                    const float* labels, size_t label_size) {
    if (data_size != label_size) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    LogisticRegressionModel* model = (LogisticRegressionModel*)impl->model_data;
    
    // Simple implementation for 1D input and binary classification (for demonstration)
    // In a real implementation, this would support multi-dimensional input and multi-class classification
    
    const float learning_rate = 0.01f;
    const int max_iterations = 1000;
    
    for (int iter = 0; iter < max_iterations; iter++) {
        float dw = 0.0f;
        float db = 0.0f;
        size_t n = data_size;
        
        // Calculate gradients
        for (size_t i = 0; i < n; i++) {
            float z = model->bias[0] + model->weights[0] * data[i];
            float y_pred = sigmoid(z);
            float error = y_pred - labels[i];
            
            dw += error * data[i];
            db += error;
        }
        
        // Update weights and bias
        model->weights[0] -= learning_rate * dw / n;
        model->bias[0] -= learning_rate * db / n;
    }
    
    return AI_SUCCESS;
}

// Logistic regression prediction implementation
static int logistic_regression_predict(AIAlgorithm* algorithm, const float* input, size_t input_size,
                                        float* output, size_t output_size) {
    if (!algorithm || !input || !output) {
        return AI_ERROR_INVALID_PARAMETER;
    }

    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    LogisticRegressionModel* model = (LogisticRegressionModel*)impl->model_data;
    
    if (model == NULL) {
        return AI_ERROR_NOT_INITIALIZED;
    }
    
    if ((size_t)model->input_dim != input_size || (size_t)model->output_dim != output_size) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    // For binary classification
    if (model->output_dim == 1) {
        float z = model->bias[0];
        for (size_t i = 0; i < input_size; i++) {
            z += model->weights[i] * input[i];
        }
        output[0] = sigmoid(z);
    }
    else {
        // Simple placeholder for multi-class classification
        for (size_t i = 0; i < (size_t)model->output_dim; i++) {
            float z = model->bias[i];
            for (size_t j = 0; j < input_size; j++) {
                z += model->weights[i * input_size + j] * input[j];
            }
            output[i] = sigmoid(z);
        }
    }
    
    return AI_SUCCESS;
}

// Save logistic regression model to file
static int logistic_regression_save(AIAlgorithm* algorithm, const char* filename) {
    if (!algorithm || !filename) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    LogisticRegressionModel* model = (LogisticRegressionModel*)impl->model_data;
    
    FILE* file = fopen(filename, "wb");
    if (!file) {
        return AI_ERROR_FILE_OPERATION;
    }
    
    // Write model parameters
    fwrite(&model->input_dim, sizeof(int), 1, file);
    fwrite(&model->output_dim, sizeof(int), 1, file);
    fwrite(model->bias, sizeof(float), model->output_dim, file);
    fwrite(model->weights, sizeof(float), model->input_dim * model->output_dim, file);
    
    fclose(file);
    return AI_SUCCESS;
}

// Load logistic regression model from file
static int logistic_regression_load(AIAlgorithm* algorithm, const char* filename) {
    if (!algorithm || !filename) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    FILE* file = fopen(filename, "rb");
    if (!file) {
        return AI_ERROR_FILE_OPERATION;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    LogisticRegressionModel* model = (LogisticRegressionModel*)impl->model_data;
    
    // Read dimensions first
    int input_dim = 0;
    int output_dim = 0;
    fread(&input_dim, sizeof(int), 1, file);
    fread(&output_dim, sizeof(int), 1, file);
    
    // Allocate weights and bias if needed
    if (model->input_dim != input_dim || model->output_dim != output_dim) {
        free(model->weights);
        free(model->bias);
        
        model->weights = (float*)malloc(input_dim * output_dim * sizeof(float));
        if (!model->weights) {
            fclose(file);
            return AI_ERROR_MEMORY_ALLOCATION;
        }
        
        model->bias = (float*)malloc(output_dim * sizeof(float));
        if (!model->bias) {
            free(model->weights);
            fclose(file);
            return AI_ERROR_MEMORY_ALLOCATION;
        }
        
        model->input_dim = input_dim;
        model->output_dim = output_dim;
    }
    
    // Read model parameters
    fread(model->bias, sizeof(float), model->output_dim, file);
    fread(model->weights, sizeof(float), model->input_dim * model->output_dim, file);
    
    fclose(file);
    return AI_SUCCESS;
}

// Destroy logistic regression model
static void logistic_regression_destroy_model(AIAlgorithm* algorithm) {
    if (!algorithm) {
        return;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    LogisticRegressionModel* model = (LogisticRegressionModel*)impl->model_data;
    if (model) {
        if (model->weights) {
            free(model->weights);
        }
        if (model->bias) {
            free(model->bias);
        }
        free(model);
        impl->model_data = NULL;
    }
}