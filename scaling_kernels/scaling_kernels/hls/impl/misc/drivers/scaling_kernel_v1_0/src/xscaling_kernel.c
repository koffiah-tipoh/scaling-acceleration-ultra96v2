// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.1.1 (64-bit)
// Tool Version Limit: 2024.05
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
/***************************** Include Files *********************************/
#include "xscaling_kernel.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XScaling_kernel_CfgInitialize(XScaling_kernel *InstancePtr, XScaling_kernel_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Control_BaseAddress = ConfigPtr->Control_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XScaling_kernel_Start(XScaling_kernel *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_AP_CTRL) & 0x80;
    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XScaling_kernel_IsDone(XScaling_kernel *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XScaling_kernel_IsIdle(XScaling_kernel *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XScaling_kernel_IsReady(XScaling_kernel *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XScaling_kernel_Continue(XScaling_kernel *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_AP_CTRL) & 0x80;
    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_AP_CTRL, Data | 0x10);
}

void XScaling_kernel_EnableAutoRestart(XScaling_kernel *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_AP_CTRL, 0x80);
}

void XScaling_kernel_DisableAutoRestart(XScaling_kernel *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_AP_CTRL, 0);
}

void XScaling_kernel_Set_x(XScaling_kernel *InstancePtr, u64 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_X_DATA, (u32)(Data));
    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_X_DATA + 4, (u32)(Data >> 32));
}

u64 XScaling_kernel_Get_x(XScaling_kernel *InstancePtr) {
    u64 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_X_DATA);
    Data += (u64)XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_X_DATA + 4) << 32;
    return Data;
}

void XScaling_kernel_Set_y(XScaling_kernel *InstancePtr, u64 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_Y_DATA, (u32)(Data));
    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_Y_DATA + 4, (u32)(Data >> 32));
}

u64 XScaling_kernel_Get_y(XScaling_kernel *InstancePtr) {
    u64 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_Y_DATA);
    Data += (u64)XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_Y_DATA + 4) << 32;
    return Data;
}

void XScaling_kernel_Set_alpha(XScaling_kernel *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_ALPHA_DATA, Data);
}

u32 XScaling_kernel_Get_alpha(XScaling_kernel *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_ALPHA_DATA);
    return Data;
}

void XScaling_kernel_Set_beta(XScaling_kernel *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_BETA_DATA, Data);
}

u32 XScaling_kernel_Get_beta(XScaling_kernel *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_BETA_DATA);
    return Data;
}

void XScaling_kernel_Set_n(XScaling_kernel *InstancePtr, u32 Data) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_N_DATA, Data);
}

u32 XScaling_kernel_Get_n(XScaling_kernel *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_N_DATA);
    return Data;
}

void XScaling_kernel_InterruptGlobalEnable(XScaling_kernel *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_GIE, 1);
}

void XScaling_kernel_InterruptGlobalDisable(XScaling_kernel *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_GIE, 0);
}

void XScaling_kernel_InterruptEnable(XScaling_kernel *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_IER);
    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_IER, Register | Mask);
}

void XScaling_kernel_InterruptDisable(XScaling_kernel *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_IER);
    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_IER, Register & (~Mask));
}

void XScaling_kernel_InterruptClear(XScaling_kernel *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XScaling_kernel_WriteReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_ISR, Mask);
}

u32 XScaling_kernel_InterruptGetEnabled(XScaling_kernel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_IER);
}

u32 XScaling_kernel_InterruptGetStatus(XScaling_kernel *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XScaling_kernel_ReadReg(InstancePtr->Control_BaseAddress, XSCALING_KERNEL_CONTROL_ADDR_ISR);
}

