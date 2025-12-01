#include <stdio.h>
#include <stdlib.h>
#include "ai_algorithm.h"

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
    printf("=== AI Algorithm Library Usage Example ===\n\n");
    
    // 1. Initialize the library
    printf("1. Initializing AI algorithm library...\n");
    int result = ai_lib_init();
    handle_error(result, "Initializing library");
    if (result != AI_SUCCESS) {
        return 1;
    }
    
    // 2. Create algorithm instance
    printf("\n2. Creating linear regression algorithm instance...\n");
    AIAlgorithm* algorithm = ai_algorithm_create(AI_ALGORITHM_TYPE_LINEAR_REGRESSION);
    if (!algorithm) {
        printf("Error: Failed to create algorithm instance\n");
        ai_lib_release();
        return 1;
    }
    printf("Algorithm instance created successfully\n");
    
    // 3. Configure algorithm
    printf("\n3. Configuring algorithm parameters...\n");
    AIAlgorithmConfig config;
    config.learning_rate = 0.01f;
    config.max_iterations = 1000;
    config.tolerance = 0.0001f;
    config.seed = 42;
    config.feature_dim = 1;
    
    result = ai_algorithm_init(algorithm, &config);
    handle_error(result, "Initializing algorithm");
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
    printf("\n5. Training algorithm...\n");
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
    }
    
    // 7. Save model (optional)
    printf("\n7. Saving model (demonstration)...\n");
    result = ai_algorithm_save(algorithm, "linear_regression_model.bin");
    handle_error(result, "Saving model");
    
    // 8. Release resources
    printf("\n8. Releasing resources...\n");
    ai_algorithm_destroy(algorithm);
    ai_lib_release();
    
    printf("\n=== Example program execution completed ===\n");
    return 0;
}
