################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
hal/%.o: ../hal/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"C:/Users/mifist/Desktop/874/RGB_Control2" -I"C:/Users/mifist/Desktop/874/RGB_Control2/Debug" -I"C:/TI/mspm0_sdk_2_12_00_08/source/third_party/CMSIS/Core/Include" -I"C:/TI/mspm0_sdk_2_12_00_08/source" -g -Wall -MMD -MP -MF"hal/$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


