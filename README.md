# NuMaker-M258KE board demo
Simplified project template.
UART0:	921600, tested on MDK5(ARMClang)

## dhrystone

48 MHz, Standard Lib

### Flash
ARMCLANG 6.24
```
-Ofast
2K performance run parameters for coremark.
CoreMark Size    : 666
Total ticks      : 102962
Total time (secs): 102.962000
Iterations/Sec   : 97.123211
Iterations       : 10000
Compiler version : GCCClang 20.0.0git
Compiler flags   : -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar
Memory location  : STACK
seedcrc          : 0xe9f5
[0]crclist       : 0xe714
[0]crcmatrix     : 0x1fd7
[0]crcstate      : 0x8e3a
[0]crcfinal      : 0x988c
Correct operation validated. See readme.txt for run and reporting rules.
CoreMark 1.0 : 97.123211 / GCCClang 20.0.0git -xc -std=c11 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c -fno-rtti -funsigned-char -fshort-enums -fshort-wchar / STACK
```