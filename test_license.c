// Test program for license logic lock
// This program tests the ai_lib_init function to verify license expiration checking

#include <stdio.h>
#include "include/ai_algorithm.h"

int main() {
    printf("Testing AI Algorithm Library License Logic\n");
    printf("========================================\n");
    
    // Call library initialization function
    int result = ai_lib_init();
    
    printf("ai_lib_init() returned: %d\n", result);
    
    switch (result) {
        case AI_SUCCESS:
            printf("✓ License is valid. Library initialized successfully.\n");
            break;
        case AI_ERROR_LICENSE_EXPIRED:
            printf("✗ License has expired. Library initialization failed.\n");
            break;
        default:
            printf("? Unexpected error: %d\n", result);
            break;
    }
    
    // Release the library
    ai_lib_release();
    
    printf("\nTest completed.\n");
    return 0;
}