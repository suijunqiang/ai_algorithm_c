// AI Algorithm Library Base Interface
// This file defines common error codes, algorithm types, and interfaces

#ifndef AI_ALGORITHM_H
#define AI_ALGORITHM_H

#include <stddef.h>

// Error codes
#define AI_SUCCESS                    0
#define AI_ERROR_INVALID_PARAMETER    1
#define AI_ERROR_MEMORY_ALLOCATION    2
#define AI_ERROR_NOT_INITIALIZED      3
#define AI_ERROR_NOT_TRAINED          4
#define AI_ERROR_UNSUPPORTED_TYPE     5
#define AI_ERROR_FILE_OPERATION       6
#define AI_ERROR_LICENSE_EXPIRED      7

// Algorithm types
typedef enum {
    AI_ALGORITHM_TYPE_LINEAR_REGRESSION,
    AI_ALGORITHM_TYPE_LOGISTIC_REGRESSION,
    // Add more algorithm types here as needed
    AI_ALGORITHM_TYPE_COUNT
} AIAlgorithmType;

// Algorithm status
typedef enum {
    AI_ALGORITHM_STATUS_UNINITIALIZED,
    AI_ALGORITHM_STATUS_INITIALIZED,
    AI_ALGORITHM_STATUS_TRAINED
} AIAlgorithmStatus;

// Algorithm configuration structure (common parameters)
typedef struct {
    float learning_rate;
    int max_iterations;
    float tolerance;
    int input_size;
    int output_size;
    // Common configuration parameters
} AIAlgorithmConfig;

// Implementation structure for algorithm instances
typedef struct AIAlgorithmImpl {
    AIAlgorithmType type;
    AIAlgorithmStatus status;
    void* model_data;
    
    // Function pointers for algorithm-specific operations
    int (*train_func)(struct AIAlgorithmImpl*, const float*, size_t, const float*, size_t);
    int (*predict_func)(struct AIAlgorithmImpl*, const float*, size_t, float*, size_t);
    int (*save_func)(struct AIAlgorithmImpl*, const char*);
    int (*load_func)(struct AIAlgorithmImpl*, const char*);
    void (*destroy_model_func)(struct AIAlgorithmImpl*);
} AIAlgorithmImpl;

// Public API type definition
typedef AIAlgorithmImpl AIAlgorithm;

// Library initialization and release functions
int ai_lib_init(void);
void ai_lib_release(void);

// Algorithm instance management
AIAlgorithm* ai_algorithm_create(AIAlgorithmType type);
int ai_algorithm_init(AIAlgorithm* algorithm, const AIAlgorithmConfig* config);
void ai_algorithm_destroy(AIAlgorithm* algorithm);

// Core algorithm functionality
int ai_algorithm_train(AIAlgorithm* algorithm, const float* data, size_t data_size, 
                      const float* labels, size_t label_size);
int ai_algorithm_predict(AIAlgorithm* algorithm, const float* input, size_t input_size,
                        float* output, size_t output_size);

// Model persistence
int ai_algorithm_save(AIAlgorithm* algorithm, const char* filename);
int ai_algorithm_load(AIAlgorithm* algorithm, const char* filename);

// Get algorithm information
AIAlgorithmType ai_algorithm_get_type(const AIAlgorithm* algorithm);
AIAlgorithmStatus ai_algorithm_get_status(const AIAlgorithm* algorithm);

#endif // AI_ALGORITHM_H