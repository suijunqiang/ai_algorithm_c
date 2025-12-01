// Linear Regression Algorithm Example
// This file demonstrates how to use the linear regression algorithm from the AI library

#include "../../include/ai_algorithm.h"
#include "../../include/linear_regression/linear_regression.h"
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
    printf("=== Linear Regression Algorithm Example ===\n\n");
    
    // 1. Initialize the library
    printf("1. Initializing AI algorithm library...\n");
    int result = ai_lib_init();
    handle_error(result, "Initializing library");
    if (result != AI_SUCCESS) {
        return 1;
    }
    
    // 2. Create linear regression algorithm instance
    printf("\n2. Creating linear regression algorithm instance...\n");
    AIAlgorithm* algorithm = NULL;
    result = linear_regression_create(&algorithm);
    if (result != AI_SUCCESS) {
        printf("Error: Failed to create linear regression instance\n");
        ai_lib_release();
        return 1;
    }
    printf("Linear regression instance created successfully\n");
    
    // 3. Configure algorithm
    printf("\n3. Configuring algorithm parameters...\n");
    AIAlgorithmConfig base_config;
    base_config.learning_rate = 0.01f;
    base_config.max_iterations = 1000;
    base_config.tolerance = 0.0001f;
    base_config.input_size = 1;  // 1D input for this example
    base_config.output_size = 1; // 1D output
    
    LinearRegressionConfig lr_config;
    lr_config.regularization = 0.0f;  // No regularization for this example
    lr_config.batch_size = 0;         // Full batch training
    
    result = linear_regression_init(algorithm, &base_config, &lr_config);
    handle_error(result, "Initializing linear regression");
    if (result != AI_SUCCESS) {
        ai_algorithm_destroy(algorithm);
        ai_lib_release();
        return 1;
    }
    
    // 4. Prepare training data (simple linear data: y = 2x + 1)
    printf("\n4. Preparing training data...\n");
    float training_data[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f}; // Feature data
    float training_labels[] = {3.0f, 5.0f, 7.0f, 9.0f, 11.0f}; // Label data (y = 2x + 1)
    size_t data_size = sizeof(training_data) / sizeof(training_data[0]);
    size_t label_size = sizeof(training_labels) / sizeof(training_labels[0]);
    
    printf("Training data prepared, number of samples: %zu\n", data_size);
    
    // 5. Train algorithm
    printf("\n5. Training linear regression algorithm...\n");
    result = ai_algorithm_train(algorithm, training_data, data_size, training_labels, label_size);
    handle_error(result, "Training algorithm");
    if (result != AI_SUCCESS) {
        ai_algorithm_destroy(algorithm);
        ai_lib_release();
        return 1;
    }
    
    // 6. Prediction test
    printf("\n6. Testing prediction functionality...\n");
    float test_input = 6.0f; // Test input
    float predicted_output = 0.0f;
    
    result = ai_algorithm_predict(algorithm, &test_input, 1, &predicted_output, 1);
    handle_error(result, "Prediction");
    if (result == AI_SUCCESS) {
        printf("Input: %.2f, Predicted output: %.2f, Expected output: %.2f\n", 
               test_input, predicted_output, 2 * test_input + 1);
        
        // Additional test cases
        for (float x = 0.0f; x <= 10.0f; x += 2.0f) {
            result = ai_algorithm_predict(algorithm, &x, 1, &predicted_output, 1);
            if (result == AI_SUCCESS) {
                printf("Input: %.2f, Predicted output: %.2f, Expected output: %.2f\n", 
                       x, predicted_output, 2 * x + 1);
            }
        }
    }
    
    // 7. Get and display model parameters
    printf("\n7. Model parameters:\n");
    LinearRegressionModel* model = linear_regression_get_model(algorithm);
    if (model) {
        printf("Weight: %.6f\n", model->weights[0]);
        printf("Bias: %.6f\n", model->bias);
        printf("Model equation: y = %.6f * x + %.6f\n", model->weights[0], model->bias);
    }
    
    // 8. Save model (optional)
    printf("\n8. Saving model (demonstration)...\n");
    result = ai_algorithm_save(algorithm, "linear_regression_model.bin");
    handle_error(result, "Saving model");
    
    // 9. Release resources
    printf("\n9. Releasing resources...\n");
    ai_algorithm_destroy(algorithm);
    ai_lib_release();
    
    printf("\n=== Linear regression example completed ===\n");
    return 0;
}