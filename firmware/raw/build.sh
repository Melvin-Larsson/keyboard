arm-none-eabi-as -mcpu=cortex-m4 -mthumb main.S -o main.o

arm-none-eabi-ld -T linker.ld main.o -o firmware.elf

arm-none-eabi-objcopy -O ihex firmware.elf firmware.hex

arm-none-eabi-objcopy -O binary firmware.elf firmware.bin
