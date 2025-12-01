// Logistic Regression Algorithm Example
// This file demonstrates how to use the logistic regression algorithm from the AI library for binary classification

#include "../../include/ai_algorithm.h"
#include "../../include/logistic_regression/logistic_regression.h"
#include <stdio.h>

// Simple error handling function
void handle_error(int error_code, const char* operation) {
    switch (error_code) {
        case AI_SUCCESS:
            printf("%s succeeded\n", operation);
            break;
        case AI_ERROR_INVALID_PARAMETER:
            printf("Error: %s - Invalid parameter\n", operation);
            break;
        case AI_ERROR_MEMORY_ALLOCATION:
            printf("Error: %s - Memory allocation failed\n", operation);
            break;
        case AI_ERROR_NOT_INITIALIZED:
            printf("Error: %s - Algorithm not initialized\n", operation);
            break;
        case AI_ERROR_NOT_TRAINED:
            printf("Error: %s - Algorithm not trained\n", operation);
            break;
        case AI_ERROR_UNSUPPORTED_TYPE:
            printf("Error: %s - Unsupported algorithm type\n", operation);
            break;
        case AI_ERROR_FILE_OPERATION:
            printf("Error: %s - File operation failed\n", operation);
            break;
        default:
            printf("Error: %s - Unknown error code: %d\n", operation, error_code);
            break;
    }
}

int main() {
    printf("=== Logistic Regression Algorithm Example ===\n\n");
    
    // 1. Initialize the library
    printf("1. Initializing AI algorithm library...\n");
    int result = ai_lib_init();
    handle_error(result, "Initializing library");
    if (result != AI_SUCCESS) {
        return 1;
    }
    
    // 2. Create logistic regression algorithm instance
    printf("\n2. Creating logistic regression algorithm instance...\n");
    AIAlgorithm* algorithm = NULL;
    result = logistic_regression_create(&algorithm);
    if (result != AI_SUCCESS) {
        printf("Error: Failed to create logistic regression instance\n");
        ai_lib_release();
        return 1;
    }
    printf("Logistic regression instance created successfully\n");
    
    // 3. Configure algorithm
    printf("\n3. Configuring algorithm parameters...\n");
    AIAlgorithmConfig base_config;
    base_config.learning_rate = 0.01f;
    base_config.max_iterations = 1000;
    base_config.tolerance = 0.0001f;
    base_config.input_size = 1;  // 1D input for this example
    base_config.output_size = 1; // Binary classification
    
    LogisticRegressionConfig lr_config;
    lr_config.regularization = 0.0f;  // No regularization for this example
    lr_config.batch_size = 0;         // Full batch training
    lr_config.num_classes = 1;        // Binary classification
    
    result = logistic_regression_init(algorithm, &base_config, &lr_config);
    handle_error(result, "Initializing logistic regression");
    if (result != AI_SUCCESS) {
        ai_algorithm_destroy(algorithm);
        ai_lib_release();
        return 1;
    }
    
    // 4. Prepare training data for binary classification
    // Simple classification: values below 5 are class 0, values above 5 are class 1
    printf("\n4. Preparing training data for binary classification...\n");
    float training_data[] = {1.0f, 2.0f, 3.0f, 4.0f, 6.0f, 7.0f, 8.0f, 9.0f}; // Feature data
    float training_labels[] = {0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f}; // Binary labels
    size_t data_size = sizeof(training_data) / sizeof(training_data[0]);
    size_t label_size = sizeof(training_labels) / sizeof(training_labels[0]);
    
    printf("Training data prepared, number of samples: %zu\n", data_size);
    printf("Binary classification: values < 5.0 = 0, values > 5.0 = 1\n");
    
    // 5. Train algorithm
    printf("\n5. Training logistic regression algorithm...\n");
    result = ai_algorithm_train(algorithm, training_data, data_size, training_labels, label_size);
    handle_error(result, "Training algorithm");
    if (result != AI_SUCCESS) {
        ai_algorithm_destroy(algorithm);
        ai_lib_release();
        return 1;
    }
    
    // 6. Prediction test
    printf("\n6. Testing prediction functionality...\n");
    printf("Predictions (values near threshold 5.0 are of particular interest):\n");
    
    // Test various input values
    float test_values[] = {0.0f, 2.5f, 4.5f, 5.0f, 5.5f, 7.5f, 10.0f};
    for (size_t i = 0; i < sizeof(test_values) / sizeof(test_values[0]); i++) {
        float input = test_values[i];
        float probability = 0.0f;
        
        result = ai_algorithm_predict(algorithm, &input, 1, &probability, 1);
        if (result == AI_SUCCESS) {
            // Classify based on probability threshold (0.5)
            int predicted_class = (probability >= 0.5f) ? 1 : 0;
            printf("Input: %.2f, Probability: %.6f, Predicted class: %d\n", 
                   input, probability, predicted_class);
        }
    }
    
    // 7. Get and display model parameters
    printf("\n7. Model parameters:\n");
    LogisticRegressionModel* model = logistic_regression_get_model(algorithm);
    if (model) {
        printf("Weight: %.6f\n", model->weights[0]);
        printf("Bias: %.6f\n", model->bias[0]);
        printf("Model equation: probability = sigmoid(%.6f * x + %.6f)\n", 
               model->weights[0], model->bias[0]);
    }
    
    // 8. Save model (optional)
    printf("\n8. Saving model (demonstration)...\n");
    result = ai_algorithm_save(algorithm, "logistic_regression_model.bin");
    handle_error(result, "Saving model");
    
    // 9. Release resources
    printf("\n9. Releasing resources...\n");
    ai_algorithm_destroy(algorithm);
    ai_lib_release();
    
    printf("\n=== Logistic regression example completed ===\n");
    return 0;
}