extern "C" {
    void scaling_kernel(float *x, float *y, float alpha, float beta, int n) {
        #pragma HLS INTERFACE m_axi port=x bundle=gmem0
        #pragma HLS INTERFACE m_axi port=y bundle=gmem1
        #pragma HLS INTERFACE s_axilite port=alpha
        #pragma HLS INTERFACE s_axilite port=beta
        #pragma HLS INTERFACE s_axilite port=n
        #pragma HLS INTERFACE s_axilite port=return

        for(int i = 0; i < n; i++) {
            #pragma HLS PIPELINE II=1
            y[i] = alpha * x[i] + beta;
        }        
    }
}