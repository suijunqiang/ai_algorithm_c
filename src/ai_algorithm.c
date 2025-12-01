// AI Algorithm Library Core Implementation
// This file implements the common functionality and algorithm factory

#include "../include/ai_algorithm.h"
#include "../include/linear_regression/linear_regression.h"
#include "../include/logistic_regression/logistic_regression.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Forward declarations of algorithm implementation functions
int linear_regression_create_impl(AIAlgorithm* algorithm);
int logistic_regression_create_impl(AIAlgorithm* algorithm);

// Library state
static int g_lib_initialized = 0;

// AIAlgorithmImpl and AIAlgorithm are defined in ai_algorithm.h

// Library initialization
int ai_lib_init(void) {
    if (g_lib_initialized) {
        return AI_SUCCESS; // Already initialized
    }
    
    // Logic lock check: verify license expiration
    // License duration: 1 year (31536000 seconds)
    const long long LICENSE_DURATION = 31536000LL;
    
    // Get current time
    time_t current_time = time(NULL);
    
    // Check if license has expired
    if ((long long)current_time > (long long)COMPILE_TIME + LICENSE_DURATION) {
        return AI_ERROR_LICENSE_EXPIRED; // License expired
    }
    
    // Perform any necessary library-wide initialization here
    // For example: initialize random number generators, load common resources, etc.
    
    g_lib_initialized = 1;
    return AI_SUCCESS;
}

// Library release
void ai_lib_release(void) {
    if (!g_lib_initialized) {
        return; // Not initialized
    }
    
    // Perform any necessary library-wide cleanup here
    
    g_lib_initialized = 0;
}

// Algorithm factory
AIAlgorithm* ai_algorithm_create(AIAlgorithmType type) {
    if (!g_lib_initialized) {
        return NULL; // Library not initialized
    }
    
    AIAlgorithmImpl* algorithm = (AIAlgorithmImpl*)malloc(sizeof(AIAlgorithmImpl));
    if (!algorithm) {
        return NULL;
    }
    
    memset(algorithm, 0, sizeof(AIAlgorithmImpl));
    algorithm->type = type;
    algorithm->status = AI_ALGORITHM_STATUS_UNINITIALIZED;
    algorithm->model_data = NULL;
    
    // Initialize function pointers based on algorithm type
    switch (type) {
        case AI_ALGORITHM_TYPE_LINEAR_REGRESSION:
            if (linear_regression_create_impl(algorithm) != AI_SUCCESS) {
                free(algorithm);
                return NULL;
            }
            break;
        
        case AI_ALGORITHM_TYPE_LOGISTIC_REGRESSION:
            if (logistic_regression_create_impl(algorithm) != AI_SUCCESS) {
                free(algorithm);
                return NULL;
            }
            break;
            
        default:
            free(algorithm);
            return NULL;
    }
    
    return (AIAlgorithm*)algorithm;
}

// Initialize algorithm with configuration
int ai_algorithm_init(AIAlgorithm* algorithm, const AIAlgorithmConfig* config) {
    if (!algorithm || !config) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    
    // Algorithm-specific initialization will be handled by the specific implementations
    // through the create functions
    
    impl->status = AI_ALGORITHM_STATUS_INITIALIZED;
    return AI_SUCCESS;
}

// Destroy algorithm instance
void ai_algorithm_destroy(AIAlgorithm* algorithm) {
    if (!algorithm) {
        return;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    
    // Call algorithm-specific destroy function if available
    if (impl->destroy_model_func) {
        impl->destroy_model_func(impl);
    }
    
    free(algorithm);
}

// Train algorithm
int ai_algorithm_train(AIAlgorithm* algorithm, const float* data, size_t data_size, 
                      const float* labels, size_t label_size) {
    if (!algorithm || !data || !labels) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    
    if (impl->status != AI_ALGORITHM_STATUS_INITIALIZED) {
        return AI_ERROR_NOT_INITIALIZED;
    }
    
    if (!impl->train_func) {
        return AI_ERROR_UNSUPPORTED_TYPE;
    }
    
    int result = impl->train_func(impl, data, data_size, labels, label_size);
    
    if (result == AI_SUCCESS) {
        impl->status = AI_ALGORITHM_STATUS_TRAINED;
    }
    
    return result;
}

// Predict using trained algorithm
int ai_algorithm_predict(AIAlgorithm* algorithm, const float* input, size_t input_size,
                        float* output, size_t output_size) {
    if (!algorithm || !input || !output) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    
    if (impl->status != AI_ALGORITHM_STATUS_TRAINED) {
        return AI_ERROR_NOT_TRAINED;
    }
    
    if (!impl->predict_func) {
        return AI_ERROR_UNSUPPORTED_TYPE;
    }
    
    return impl->predict_func(impl, input, input_size, output, output_size);
}

// Save model to file
int ai_algorithm_save(AIAlgorithm* algorithm, const char* filename) {
    if (!algorithm || !filename) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    
    if (impl->status < AI_ALGORITHM_STATUS_INITIALIZED) {
        return AI_ERROR_NOT_INITIALIZED;
    }
    
    if (!impl->save_func) {
        return AI_ERROR_UNSUPPORTED_TYPE;
    }
    
    return impl->save_func(impl, filename);
}

// Load model from file
int ai_algorithm_load(AIAlgorithm* algorithm, const char* filename) {
    if (!algorithm || !filename) {
        return AI_ERROR_INVALID_PARAMETER;
    }
    
    AIAlgorithmImpl* impl = (AIAlgorithmImpl*)algorithm;
    
    if (impl->status < AI_ALGORITHM_STATUS_INITIALIZED) {
        return AI_ERROR_NOT_INITIALIZED;
    }
    
    if (!impl->load_func) {
        return AI_ERROR_UNSUPPORTED_TYPE;
    }
    
    int result = impl->load_func(impl, filename);
    
    if (result == AI_SUCCESS) {
        impl->status = AI_ALGORITHM_STATUS_TRAINED;
    }
    
    return result;
}

// Get algorithm type
AIAlgorithmType ai_algorithm_get_type(const AIAlgorithm* algorithm) {
    if (!algorithm) {
        return AI_ALGORITHM_TYPE_COUNT;
    }
    
    return ((AIAlgorithmImpl*)algorithm)->type;
}

// Get algorithm status
AIAlgorithmStatus ai_algorithm_get_status(const AIAlgorithm* algorithm) {
    if (!algorithm) {
        return AI_ALGORITHM_STATUS_UNINITIALIZED;
    }
    
    return ((AIAlgorithmImpl*)algorithm)->status;
}