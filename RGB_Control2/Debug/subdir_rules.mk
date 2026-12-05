################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
empty\ copy.o: ../empty\ copy.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"C:/Users/mifist/Desktop/874/RGB_Control2" -I"C:/Users/mifist/Desktop/874/RGB_Control2/Debug" -I"C:/TI/mspm0_sdk_2_12_00_08/source/third_party/CMSIS/Core/Include" -I"C:/TI/mspm0_sdk_2_12_00_08/source" -g -Wall -MMD -MP -MF"empty copy.d_raw" -MT"empty\ copy.o"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

%.o: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"C:/Users/mifist/Desktop/874/RGB_Control2" -I"C:/Users/mifist/Desktop/874/RGB_Control2/Debug" -I"C:/TI/mspm0_sdk_2_12_00_08/source/third_party/CMSIS/Core/Include" -I"C:/TI/mspm0_sdk_2_12_00_08/source" -g -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

build-1305435260: ../empty.syscfg
	@echo 'SysConfig - building file: "$<"'
	"C:/TI/sysconfig_1.28.0/sysconfig_cli.bat" -s "C:/TI/mspm0_sdk_2_12_00_08/.metadata/product.json" --script "C:/Users/mifist/Desktop/874/RGB_Control2/empty.syscfg" -o "." --compiler ticlang
	@echo 'Finished building: "$<"'
	@echo ' '

device_linker.cmd: build-1305435260 ../empty.syscfg
device.opt: build-1305435260
device.cmd.genlibs: build-1305435260
ti_msp_dl_config.c: build-1305435260
ti_msp_dl_config.h: build-1305435260
Event.dot: build-1305435260

%.o: ./%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"C:/Users/mifist/Desktop/874/RGB_Control2" -I"C:/Users/mifist/Desktop/874/RGB_Control2/Debug" -I"C:/TI/mspm0_sdk_2_12_00_08/source/third_party/CMSIS/Core/Include" -I"C:/TI/mspm0_sdk_2_12_00_08/source" -g -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

startup_mspm0l130x_ticlang.o: C:/TI/mspm0_sdk_2_12_00_08/source/ti/devices/msp/m0p/startup_system_files/ticlang/startup_mspm0l130x_ticlang.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"C:/Users/mifist/Desktop/874/RGB_Control2" -I"C:/Users/mifist/Desktop/874/RGB_Control2/Debug" -I"C:/TI/mspm0_sdk_2_12_00_08/source/third_party/CMSIS/Core/Include" -I"C:/TI/mspm0_sdk_2_12_00_08/source" -g -Wall -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


