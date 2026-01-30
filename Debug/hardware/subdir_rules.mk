################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
hardware/%.o: ../hardware/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"D:/DownLoad/TI/ccs2020/ccs/tools/compiler/ti-cgt-armllvm_4.0.3.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"C:/Users/yanlujun/workspace_ccstheia/25_E_CAR/hardware" -I"C:/Users/yanlujun/workspace_ccstheia/25_E_CAR" -I"C:/Users/yanlujun/workspace_ccstheia/25_E_CAR/Debug" -I"D:/DownLoad/TI/ccs2020/mspm0_sdk_2_05_01_00/source/third_party/CMSIS/Core/Include" -I"D:/DownLoad/TI/ccs2020/mspm0_sdk_2_05_01_00/source" -gdwarf-3 -MMD -MP -MF"hardware/$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


