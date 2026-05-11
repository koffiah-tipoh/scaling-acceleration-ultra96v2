#include <bits/types/struct_timeval.h>
#include <cmath>
#include <cstdlib>
#include <ostream>
#include <stdlib.h>
#include <fstream>
#include <iostream>
#include <math.h>
#include <sys/time.h>
#include <time.h>
#include <uuid/uuid.h>

// XRT includes
#include "deprecated/xrt.h"
#include "experimental/xrt_bo.h"
#include "experimental/xrt_device.h"
#include "experimental/xrt_kernel.h"
#include "xrt/xrt_bo.h"
#include "xrt/xrt_device.h"
#include "xrt/xrt_kernel.h"

double getTimestamp() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_usec + tv.tv_sec*1e6;
}

double hw_start;
double hw_end;
double hw_time;

int main(int argc, char* argv[]) {

    unsigned int n = (1024*1024);
    if(argc != 2) {
        std::cout << "Usage: " << argv[0] << " <xclbin> " << std::endl;
        return EXIT_FAILURE;
    }

    char* xclbinFilename = argv[1];

    // Open device & load xclbin    
    auto device = xrt::device(0);
    auto uuid = device.load_xclbin(xclbinFilename);
    std::cout << "Loading: '" << xclbinFilename << "'\n";

    // Create kernel
    auto krnl_scaling = xrt::kernel(device, uuid, "scaling_kernel");

    // Create buffers
    auto buffer_x = xrt::bo(device, n*sizeof(float), krnl_scaling.group_id(0));
    auto buffer_y = xrt::bo(device, n*sizeof(float), krnl_scaling.group_id(1));

    float alpha = 1.3;
    float beta = 47.83;

    // Map buffers to host memory
    float *ptr_x = buffer_x.map<float*>();
    float *ptr_y = buffer_y.map<float*>();

    // Initialize inout data
    for(unsigned int i = 0; i < n; i++) {
        ptr_x[i] = rand()/(10.0*RAND_MAX);
    }    

    hw_start = getTimestamp();

    // Sync input buffer to device
    buffer_x.sync(XCL_BO_SYNC_BO_TO_DEVICE);

    // Execute kernel
    auto run = krnl_scaling(buffer_x, buffer_y, alpha, beta, n);
    run.wait();

    // Sync output buffer from device
    buffer_y.sync(XCL_BO_SYNC_BO_FROM_DEVICE);

    hw_end = getTimestamp();
    hw_time = (hw_end - hw_start)/1000;
    std::cout << "Execution time running kernel in hardware: " << hw_time << " msec " << std::endl;

    // Verify the result
    int match = 0;
    for(unsigned int i = 0; i < n; i++) {
        float y_sw = alpha*ptr_x[i] + beta;
        float diff = fabs(y_sw - ptr_y[i]);
        if(diff > 0.0001 || diff != diff) {
            std::cout << "error occurs at " << i
                        << " with value y_hw = " << ptr_y[i]
                        << ", should be y_sw = " << y_sw
                        << std::endl;
            match = 1;
            break;
        }
    }
    std::cout << "TEST " << (match ? "FAILED" : "PASSED") << std::endl;
    return (match ? EXIT_FAILURE : EXIT_SUCCESS);
}