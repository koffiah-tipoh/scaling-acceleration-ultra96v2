// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2024.1.1 (64-bit)
// Tool Version Limit: 2024.05
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2024 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef __linux__

#include "xstatus.h"
#ifdef SDT
#include "xparameters.h"
#endif
#include "xscaling_kernel.h"

extern XScaling_kernel_Config XScaling_kernel_ConfigTable[];

#ifdef SDT
XScaling_kernel_Config *XScaling_kernel_LookupConfig(UINTPTR BaseAddress) {
	XScaling_kernel_Config *ConfigPtr = NULL;

	int Index;

	for (Index = (u32)0x0; XScaling_kernel_ConfigTable[Index].Name != NULL; Index++) {
		if (!BaseAddress || XScaling_kernel_ConfigTable[Index].Control_BaseAddress == BaseAddress) {
			ConfigPtr = &XScaling_kernel_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XScaling_kernel_Initialize(XScaling_kernel *InstancePtr, UINTPTR BaseAddress) {
	XScaling_kernel_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XScaling_kernel_LookupConfig(BaseAddress);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XScaling_kernel_CfgInitialize(InstancePtr, ConfigPtr);
}
#else
XScaling_kernel_Config *XScaling_kernel_LookupConfig(u16 DeviceId) {
	XScaling_kernel_Config *ConfigPtr = NULL;

	int Index;

	for (Index = 0; Index < XPAR_XSCALING_KERNEL_NUM_INSTANCES; Index++) {
		if (XScaling_kernel_ConfigTable[Index].DeviceId == DeviceId) {
			ConfigPtr = &XScaling_kernel_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XScaling_kernel_Initialize(XScaling_kernel *InstancePtr, u16 DeviceId) {
	XScaling_kernel_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XScaling_kernel_LookupConfig(DeviceId);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XScaling_kernel_CfgInitialize(InstancePtr, ConfigPtr);
}
#endif

#endif

